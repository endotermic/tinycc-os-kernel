# Bluetooth userland: the plan

Status: planned (2026-12-07), nothing built yet.  Mark a stage done here when it is built and
verified, the way docs/HARDWARE.md tracks the driver groups and docs/INSTALLER.md the installer.

The goal: on a laptop with a Bluetooth adapter, the user turns Bluetooth on, finds a keyboard,
mouse or headset-less HID device, pairs it (confirming a code when the device asks), and the
device works and reconnects by itself after a reboot of the installed system.  From the shell
(`bt`, like `wifi`) and from the tray icon.  x86_64 and i386, everything built by tcc.

## What exists (2026-12-07)

- Kernel (`kernels/linux/drivers.config`, built in): the stack (`BT`, `BT_BREDR`, `BT_LE`,
  `BT_RFCOMM` + TTY, `BT_HIDP`), `btusb` with the Intel, Broadcom and Realtek helpers,
  `hci_uart` H4, `vhci`; `RFKILL`, `UHID`, `CRYPTO_ECDH`; SMP's AES-CMAC comes from the crypto
  library (`CRYPTO_LIB_AES_CBC_MACS`), so nothing else is needed for LE pairing.
- Firmware (`sources.lock` sparse lines): `intel/ibt-*`, `rtl_bt`.
- `devices-test`: `/dev/vhci` registers `hci0`, the HCI socket opens.
- The tray's Bluetooth icon (`userland/tray/autarkeia-tray.c`): reads sysfs and rfkill, shows
  on / off / blocked / connected; a click only opens its details.
- Nothing in userland talks to the controller: no scan, no pairing, no key store, no HID
  connection.  An adapter shows up as `hci0` and that is all.

## Gaps in the kernel and firmware

| Missing | Who has it | Fix |
|---|---|---|
| `BT_HCIBTUSB_MTK` + `mediatek/BT_RAM_CODE_*` | MediaTek MT7921/7922/7925 combo cards (many AMD laptops); the Wi-Fi half is already supported | config line + sparse line |
| `BT_HCIBTUSB_QCOM` (`btqca`) + `qca/` (rampatch, nvm) | Qualcomm QCA6174/6390, WCN6855/7850 combos; Wi-Fi half supported | config + sparse |
| `BT_INTEL_PCIE` | Intel BE200/BE201 (Wi-Fi 7 laptops, 2024+); the AX2xx are USB and work | config line |
| `BT_HCIUART_INTEL`, `BT_HCIUART_BCM` (+ `SERIAL_DEV_BUS`) | UART-attached adapters of some tablets and Atom laptops | later, only if a machine needs it |
| `BT_BNEP` | phone tethering (PAN), stage 7 | config line when stage 7 starts |

Each new driver is new kernel code compiled by tcc: build both arches, record any tcc fix in
FIX-LOG.md and the fix log as usual.

## Decisions to make before stage 2

1. **Our own small daemon, or port BlueZ?**  Recommended: our own.  BlueZ's `bluetoothd`
   needs D-Bus (libdbus and the bus daemon, which the system does not have) and glib, and
   `bluetoothctl` needs readline; that is three new libraries and a system bus for one
   feature.  The kernel already does the hard parts (the mgmt interface handles pairing, SMP,
   link and LE keys, background scanning and auto-connect; HIDP and UHID take the input
   reports).  What is left for userland is a few thousand lines of C: a mgmt client, a key
   store, a minimal SDP client and a minimal GATT client.  BlueZ stays the fallback if the
   own daemon runs into device quirks we cannot chase.
2. **Who may use it?**  `wifi` needs root (su).  For Bluetooth, the desktop user pairing a
   keyboard without root is useful: the daemon checks the caller with `SO_PEERCRED` and lets
   root and the members of a `bluetooth` group in (the demo accounts and the installer's user
   in that group).  Or root only, like `wifi`.
3. **Audio (headphones, A2DP)?**  Recommended: out of scope for now.  It needs an SBC codec
   and a path from ALSA applications to the daemon; the system has no alsa-lib (the tray uses
   the control ioctls directly), so it would mean alsa-lib plus a PCM plugin, or a loopback
   device.  Its own plan later, if wanted.
4. **Real hardware test**: the host has an Intel AX201 (USB `8087:0026`).  QEMU can take it
   with `-device usb-host,vendorid=0x8087,productid=0x0026`; that needs write access to its
   `/dev/bus/usb` node (a udev rule or a one-off chmod by the user) and takes the adapter away
   from the host while the guest runs.

## Design

```
 bt (C script, tcc -run)      autarkeia-tray (click, details)
        \                         /
         unix socket /run/autarkeia-bt.sock, line protocol
                       |
              autarkeia-btd (static, musl, tcc)
     mgmt socket (HCI_CHANNEL_CONTROL)  |  L2CAP sockets  |  /dev/uhid  |  /dev/rfkill
                       |
                 kernel: hci0, SMP, HIDP
```

- **autarkeia-btd** (`userland/bluetooth/btd.c`, a compiled daemon like the tray; the
  "scripts are C via tcc -run" rule covers `bt`, the daemon is a program).  One process, one
  `poll()` loop, no threads.
  - mgmt: read the controllers (`READ_INDEX_LIST`, `INDEX_ADDED/REMOVED`), power, name,
    class, IO capability `KeyboardDisplay`, Secure Simple Pairing and Secure Connections on,
    `START_DISCOVERY` / `DEVICE_FOUND` (EIR and AD parsing: name, class of device,
    appearance, UUIDs), `PAIR_DEVICE`, the user-confirm / passkey / PIN requests forwarded to
    the client that asked, `UNPAIR_DEVICE`, `ADD_DEVICE` (auto-connect for LE, accept
    incoming for BR/EDR).
  - Key store: `/var/lib/bluetooth/<adapter>/<device>`, one small text file per device (name,
    type, link key or LTK/IRK/CSRK, the HID descriptor and the PnP ids).  Loaded at index add
    with `LOAD_LINK_KEYS`, `LOAD_LONG_TERM_KEYS`, `LOAD_IRKS`; written on the `NEW_*_KEY`
    events.  On the live ISO this is in RAM and lost on reboot; on an installed system it
    persists (the installer copies nothing: the directory is created on first use).
  - rfkill: `bt on` unblocks the Bluetooth switch through `/dev/rfkill` before powering on.
- **HID, classic (BR/EDR)**: SDP client (ServiceSearchAttribute for UUID 0x1124, attributes
  HIDDescriptorList 0x0206, subclass, country, reconnect flags; PnP 0x1200 for vendor and
  product), the control (PSM 0x11) and interrupt (PSM 0x13) channels, `HIDPCONNADD`.
  Listening on both PSMs for bonded keyboards that reconnect themselves.
- **HID over GATT (BLE, most mice and keyboards sold now)**: the kernel has no HOGP; the
  daemon is the GATT client: ATT over the L2CAP fixed channel 4 with `BT_SECURITY_MEDIUM`,
  discover the HID service 0x1812, read the Report Map 0x2A4B and the Report Reference
  descriptors, enable notifications, create the device with `UHID_CREATE2`, pass input
  reports in and output reports (keyboard LEDs) out.  Battery service 0x180F for the tray.
- **bt** (`userland/bluetooth/bt.c`, `#!/usr/bin/tcc -run`):
  `bt` (adapters, power, paired and connected devices), `bt on|off`, `bt scan [SECONDS]`,
  `bt pair ADDR` (prints the code and asks yes/no, or reads a passkey/PIN),
  `bt connect|disconnect ADDR`, `bt remove ADDR`, `bt devices`, `-a hciN` for another adapter.
  The same style as `wifi`.
- **Tray**: the click opens an mlterm with `bt scan; bt; exec sh`, as the Wi-Fi icon does; the
  details list the connected devices with their battery levels (from the daemon, falling back
  to sysfs when it is not running).
- **Boot**: `/init` starts `autarkeia-btd` when `/sys/class/bluetooth` has a controller or
  `btusb` may still bring one (it waits for `INDEX_ADDED`, so it can start unconditionally).

## Testing

QEMU has no Bluetooth hardware, so the tests make a virtual air:
- **btvirt** from BlueZ's `emulator/` (a link-layer emulator over `/dev/vhci`: `btvirt -l2`
  gives two controllers in one guest that see each other), built with tcc as a test-only
  binary in the extra-cpio overlay (see the QMP testing notes), not shipped in the image.
  To check first: it uses BlueZ's `src/shared` main loop and crypto, not glib.
- **A peer**: the daemon on `hci1` in a peripheral test mode, plus a small test program that
  offers a HID keyboard on `hci1`, once as a BR/EDR HID device (SDP record + PSMs 0x11/0x13)
  and once as a BLE GATT HID server.
- `devices-test` grows checks: scan finds the peer, pairing (Just Works and numeric
  comparison) stores keys, the HID device appears as an `/dev/input/event*` and a key sent by
  the peer arrives, the reconnect after restarting the daemon works.
- Real hardware: the host's AX201 passed to QEMU (decision 4) for firmware loading, scanning
  and pairing a real keyboard or mouse; then the Acer laptop from the ISO.

## Stages

1. **Kernel and firmware gaps**: the table above (MTK, QCA, Intel PCIe), both arches,
   `devices-test` unchanged and passing.  Firmware size grows by the new directories.
2. **Test bed**: btvirt built with tcc for the overlay, two controllers in one guest,
   `devices-test` sees `hci0` and `hci1`.
3. **Daemon core + `bt`**: power, rfkill, scan, pair (all IO-capability paths), key store,
   remove; tested between `hci0` and `hci1`.
4. **Classic HID**: SDP client, HIDP, incoming reconnect; the BR/EDR test keyboard.
5. **BLE HID**: GATT client, UHID, battery; the BLE test keyboard.
6. **Desktop and boot**: tray click and details, start at boot, the `bluetooth` group
   (decision 2), README and ARCHITECTURE; real adapter via usb-host, then real devices.
7. **Later, each optional**: serial ports (`bt serial ADDR` via `RFCOMMCREATEDEV`, cheap),
   phone tethering (PAN: `BT_BNEP`, `BNEPCONNADD`, then udhcpc), audio (decision 3).
