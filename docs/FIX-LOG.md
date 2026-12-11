# Fix log

Every change made to tinycc (and the kernel) for this port, in the order it was found, with
the problem, the fix and how it was verified. The entries were written while working in
the original checkouts (`/home/nika/Documents/tinycc` at mob e23dabed and
`/home/nika/Documents/linux` at f47d2236); the patch series in `../patches/` was split from
that work, so one patch may hold several entries and one entry may span two patches.

Since 2026-12-11 `patches/tinycc/` holds the series reworked for upstream (269 patches, one
fix per patch with its test). The patch numbers below are those of the old series (240
patches, in the git history before that date); `docs/UPSTREAM-REWORK.md` gives, for each
reworked commit, the old patch it came from. Fixes 188 and later name their reworked commit.

## Fix number to patch

| Fix | Patch | Fix | Patch | Fix | Patch |
|-----|-------|-----|-------|-----|-------|
| 1 | tinycc 0001 | 20 | tinycc 0020 | 39 | tinycc 0038 |
| 2 | tinycc 0002 | 21 | tinycc 0021 | 40 | tinycc 0039 |
| 3 | tinycc 0003 | 22 | tinycc 0022 | 41 | tinycc 0040 |
| 4 | tinycc 0004 | 23 | tinycc 0023 | 42 | tinycc 0037 |
| 5 | tinycc 0005 | 24 | tinycc 0024 | 43 | tinycc 0036 |
| 6 | tinycc 0006 | 25 | tinycc 0025 | 44 | tinycc 0035 |
| 7 | tinycc 0007 | 26 | tinycc 0026 | 45 | tinycc 0041 |
| 8 | tinycc 0008 | 27 | tinycc 0027 | 46 | tinycc 0042 |
| 9 | tinycc 0009 | 28 | tinycc 0028 | 47 | tinycc 0043 |
| 10 | tinycc 0049 | 29 | tinycc 0029 | 48 | tinycc 0044 |
| 11 | tinycc 0011 | 30 | tinycc 0030 | 49 | tinycc 0045 |
| 12 | tinycc 0010 | 31 | tinycc 0031 | 50 | tinycc 0046 |
| 13 | tinycc 0012 | 32 | tinycc 0025 | 51 | tinycc 0047 |
| 14 | tinycc 0013 | 33 | tinycc 0032 | 52 | tinycc 0048 |
| 15 | tinycc 0014 | 34 | tinycc 0033 | 53 | tinycc 0050 |
| 16 | tinycc 0015 | 35 | tinycc 0034 | 54 | tinycc 0037 |
| 17 | tinycc 0016 | 36 | tinycc 0035 | 55 | tinycc 0051, 0052 |
| 18 | tinycc 0017 | 37 | tinycc 0036 | 56 | tinycc 0053 |
| 19 | tinycc 0018, 0019 | 38 | tinycc 0037 | 57 | tinycc 0054 |
| 58 | tinycc 0055 | 63 | tinycc 0060 | 68 | tinycc 0065 |
| 59 | tinycc 0056 | 64 | tinycc 0061 | 69 | tinycc 0066 |
| 60 | tinycc 0057, 0069 | 65 | tinycc 0062 | 70 | tinycc 0067 |
| 61 | tinycc 0058 | 66 | tinycc 0063, 0068 | 71 | tinycc 0070 |
| 62 | tinycc 0059 | 67 | tinycc 0064 | 72 | tinycc 0071 |
| | | | | 73 | tinycc 0072 |
| 74 | tinycc 0073 | 80 | tinycc 0074 | 86 | tinycc 0077 |
| 75 | tinycc 0073 | 81 | tinycc 0074 | 87 | tinycc 0076 |
| 76 | tinycc 0074 | 82 | tinycc 0075 | 88 | tinycc 0078 |
| 77 | tinycc 0074 | 83 | tinycc 0076 | 89 | tinycc 0078 |
| 78 | tinycc 0075 | 84 | tinycc 0075 | 90 | tinycc 0074 |
| 79 | tinycc 0074 | 85 | tinycc 0077 | 91 | tinycc 0074 |
| | | | | 92 | tinycc 0074 |
| | | | | 93 | tinycc 0074 |
| | | | | 94 | tinycc 0079 |
| | | | | 95 | tinycc 0080 |
| | | | | 96 | tinycc 0081 |
| | | | | 97 | tinycc 0082 |
| 98 | tinycc 0092 | 101 | tinycc 0095 | 104 | tinycc 0098 |
| 99 | tinycc 0093 | 102 | tinycc 0096 | 105 | tinycc 0099 |
| 100 | tinycc 0094 | 103 | tinycc 0097 | | |
| 106 | tinycc 0102 | 108 | tinycc 0102 | 110 | tinycc 0106 |
| 107 | tinycc 0104 | 109 | tinycc 0103 | 111 | tinycc 0107 |
| | | | | 112 | tinycc 0108 |
| | | | | 113 | tinycc 0109 |
| | | | | 114 | tinycc 0110 |
| | | | | 115 | tinycc 0111 |
| | | | | 116 | tinycc 0112 |
| | | | | 117 | tinycc 0113 |
| | | | | 118 | tinycc 0114 |
| | | | | 119 | tinycc 0115 |
| | | | | 120 | tinycc 0117 |
| | | | | 121 | tinycc 0119 |
| | | | | 122 | tinycc 0121 |
| | | | | 123 | tinycc 0122 |
| | | | | 124 | tinycc 0124 |
| | | | | 125 | tinycc 0126, 0127 |
| | | | | 126 | tinycc 0129 |
| | | | | 127 | tinycc 0130 |
| | | | | 128 | tinycc 0134 |
| | | | | 129 | tinycc 0132 |
| | | | | 130 | tinycc 0136 |
| | | | | 131 | tinycc 0138 |
| | | | | 132 | tinycc 0140 |
| | | | | 133 | tinycc 0141 |
| | | | | 134 | tinycc 0143 |
| | | | | 135 | tinycc 0145 |
| | | | | 136 | tinycc 0147 |
| | | | | 137 | tinycc 0149 |
| | | | | 138 | tinycc 0151 |
| | | | | 139 | tinycc 0153 |
| | | | | 140 | tinycc 0155 |
| | | | | 141 | tinycc 0157 |
| | | | | 142 | tinycc 0159 |
| | | | | 143 | tinycc 0161 |
| | | | | 144 | tinycc 0163 |
| | | | | 145 | tinycc 0165 |
| | | | | 146 | tinycc 0167 |
| | | | | 147 | tinycc 0169 |
| | | | | 148 | tinycc 0171 |
| | | | | 149 | tinycc 0173 |
| | | | | 150 | tinycc 0175 |
| | | | | 151 | tinycc 0177 |
| | | | | 152 | tinycc 0179 |
| | | | | 153 | tinycc 0181 |
| | | | | 154 | tinycc 0183 |
| | | | | 155 | tinycc 0185 |
| | | | | 156 | tinycc 0187 |
| | | | | 157 | tinycc 0189 |
| | | | | 158 | tinycc 0191 |
| | | | | 159 | tinycc 0193 |
| | | | | 160 | tinycc 0195 |
| | | | | 161 | tinycc 0197 |
| | | | | 162 | tinycc 0199 |
| | | | | 163 | tinycc 0201 |
| | | | | 164 | tinycc 0203 |
| | | | | 165 | tinycc 0205 |
| | | | | 166 | tinycc 0207 |
| | | | | 167 | tinycc 0209 |
| | | | | 176 | tinycc 0219 |
| | | | | 177 | tinycc 0221 |

Tests: tinycc 0083-0091, 0100 and 0105 (see "Tests" below; 0106, 0108 and 0109 carry their
cases too); 0101 is the asm opcodes of the drivers build (AES-NI, PCLMULQDQ, movntdqa; no fix number,
an addition); 0116, 0118, 0120 and 0123 carry the tests of fixes 119, 120, 121 and 122/123 (the
last in tests/asmtest.S and the m16-asm snippet lists), 0125 that of fix 124, 0128 that of
fix 125, 0131 those of fixes 126 and 127, 0137 that of fix 130, 0139 that of fix 131 (a case in 159_depfile), 0142 that of fix 133, 0144 that of fix 134, 0146 that of fix 135, 0148, 0150, 0152, 0154, 0156, 0158, 0160, 0162, 0164 and 0166 those of fixes
136-145.

Kernel: K1 = linux 0001, K2 = 0002, K3 = 0003, K4 = 0004, K5 and K6 = 0005 (dropped 2026-11-06:
kernels/linux/tcc-canary.h through KCFLAGS, see PORT-NOTES), K7 = 0006 (dropped 2026-11-06: fix 129),
K8 = 0007, K9 = 0008, K10 = 0009 (dropped 2026-11-11: tools/libelf, the real objtool built by tcc), K11 = 0010, K12 = 0011 (dropped 2026-11-10: fix 130), K13 = 0012, K14 = 0013,
K15 = 0014, K16 = 0015, K17 = 0016, K18 = 0017, K19 = 0018, K20 = 0019.

Fixes 57-70 and K10-K12 (2026-10-22) made the kernel build independent of gcc and
binutils: tcc assembles every `.S` file, compiles the real-mode code with `-m16`, produces
the asm-offsets text with `-S`, and the project's own `tools/tld` links (see
`../tools/tld/README.md`); they are committed in `src/tinycc` / `src/linux` and exported,
so their status is COMMITTED. Fixes 71-73 and K13 (the same evening) came with the SMP
kernel and the self-hosting image (the kernel rebuilt inside the guest by the guest's own
musl-built tcc, tld and GNU make; see `PORT-NOTES.md`, "Self-hosting"). Fixes 74-93,
K14-K16 and the tld changes of 2026-10-23 are the i386 target (`ARCH=i386`, the 32-bit
kernel; see `PORT-NOTES.md`, "The i386 target"): position-independent code for the
decompressor and the vDSO, the 32-bit kernel's assembler forms and its freestanding
arithmetic, four code generator bugs found by booting it (85, 88, 89, 91), and what musl
and busybox asked of the inline assembler and tcc's own linker (90, 92, 93). Fixes 95 and 96
(2026-10-23) came from running tcc's own test suite inside the self-hosting guest: `-run` in a
statically linked musl tcc, and musl's `<limits.h>` against fix 58's file. Fix 97 and the
nine test patches (2026-10-23) put regression tests for the fixes into tcc's own suite; the
tests found fix 97 and the bugs fixed as 98-105 the same day (patches 0092-0099, their tests
in patch 0100).

## Tests

Until 2026-10-23 only 5 of the tcc patches came with tests (`tests/m16-check.sh` and its
snippet lists, two additions to `tests/asmtest.S`); everything else was verified by the
kernel build and boot, by `make test` as a regression check and by `tools/tld/test.sh`.
Patches 0083-0091 add the fixes to tcc's own suite, so that `make test` guards them: for
each fix whose entry names a construct, the smallest program that fails on the upstream base
e23dabe and passes with the fix, in the suite's own forms (`tests/tests2/NNN_name.c` +
`.expect`, run with `tcc -run` and diffed; `tests/pp/` for the preprocessor;
`tests/asmtest.S`, compared with GNU as). The expected outputs are gcc 15.3's (`-O2`;
`-fno-pie` for the inline-asm case), the hashes of the arithmetic test included.
`scripts/build.sh host-tcc tcc-test` (glibc host) and `./run.sh --selfhost --auto=test` in
both musl guests print ALL TESTS PASSED with them (2026-10-23).

| Test | Runs on | Fixes |
|------|---------|-------|
| `tests/tests2/152_gnu_extensions.c` | all | 5, 6, 7, 8, 9, 14, 17, 21, 22, 25, 29, 32, 39, 64, 82, 97, 101, 102 |
| `tests/tests2/153_dead_code.c` | all | 36, 37, 38, 42, 43, 44, 45, 46, 47, 54 |
| `tests/tests2/154_cleanup_goto.c` | all | 20, 85, 86 |
| `tests/tests2/155_x86_inline_asm.c` | i386, x86_64 | 10, 11, 12, 13, 15, 16, 18, 23, 26, 27, 33, 35, 49, 50, 52, 57, 68, 76, 80, 90, 92, 93, 100, 103, 104 (120: `test_bit()` with an explicit size) |
| `tests/tests2/156_codegen_arith.c` | all | 5, 29, 40, 41, 60, 83, 84, 87, 89, 97 |
| `tests/tests2/157_i386_regparm_pic.c` | i386, without and with `-fPIC` | 65, 74, 78, 83, 87, 88, 89, 105, 114, 116, 117, 118 |
| `tests/tests2/158_link_group.c` | all | 53 |
| `tests/tests2/161_gnu_extensions2.c` (+ `.h`) | all | 106, 107, 108, 109, 110, 112, 115 |
| `tests/tests2/162_i386_mregparm.c` | i386, with `-mregparm=3` | 113 |
| `tests/tests2/163_const_prop.c` | all | 119 |
| `tests/tests2/164_inline_call.c` | all | 120 |
| `tests/tests2/165_div_const.c` | all (the strength reduction itself on i386) | 121 |
| `tests/tests2/166_str_index.c` | all | 124 |
| `tests/tests2/167_int128.c` | x86_64 (skipped elsewhere: no `__int128`) | 125 |
| `tests/tests2/168_if0_label.c` | all (the asm goto case on i386, x86_64) | 126 |
| `tests/tests2/169_cleanup_assign.c` | all | 127 |
| `tests/tests2/170_label_const.c` | all (the asm output case on i386, x86_64) | 129 |
| `tests/tests2/171_codesize.c` | all (the regparm and relaxation cases on i386) | 128 |
| `tests/tests2/172_reload_relax.c` | all (the relaxation and reload cases on i386; the 16-bit addresses by `tests/m16-check.sh`) | 130 |
| `tests/tests2/173_sysheader_redef.c` (+ `173_sysheader/`) | all | 133 |
| `tests/tests2/174_paren_string_init.c` | all | 134 |
| `tests/tests2/175_unused_static_data.c` | all (the link fails without the fix) | 135 |
| `tests/tests2/176_va_opt.c` | all | 136 |
| `tests/tests2/177_gnu_comma_paste.c` | all | 137 |
| `tests/tests2/178_constant_p_const_expr.c` | all (a compile error without the fix) | 138 |
| `tests/tests2/179_u64_double.c` | all (the inline sequences on x86_64 and i386) | 139 |
| `tests/tests2/180_constant_p_address.c` | all (a compile error without the fix) | 140 |
| `tests/tests2/181_inline_const_cond.c` | all (the link fails without the fix) | 141 |
| `tests/tests2/182_inline_unused_param.c` | all (the link fails without the fix) | 142 |
| `tests/tests2/183_asm_align_max.c` | i386, x86_64 (top-level asm; an assembler error without the fix) | 143 |
| `tests/tests2/184_asm_dx_port_vmmcall.c` | i386, x86_64 (top-level asm; an assembler error without the fix) | 144 |
| `tests/tests2/185_asm_out_reload_clobber.c` | i386, x86_64 (an asm error on i386 without the fix) | 145 |
| `tests/tests2/186_i386_regparm0_fnptr.c` | i386, with `-mregparm=3` (garbage results without the fix) | 146 |
| `tests/tests2/187_x86_64_ms_abi.c` | x86_64 ELF (top-level asm callees and caller; a segfault without the fix) | 147 |
| `tests/tests2/188_asm_small_pcrel.c` | i386, x86_64 (compiled with `-c`, reads its own object; six extra relocations without the fix) | 148 |
| `tests/tests2/189_asm_pass_code_mode.c` | i386, x86_64 (an assembler error on x86_64, a wrong result on i386 without the fix) | 149 |
| `tests/tests2/190_asm_base_scale.c` | i386, x86_64 (an assembler error without the fix) | 150 |
| `tests/tests2/191_asm_addr16.c` | i386, x86_64 (compiled with `-c`, compares its own bytes with GNU as; an assembler error without the fix) | 151 |
| `tests/tests2/192_asm_jump_relax.c` | i386, x86_64 (the sizes are label differences, the code runs; "attempt to .org backwards" without the fix) | 152 |
| `tests/tests2/196_pragma_predefs.c` | i386, x86_64 (run, assembled with `-x assembler-with-cpp`, and the `#pragma` lines of its `-E` output; it does not compile without the fix) | 156 |
| `tests/tests2/197_asm_seg_default.c` | i386, x86_64 (the bytes of 16- and 32-bit instructions with segment overrides, the same as GNU as's; on x86_64 also 64-bit code against GNU as's bytes) | 157 |
| `tests/tests2/198_asm_index_only.c` | i386, x86_64 (the bytes of index-only operands in 32-bit code, GNU as's, and `lea (,%reg,N)` run; it does not compile without the fix) | 158 |
| `tests/tests2/199_asm_global_jump.c` | i386, x86_64 (compiled with `-c`, reads its own object: the sizes of the jumps and the relocations of its section, then runs the code; 188_asm_small_pcrel and 192_asm_jump_relax retargeted) | 159 |
| `tests/tests2/200_asm_string_operands.c` | i386, x86_64 (the bytes of string instructions with operands in 16- and 32-bit code, GNU as's; on x86_64 also 64-bit code against GNU as's bytes; it does not compile without the fix) | 160 |
| `tests/tests2/201_asm_shift_one.c` | i386, x86_64 (the bytes of shifts and rotates by 1 and of sal, GNU as's; on x86_64 also 64-bit code against GNU as's bytes; three C functions searched for the 3-byte form and run) | 161 |
| `tests/tests2/202_x86_64_mcmodel_large_asm.c` | x86_64 (compiled with `-mcmodel=large -c`, reads its own object: the relocations against the globals, then runs the code) | 162 |
| `tests/tests2/203_x86_64_asm_rip_number.c` | x86_64 (runs code that computes and reads through `N(%rip)`, also with an immediate after it, and compares other encodings with GNU as's bytes) | 163 |
| `tests/tests2/204_asm_late_difference.c` | i386, x86_64 (the bytes of instructions with label differences as immediates and displacements, in 32- and 16-bit code, GNU as's) | 164 |
| `tests/tests2/205_asm_nop_padding.c` | i386, x86_64 (31 alignment paddings in code against GNU as's bytes for the target: sizes, after data, 16-bit code, fill values) | 165 |
| `tests/tests2/206_short_wchar.c` | i386, x86_64 (run with -fshort-wchar: the bytes of L"" arrays and literals, a narrow literal joined to a wide one, L'x', the __WCHAR_*__ macros; gcc -fshort-wchar's output) | 166 |
| `tests/tests2/207_asm_set_alias.c` | i386, x86_64 (compiled with -c, reads its own object: relocations against the targets of .set aliases used before and after the .set, one target defined later, one undefined; then runs) | 167 |
| `tests/tests2/212_overflow_bitfield.c` | all (bit-field and unsigned char operands of the three overflow builtins; gcc 15.3's output) | 176 |
| `tests/tests2/213_link_allow_multidef.c` | all (three objects and an archive: a function and a variable defined twice, linked with -Wl,--allow-multiple-definition and with -Wl,-z,muldefs in two link orders; without them the link fails) | 177 |
| `tests/tests2/195_x86_64_mcmodel_large.c` | x86_64 (compiled with `-mcmodel=large -c`, reads its own object: only R_X86_64_64 against the globals, then runs; GOTPCREL and PC32 without the fix) | 155 |
| `tests/tests2/194_i386_mrtd.c` | i386 (run with `-mrtd -mregparm=3`; assembly callees and callers in GCC's convention, the stack pointer checked around each call; wrong values and a moved stack pointer without the fix) | 154 |
| `tests/tests2/193_asm_output.c` | i386, x86_64 (compiled with `-S`, run from its .s, then the asm text of the comment printed; only that text without the fix) | 153 |
| `tests/tests2/159_depfile.c` | all | 3, 68, 131 |
| `tests/tests2/160_asm_offsets.c` | i386, x86_64 | 58 |
| `tests/pp/24.S` | all | 59 |
| `tests/asmtest.S` (`make -C tests asmtest`: needs gcc and objdump, not part of `make test`) | x86_64 host (the `__i386__` part checked with `as --32`) | 19, 23, 24, 28, 31, 50, 51, 55, 56, 57, 59, 63, 67, 68, 70, 71, 73, 75, 77, 79, 80, 81, 91, 98, 99 |
| `tests/m16-check.sh` (needs gcc, binutils, the kernel build directory) | x86_64 host | 62, 63, 65 |
| the existing suite inside the musl guests | guests | 95, 96; 126 and 127 were found by `124_atomic_counter` hanging there (threads on the tcc-built kernel: nothing else exercises them) |

Each test file fails on the upstream base (a static assertion, unresolved references, a
compiler crash, an unknown constraint, an unknown option, `#error`), checked with a build of
e23dabe. Per fix, each of the 81 fix commits was reverted alone on top of the tip and the new
tests were run (x86_64 host, and i386 natively through `build/i386/musl-tcc`): the revert of
fix 3 fails 159; 6, 8, 21, 39, 64 fail 152; 13, 15, 16, 18, 33, 35, 70 fail 155 (13 and 70 the
asmtest block too); 20 and 85/86 fail 154; 45, 46 fail 153; 49 fails 155 and 160; 53 fails 158;
31, 56, 69 (its `.eh_frame` part), 71 fail the asmtest block; patch 0074 (76, 77, 79, 80, 81,
90-93) fails 155 and the asmtest block; patch 0075 (78, 82, 84) fails 157; patch 0078 (88, 89)
fails 157, 156 and 152 on i386. Reverts whose code was rewritten by later commits conflict and
could not be checked that way (4, 5, 7, 9, 10, 11, 12, 14, 17, 19, 22, 24-29, 32, 34, 36-38,
40, 42-44, 50-52, 54, 55, 57-63, 65, 67, 68, 74, 75, 83, 87); their constructs are among those
that fail on the base. Reverting 23 (subsumed by 80), 41, 47, 73 (glibc's strtoull accepts
`0b` constants, only the musl guest shows fix 73), 82 and 84 (the same values from the
library calls) changes no result: those tests are guards against regressions only, as are
the arithmetic hashes of 156 for 83 and 87 (the inline sequences) and the regparm values of
157 for 65.

Not covered, and why: 1, 2 (out-of-tree builds: the build system, not the compiler; the
guest builds in-tree), 4 (R_X86_64_REX_GOTPCRELX: a relocation type, checked by the kernel
link and `tools/tld/test.sh`), 30 and the section flags of 46 (whether a section is
executable: `tcc -run` maps every section executable), 34 (local labels in the symbol
table: needs readelf), 48 (`#pragma GCC visibility`: within one unit the code behaves the
same), 61 (limits.h when claiming GCC: only the kernel's host tools do), 69 (64-bit addends
and the `.eh_frame` CIE: relocations and sections, not output), 72 (section alignment), 94
(a use-after-realloc that only musl's allocator catches: the i386 guest build is its test).
`tests/asmtest.S` as a whole (`make -C tests asmtest`) disassembles like GNU as 2.47's
since fixes 98 and 99, except the two symbol names objdump picks for the section starts
(`L1-0x64` vs `L..text`, `__bug_table` vs `L.__bug_table`: tcc's section symbols, not
bytes); two `lar` forms with mixed operand sizes that binutils 2.47 rejects were removed
from the file, so its gas reference builds again.

Found by the tests (2026-10-23) and fixed the same day as fixes 98-105 (patches 0092-0099,
with the tests of patch 0100): the ud1 operand size and the 16-bit far jump/call in 64-bit
mode (98), REX.W on lar/lsl and segment-register moves and movabs with a small immediate
(99), the `"X"` constraint on i386 and the printing of `"i"` constants in the width of their
type (100), `__auto_type` keeping qualifiers (101), an alias to a static function defined
later without a forward declaration (102), the 8/16-bit relocations in the x86_64 linker
(103), the in-place addend of 8/16-bit relocations against local labels on i386 (104, the
reason fix 93 had no test), regparm with floating-point arguments and variadic functions
(105). Still open: `tcc -E` prints nothing for `_Pragma("...")` (fix 21 consumes it; gcc
prints `#pragma ...`), a `-E` output difference only.

## Log

Running log of tinycc fixes (repo /home/nika/Documents/tinycc, branch `mob`, base commit
e23dabed as of 2026-10-20)..

Format per entry: date, status (IDENTIFIED / APPLIED / COMMITTED), file:line, problem, fix,
verification.

1. 2026-10-20, APPLIED (uncommitted, working tree), `lib/Makefile:99`, rule `$(TOP)/bcheck_run.o : bcheck.c $(TCC)`.
   Problem: the recipe compiled the literal path `bcheck.c` instead of `$<`, so out-of-tree
   builds (e.g. `mkdir build && cd build && ../configure && make`) failed with
   "tcc: error: file 'bcheck.c' not found" because the source is found only via VPATH.
   Fix (one word): recipe line `$S$(XCC) -c bcheck.c -o $@ ...` -> `$S$(XCC) -c $< -o $@ ...`.
   Verification: `make -C lib ../bcheck_run.o` rebuilds the object both in-tree and in
   `build-stage2/` (VPATH expands `$<` to `../../lib/bcheck.c`); a fresh out-of-tree
   self-hosted `configure && make` completes with no manual step.
   Patch: `git diff lib/Makefile` in the tinycc checkout (1 insertion, 1 deletion).

2. 2026-10-20, APPLIED (uncommitted, working tree), `tests/Makefile:7` (was `VPATH = $(TOPSRC)/tests $(TOPSRC)`).
   Problem: with a build directory separate from the source, the blanket VPATH also matched
   generated files (`test.ref`, `libtcc_test`, `libtcc_test_mt`, `asm-c-connect`) left in the
   source `tests/` dir by an earlier in-tree `make test`; make treated them as up to date, and
   recipes that run `./libtcc_test` etc. in the build dir failed with exit 127 / "diff: test.ref:
   No such file".
   Fix: replace the VPATH line with `vpath %.c $(TOPSRC)/tests $(TOPSRC)` and
   `vpath %.S $(TOPSRC)/tests $(TOPSRC)` plus a 3-line comment, so only sources are searched in
   the source tree. `%.c` still matches directory-prefixed names (`examples/ex3.c`,
   `../examples/ex1.c`), checked with a scratch Makefile.
   Verification: in-tree `make test` -> ALL TESTS PASSED (leaves stale artifacts in src/tests);
   then out-of-tree `make test` in `build-stage2/` with those artifacts present -> ALL TESTS
   PASSED, no cleanup needed.
   Patch: `git diff tests/Makefile` in the tinycc checkout.

--- Fixes 3+ come from the "build the Linux kernel with tcc" effort ([[kernel-with-tcc-project]]) ---

3. 2026-10-20, APPLIED (uncommitted), `libtcc.c` case TCC_OPTION_Wp (~line 2084).
   Problem: `-Wp,-MMD,<file>` (what Kbuild passes) was split on commas into `-MMD` and `<file>`,
   so `<file>` became an input file ("cannot specify output file with -c many files"), although
   tcc already understands the single-arg spelling `-MMD,<file>`.
   Fix: when the -Wp, argument starts with `-MD,` or `-MMD,`, rewrite it to `-MD,-MF,<rest>` /
   `-MMD,-MF,<rest>` before splitting, so the file goes to -MF.
   Verification: `tcc -c x.c -o x.o -Wp,-MMD,x.d` writes x.d; `make test` passes.

4. 2026-10-20, APPLIED (uncommitted), `x86_64-gen.c` gen_gotpcrel() and its 3 callers
   (gen_modrm_impl TREG_MEM path, load(), store()).
   Problem: every non-static global was accessed through the GOT with plain R_X86_64_GOTPCREL,
   which forces GNU ld to create GOT entries; the Linux kernel link asserts SIZEOF(.got)==0.
   Fix: gen_gotpcrel() takes a `relax` flag; when the instruction is `mov sym@GOTPCREL(%rip),%reg`
   with a REX prefix it emits R_X86_64_REX_GOTPCRELX instead, which GNU ld relaxes to
   `lea sym(%rip),%reg` (no GOT entry). tcc's own linker already handled the X variants.
   Verification: objdump shows REX_GOTPCRELX; `ld -static` of a tcc object yields no .got
   section; `make test` passes.

5. 2026-10-20, APPLIED (uncommitted), `include/tccdefs.h` after __builtin_extract_return_addr.
   Problem: kernel headers use __builtin_object_size, __builtin_dynamic_object_size,
   __builtin_prefetch, __builtin_expect_with_probability, __builtin_bswap16/32/64 and
   __builtin_trap, which tcc did not know (implicit function declarations -> link errors).
   Fix: macros with the documented fallback semantics (object_size -> 0 / (size_t)-1, prefetch
   -> (void), bswap -> shift/mask expressions [evaluate the argument more than once, documented],
   trap -> `ud2` on x86). Interim: a native bswap would be better.
   Verification: tcc -run test prints correct swaps; `make test` passes.

6. 2026-10-20, APPLIED (uncommitted), `tccgen.c` struct_decl(), enum branch after skip('}').
   Problem: `enum e {...} __attribute__((packed));` was ignored (sizeof stayed 4); the kernel's
   arch/x86/include/asm/cpuid/types.h static_asserts sizeof(enum _cache_table_type)==1.
   Fix: parse the trailing attribute into struct_decl's own AttributeDef (as already done for
   structs) and, if packed, pick the smallest integer type holding all values: unsigned
   char/short/int when no negative value (GCC semantics), signed char/short/int otherwise;
   values beyond int still use long long as before.
   Verification: sizes 1/2/1/4/4/1 for the respective enums, struct { enum a; char } is 2 bytes,
   values round-trip; `make test` passes.

7. 2026-10-20, APPLIED (uncommitted), GNU `__auto_type`: `tcctok.h` (TOK___AUTO_TYPE),
   `tcc.h` (AttributeDef.auto_type), `tccgen.c` parse_btype() case + decl_initializer_alloc().
   Problem: `__auto_type` was unknown; the kernel's min()/max() and cleanup helpers use it in
   nearly every translation unit.
   Fix: parse_btype marks the declaration (placeholder type int); decl_initializer_alloc saves
   the initializer tokens (skip_or_save_block, same mechanism as the unknown-array-size dry run),
   parses them once with nocode_wanted via expr_type(expr_eq) to get the type, drops storage
   bits, decays arrays/functions to pointers, reduces a bit-field to its integer type, then
   rewinds and parses the initializer for real. Errors without initializer or with `{...}`.
   Verification: int/const/double/pointer/struct/array/function/string/statement-expression/
   bit-field/global cases give the same sizes and values as gcc; initializer side effects run
   once; `make test` passes. (tcc is more permissive than gcc: gcc rejects bit-field initializers
   and multiple declarators.)

8. 2026-10-20, APPLIED (uncommitted), C23 `typeof_unqual` / `__typeof_unqual` / `__typeof_unqual__`:
   `tcctok.h` (3 tokens after TOK___AUTO_TYPE), `tccgen.c` parse_btype() shares the typeof case
   and additionally clears VT_CONSTANT|VT_VOLATILE|VT_RESTRICT.
   Problem: unknown identifier -> only an implicit-declaration warning, so Kconfig's
   CC_HAS_TYPEOF_UNQUAL probe passed and 21 kernel objects then failed on real uses.
   Verification: const volatile int -> plain int (sizeof, assignable); plain typeof unchanged;
   `make test` passes.

9. 2026-10-20, APPLIED (uncommitted), `include/tccdefs.h`: `__builtin_add_overflow`,
   `__builtin_sub_overflow`, `__builtin_mul_overflow` as statement-expression macros
   (helpers __tcc_ovf_neg/__tcc_ovf_mag/__tcc_ovf_store): exact result as sign+magnitude in
   64 bits, compared with the range of *r; operands evaluated once.
   Problem: kernel overflow.h (check_*_overflow, size_mul, kmalloc_array...) needs them;
   141 files in the built directories.
   Verification: harness of 1,311,264 (type-pair x value-pair x result-type) cases compiled
   with tcc gives the same output hash as gcc's native builtins (scratch: scratchpad/ovf/);
   `make test` passes. Limitation: operands wider than 64 bits unsupported (tcc has none).

10. 2026-10-20, APPLIED (uncommitted), GCC flag output constraints `"=@cc<cond>"`: `tcc.h`
    (ASMOperand.flag_cc), `i386-asm.c` (constraint_priority '@', asm_parse_cc(), asm_gen_setcc(),
    asm_compute_constraints case '@' allocating a general register [al..bl only on i386],
    asm_gen_code emitting `setcc %reg8; movzbl %reg8,%reg32` before the output store).
    Problem: the kernel's bitops (variable_test_bit etc., 11 files) use "=@ccc"/"=@ccz" and
    tcc rejected the '@' constraint.
    Verification: bt/cmp/add/test cases incl. 5 flag outputs in one statement, aliases (z/nz/e/
    ne/s/o/l/c) and an output via pointer give the same results as gcc; `make test` passes.

11. 2026-10-20, APPLIED (uncommitted), `tccasm.c` .section/.pushsection: accepts the 'M' and
    'S' flags (SHF_MERGE/SHF_STRINGS) and the trailing entry size
    (`.pushsection name,"aM",@progbits,14`), stored in sh_entsize.
    Problem: the kernel emits that form for .altinstructions, __ex_table, .discard.* ->
    "end of line expected".
    Verification: readelf shows entsize on the created section; `make test` passes.

12. 2026-10-20, APPLIED (uncommitted), `tccasm.c`: two-pass assembly of inline asm statements
    (asm_pass_* helpers near the top; hooks in asm_new_label1 [record], asm_expr_unary forward
    labels [predict], asm_expr_sum [resolve], tcc_assemble_inline [pass loop];
    asm_section_sym excluded from recording).
    Problem: GNU as resolves differences of labels defined later in the statement by relaxation
    (".byte 775f-774f", the ".skip" padding of the kernel's ALTERNATIVE()); tcc's single pass
    errored "invalid operation with label".
    Fix: pass 1 assembles with such differences as 0 and records label positions, the output
    is rolled back (section data_offset + relocs, but NOT .symtab/.strtab/.hash: truncating
    those aliased ELF symbol indexes, found by debugging), pass 2+ uses the recorded values
    for forward references and repeats until positions are stable (max 8 passes).
    Verification: a copy of the kernel's ALTERNATIVE() asm yields a .altinstructions section
    byte-identical to gcc's (lengths 7/7, flags AM, entsize 14), PC32 relocs, runs; `make test`
    passes. Limitation: debug line entries emitted during pass 1 are discarded with the data.

13. 2026-10-20, APPLIED (uncommitted), `tccasm.c` tcc_assemble_internal: `.2byte`, `.4byte`,
    `.8byte` (lexed as pp-numbers because they start with ".<digit>") are mapped to the
    .short/.long/.quad directive handlers. Kernel ALTERNATIVE() uses `.4byte ft_flags`.
    Verification: part of the alternatives test above.

14. 2026-10-20, APPLIED (uncommitted), `tccgen.c`: GCC "cast to union" extension
    (gen_cast_to_union() after cast_error(); dispatched from the cast site in unary() when the
    target is a union and the value is not a struct). Finds the non-bitfield member whose type
    matches, stores the value into a stack temporary of the union type and yields it as an
    lvalue; errors for incomplete unions, no matching member, or use outside a function.
    Problem: arch/x86/events/amd/ibs.c: `(union ibs_fetch_ctl)config`.
    Verification: scalar/double/initializer-list cases give gcc's results; the no-member case
    errors as in gcc; `make test` passes.

15. 2026-10-20, APPLIED (uncommitted), `tccasm.c` subst_asm_operands + `i386-asm.c`
    subst_asm_operand: GCC operand modifier `%a<op>` ("print as address": no '$' on a constant
    or symbol). Kernel percpu.h this_cpu_read_stable uses `%a[var]` with "i"(&var) (27
    objects failed with "invalid operand reference after %").
    Verification: `movq %a[src],%[val]` with "i"(&var) assembles to `mov var,%reg` with
    R_X86_64_32S (same as gcc); `make test` passes.

16. 2026-10-20, APPLIED (uncommitted), `i386-asm.c` asm_compute_constraints: a register
    variable (`register void *tos asm("r11")`) may appear as several operands of one asm
    statement (kernel irq_stack.h call_on_stack: "+r"(tos) and [tos] "r"(tos)); previously
    "asm regvar requests register that's taken already". The register is shared when the
    earlier operand holding it is the same variable (same vt->sym).
    Verification: test with "+r"/"r" of the same r11 variable; `make test` passes.

17. 2026-10-20, APPLIED (uncommitted), `tccgen.c`: forward `__attribute__((alias("t")))`
    (target defined later in the unit; every kernel SYSCALL_DEFINEx). PendingAlias list +
    resolve_pending_aliases() called from tccgen_compile() after gen_inline_functions();
    undefined targets are reported with tcc_error_noabort.
    Verification: function and variable aliases to later static definitions work; missing
    target errors; `make test` passes.

18. 2026-10-20, APPLIED (uncommitted), `tccasm.c` subst_asm_operands: an array object given
    to an "m" constraint is substituted as a memory reference (`arr(%rip)`) instead of its
    address constant (`$arr`), which produced "bad operand with opcode 'btl'" for the kernel's
    x86_this_cpu_variable_test_bit ([var] "m"(cpu_info.x86_capability)).
    Verification: btl with "rI"/"Ir" constant and variable bit numbers compiles; `make test`.

19. 2026-10-20, APPLIED (uncommitted), `x86_64-asm.h`: new instructions rdtscp, clac, stac,
    xgetbv, xsetbv, monitor, mwait (0F 01 group), rdrand/rdseed (16/32/64-bit register
    forms), rdpid; and the pre-existing `swapgs` entry (0x0f01 /7 OPC_MODRM, which failed with
    "bad MODR/M opcode without operands") rewritten as an OPC_0F01 entry.
    Verification: every encoding byte-identical to GNU as; `make test` passes. (x86_64 table
    only; i386-asm.h has a different layout and was not touched.)

20. 2026-10-20, APPLIED (uncommitted), `tccgen.c` block() label definition: MISCOMPILE FIX.
    When a label was reached both by plain forward gotos and by gotos leaving a cleanup scope
    (`__attribute__((cleanup))`), only the pending-cleanup list was resolved and the plain
    jump chain was left unpatched (jumps to garbage / crash; objtool: "can't find jump dest"
    in fs/select.o do_sys_poll). Now `gsym(s->jnext)` always runs after the pending list.
    Verification: scratch gc.c crashed under `tcc -run` before, now prints the expected
    values; `make test` passes.

21. 2026-10-20, APPLIED (uncommitted), `tccpp.c` + `tcctok.h`: `_Pragma("...")` operator
    (was not implemented at all: "identifier expected"). next() became next1(); next() handles
    TOK___PRAGMA: GCC/clang pragmas are ignored silently (like #pragma GCC diagnostic),
    anything else gets an "ignored" warning. Kernel __diag_push()/__diag_ignore() use it.
    Limitation: `_Pragma("pack(...)")` is not applied (warning).

22. 2026-10-20, APPLIED (uncommitted), `tccgen.c` unary() + `tcctok.h` (TOK_builtin_strlen,
    TOK_strlen) + `include/tccdefs.h` (strlen removed from the __BOTH list, keeps __BOUND):
    `__builtin_strlen("literal")` folds to a constant (kernel MODULE_INFO/module_param use it
    in _Static_assert: "constant expression expected" in 12 objects); other arguments call
    strlen() with a size_t result (REG_IRET pushed as for other helper calls).
    Verification: static assert and initializer fold; runtime cases 6 5 0; tests2/117 passes.

23. 2026-10-20, APPLIED (uncommitted), `i386-asm.c` asm_opcode: a segment register name used as
    an instruction prefix on the same line ("ds clflush %0", "cs nop") emits the prefix byte
    and continues with the instruction (synthetic ';' like lock/rep).

24. 2026-10-20, APPLIED (uncommitted), `x86_64-asm.h` + `i386-asm.c`: monitorx, mwaitx,
    clflushopt, clwb, and invpcid via a new OPC_0F38 instr_type flag (three-byte opcode map;
    the table's opcode field is 16 bits so the map byte cannot be in the opcode).
    Verification: all byte-identical to GNU as.

25. 2026-10-20, APPLIED (uncommitted), GCC `__attribute__((transparent_union))`: `tcc.h`
    (SymAttr.transparent), `tcctok.h`, `tccgen.c` parse_attribute/struct_decl/gfunc_param_typed
    (argument converted with gen_cast_to_union, which now decays arrays/functions before
    matching a member). Kernel: release_pages(union release_pages_arg) in fs/splice.c, mm/.
    Verification: pointer, array and int cases equal gcc's results; `make test` passes.

26. 2026-10-20, APPLIED (uncommitted), `tccasm.c` asm_fixup_local_label_relocs(): after an
    inline asm statement, relocations against local labels ("L..N", ".L*") become
    section-relative (section label symbol + offset), as GNU as emits them; objtool reads
    .discard.annotate_insn/.altinstructions entries that way ("bad .discard.annotate_insn
    entry: 0 of type 8"). REL targets adjust the in-place addend.
    Verification: alt.o relocs now `L..text + 12` like gcc's `.text + e`; runs; cross-test ok.

27. 2026-10-20, APPLIED (uncommitted), `tccasm.c` + `tcctok.h` + `tcc.h`/`tccgen.c` (asm_free_macros
    from tccgen_finish): GNU as macro facility for inline asm: `.macro name p[:req]..`/`.endm`/
    `.purgem`, `\param`, `\@`, `\()`, keyword and positional arguments; `.irp var,items`/`.endr`;
    `.if expr`/`.ifc a,b`/`.ifnc`/`.else`/`.endif` (false branches skipped with nesting);
    `.error "msg"`. Bodies are kept as text (GNU as semantics are textual) and assembled again
    from a buffer (asm_assemble_text); '\' tokens are accepted while assembling
    (PARSE_FLAG_ACCEPT_STRAYS). Needed by the kernel's _ASM_EXTABLE_TYPE_REG (msr.h, segment.h,
    gsseg.h, fpu/legacy.h: 17 objects).
    Verification: the kernel's extable_type_reg macro produces the expected 12-byte entry
    with the register number of the register actually used; nested .irp/.if produce the
    expected bytes; `.error` fires; `make test` passes.

28. 2026-10-20, APPLIED (uncommitted), `x86_64-asm.h`: xsave/xsave64, xrstor/xrstor64,
    xsaveopt/xsaveopt64, xsavec/xsavec64, xsaves/xsaves64, xrstors/xrstors64 (OPC_48 for the
    64-bit forms, like fxsaveq). Kernel arch/x86/kernel/fpu.

29. 2026-10-20, APPLIED (uncommitted), `tccgen.c` unary() + `tcctok.h` + `include/tccdefs.h`:
    `__builtin_{clz,ctz,popcount,ffs}{,l,ll}` are compiler builtins now: folded for constant
    arguments (kernel ilog2() in array designators -> "constant expression expected"), else a
    call to the same-named libtcc1 function as before (declarations removed from tccdefs.h;
    clrsb/parity still declared there).
    Verification: designators and _Static_assert fold; runtime values equal gcc's; `make test`.

30. 2026-10-20, APPLIED (uncommitted), `tccgen.c` decl0 function definition: a function placed
    in a named section (`__attribute__((section(".noinstr.text")))`) always makes that section
    executable (flags |= text's), not only when the attribute created the section. Before, a
    prior declaration with the attribute created the section as data-only (A), so objtool did
    not decode .noinstr.text/.init.text ("bad .discard.annotate_insn entry") and the kernel
    would have had non-executable code sections.

31. 2026-10-21, APPLIED (uncommitted), `x86_64-asm.h`: rdfsbase, rdgsbase, wrfsbase, wrgsbase
    (F3 0F AE /0../3, 32- and 64-bit register forms). Kernel arch/x86/include/asm/fsgsbase.h.
    Verification: 9 encodings (eax/rax/ecx/rcx/edx/rdx/r8d/r8/r15) byte-identical to GNU as;
    `make test` passes.

32. 2026-10-21, APPLIED (uncommitted), `tccgen.c` decl0 right after type_decl():
    `__attribute__((transparent_union))` placed after the declarator
    (`typedef union {...} release_pages_arg __attribute__((__transparent_union__));`, kernel
    include/linux/mm.h) or before the type now marks the union type (type.ref->a.transparent);
    fix 25 only saw the attribute directly after the union body.
    Verification: pointer args of both member types and a compound literal give gcc's output;
    `make test` passes.

33. 2026-10-21, APPLIED (uncommitted), `tccasm.c` asm_instr(): when nocode_wanted is set
    (after return/goto, dead branch of a constant condition, inside sizeof/typeof) the asm
    statement is consumed syntactically (balanced parentheses + ';') and not assembled, as
    GCC never assembles unreachable asm. Kernel arch/x86/kernel/cpu/common.c
    flag_is_changeable_p() has 32-bit `pushfl` asm after `if (IS_ENABLED(CONFIG_X86_64)) return`.
    Verification: dead `pushfl`, asm in `if (0)`, after `return` in a switch, and inside
    sizeof(({...})) compile and the program prints gcc's output; `make test` passes.

34. 2026-10-21, APPLIED (uncommitted), `tccelf.c` tccelf_end_file()/update_relocs() +
    is_asm_local_label(): assembler local labels (numeric `1:` = "L..<n>", and ".L*") that are
    LOCAL NOTYPE and defined are no longer written to the output symbol table, as GNU as does.
    A referenced one is replaced by an STT_SECTION symbol of its section (created on demand,
    one per section per file) with the label value added to the addend (RELA) or in place
    (REL, add32le). Input symbols are processed from a copy because the symtab is rewritten in
    place and the extra section symbols would overtake unread entries (found: corrupted
    symbols, 3 `.text` section symbols). Cause: the two-pass inline assembler (fix 12) rolled
    back section data but not the symtab, so each discarded pass left its `L..773` symbols,
    one in the middle of a `fxrstor64` -> objtool "L..773(): can't find starting instruction"
    (arch/x86/kernel/fpu/signal.o).
    Verification: signal.o has 0 local labels (was 400 of 724 symbols), objtool exit 0; a
    two-file program with `.quad 1b, 3b-1b` data relocs links and runs; `make test` passes.
    Note: tcc's own anonymous symbols are "L.<n>" (one dot) and are untouched; `.eh_frame`
    section symbols from tccdbg.c are pre-existing.

35. 2026-10-21, APPLIED (uncommitted), GCC global register variables
    (`register unsigned long current_stack_pointer asm("rsp");`, kernel arch/x86/include/asm/asm.h,
    also used as the asm output operand ASM_CALL_CONSTRAINT in ~17 headers): `tcc.h`
    (SymAttr.regvar replaces the unused bit), `tccgen.c` parse_btype (TOK_REGISTER sets it),
    merge_symattr, decl0 file-scope path (register + asm label naming a register ->
    `VT_STATIC` per-unit slot, VT_EXTERN cleared; error if the label is not a register) and
    unary() (every read first emits `store(reg, slot)`, i.e. `mov %rsp, slot(%rip)`, unless
    nocode_wanted). Stores and asm operands use the slot as for local register variables.
    Problem: tcc treated the declaration as a tentative global definition -> every object
    defined a global `rsp` in .bss (483 "multiple definition of `rsp'" at the vmlinux.o link)
    and reads returned the memory contents (0), breaking on_thread_stack().
    Verification: two-TU program: reads equal `mov %rsp` within a frame, "+r"(regvar) asm
    with a call works, link has one LOCAL `rsp` slot per object; tcc `make test` passes;
    kernel init/main.o, kernel/entry/common.o rebuilt: `rsp` LOCAL, objtool clean.
    Limitation: a C store to the variable updates only the slot, not the register (GCC writes
    the register); the kernel never assigns current_stack_pointer in C.

--- Fixes 36-41 (2026-10-21): dead code that gcc never emits referenced undefined symbols at the
vmlinux link (link-time assertions, stubs of disabled subsystems). All verified with a gcc-oracle
program (scratch dce.c: identical output, no undefined references) and `make test`. ---

36. 2026-10-21, APPLIED (uncommitted), `tccgen.c` block() TOK_WHILE/TOK_FOR/TOK_DO +
    dead_loop_tokens()/replay_end(): a loop in unreachable code (nocode_wanted == CODE_OFF_BIT)
    used to get its whole body generated because gind() at the loop head turns code on (a label
    inside may be a goto target: tests2/87_dead_code.c). Now the rest of the statement is saved
    (head; body = block or simple statement; do-while tail), scanned for labels (identifier
    followed by ':' or __label__, conservatively), and if there is none the loop stays dead
    (CODE_OFF after each gind()); the tokens are then parsed from the saved copy. Bodies that
    are if/for/while/do/switch/case/default statements are not analysed (generated as before).
    Kernel: fs/super.c `if (IS_ENABLED(CONFIG_BLOCK)) while (... bdev_thaw(...))`.
    A first version that generated the condition at the back edge when a label made the body
    live was wrong (the body part before the label was missing) and was replaced. Second bug:
    when the body cannot be delimited the tokens read so far must be given back as a
    self-ending macro (0 terminator, begin_macro alloc 1, return NULL) so the parser continues
    with the file; with an explicit TOK_EOF the parser stopped ("expression expected before
    '<eof>'" in mm/vmalloc.c, oom_kill.c, hrtimer.c: scoped_cond_guard() bodies start with if).

37. 2026-10-21, APPLIED (uncommitted), `tccgen.c` TOK_SWITCH/TOK_CASE/TOK_DEFAULT +
    switch_fold_scan(), switch_t.fold/ncase/match/match_ind: a switch on a constant value
    (`switch (sizeof(x))` in percpu.h, uaccess.h, cmpxchg.h, atomic) with a braced body is
    pre-scanned from the saved tokens (case values via expr_const64; nested switch -> no fold)
    for the case that is taken; only that case label starts code, `default` only when no case
    matches, fall-through still works, and the dispatch is one direct jump. Removes the
    references to __bad_size_call_parameter, __xchg/__cmpxchg/__xadd_wrong_size,
    __put_user_bad, __get_user_bad (~700 at the link).

38. 2026-10-21, APPLIED (uncommitted), `tcc.h` FuncAttr.func_fold:2/func_fval:13 (the old
    spare bits), `tccgen.c` inline_fold_check() (called where a static inline body is saved)
    and the call site in unary(): a `static inline` function whose body is `{ }` (void) or
    `{ return <constant>; }` where the expression consists only of integer constants, enum
    values, typedef/type keywords, sizeof/alignof and side-effect free operators (no parameter
    names) and whose value is in -4096..4095, is folded at direct calls: arguments are still
    evaluated (side effects), then dropped, and the constant of the return type is pushed; no
    reference to the function. Kernel: IS_ENABLED()-style stubs (efi_enabled -> efi_init,
    is_x32_frame -> x32_setup_rt_frame, folio_test_hugetlb -> free_huge_folio, use_dma_iommu ->
    iommu_dma_*, shmem_mapping -> shmem_writeout, empty apply_retpolines(__retpoline_sites..)).
    Bug found on the way: CValue.i is unsigned, the range check needed (int64_t) casts.

39. 2026-10-21, APPLIED (uncommitted), `tcctok.h` (TOK_builtin_strcmp, helper TOK_strcmp) +
    `tccgen.c` unary(): `__builtin_strcmp(a, b)` with two string literals folds to -1/0/1,
    otherwise it calls strcmp() (arguments saved as tokens and replayed). Kernel
    kernel/sched/fair.c vruntime_cmp()/vruntime_op() select code with it (else
    __BUILD_BUG_vruntime_cmp()). Bug found on the way: cstr_cat(.., -1) copies without the NUL
    (use 0), which made the comparison read garbage.

40. 2026-10-21, APPLIED (uncommitted), `x86_64-gen.c` gen_bitscan() + `tcc.h` + `tccgen.c`:
    on x86_64 the non-constant `__builtin_clz/ctz/ffs{,l,ll}` are generated inline (bsr/bsf,
    `xor $bits-1` for clz, jnz/mov $-1/add $1 for ffs(0)==0) instead of calling the libtcc1
    function (the kernel has no libtcc1; fs/seq_file.c uses __builtin_clzll). popcount still
    calls. Verified against gcc for 8 values x 32/64-bit, incl. ffs(0).

41. 2026-10-21, APPLIED (uncommitted), `include/tccdefs.h` x86_64: `__builtin_va_arg` fetches
    integer-class arguments of 1..8 bytes inline (`__tcc_va_arg_gp`: gp_offset < 48 ->
    reg_save_area, else overflow_arg_area, both advanced by 8) and only calls __va_arg() for
    the other classes; the kernel (lib/vsprintf.c, kasprintf.c) has no __va_arg. Zero-sized
    structs must keep the __va_arg path (tcctest stdarg_for_struct: they take no slot), hence
    `sizeof(t) - 1 < 8`.

42. 2026-10-21, APPLIED (uncommitted), `tccgen.c` inline_fold_check() rewritten: instead of a
    token allow-list, the return expression is parsed for real with the parameters pushed into
    scope (sym_push as VT_LOCAL at local_scope+1, popped after), nocode_wanted = 1 (no code, no
    data), and side effects are detected while parsing: fold_side_effect() is called from
    vstore(), vpush_helper_func(), gv() of a volatile lvalue and the call site of unary() for
    non-folded calls, and counts only at the probe's own nocode level (dead arms of ?:, &&, ||
    and sizeof are deeper). A quick token look only rejects statements/asm/unknown names
    (member names after '.', '->', ',' and tags after struct/union/enum are fine). This folds
    transitively: `return 0 || is_ia32_compat_frame(ksig)`, `return is_vma_hugetlb_flags(&vma->
    flags)`, `return cpu_feature_enabled(X)` (constant ?: with calls in the dead arm). Value range
    is now -2048..2047 (func_fval:12, one bit went to func_used).
    Later refinements (same day): the probe is fold_probe_expr(fs, cast_to, term, &val); names
    starting with "__builtin_" are known (builtin tokens sit above TOK_UIDENT, so sym_find()
    fails for them: use_fxsr()/cpu_feature_enabled() were never probed); `({ ... })` statement
    expressions are allowed (a probe scope `cur_scope` is set up, `loc` saved) so dead arms with
    READ_ONCE() pass (is_rd_overutilized); a void body `{ if (<constant 0 expr>) <stmt> }`
    folds to empty (alternative.c __apply_fineibt); no probing with -g (debug_modes).
    Also dead_loop_tokens(): a label targeted only by a `goto` inside the saved loop and not
    referenced before (label_find) keeps the loop dead (scoped_cond_guard's `_label: break;`).
    Bug found on the way: a string literal inside the probe leaves an exhausted unget_tok()
    level on the macro stack (popped lazily on the next read), so end_macro() popped the wrong
    level ("declaration expected" after `static inline const char *f(void) { return "x"; }`,
    kernel string_choices.h, tcc tests/tcctest.h). New `end_macro_to(str)` in tccpp.c unwinds to
    the replayed string; used by replay_end() everywhere.

43. 2026-10-21, APPLIED (uncommitted), `tccgen.c` switch_fold_scan(): a nested braced switch
    inside the body is skipped (its cases are its own) instead of giving up; the kernel's
    this_cpu_xchg() nests `switch (sizeof)` in a case of another one (8 __bad_size_call_parameter).

44. 2026-10-21, APPLIED (uncommitted), `tccgen.c` save_stmt_tokens()/save_paren_tokens() used by
    dead_loop_tokens(): the loop body is saved by a recursive statement grammar (block; if/else,
    while, for, switch with their sub-statements; do-while; otherwise up to ';'), so bodies that
    start with `if` (the kernel's scoped_cond_guard() expansion) are analysed too; `else`, `case`,
    `default`, `__label__` at the start give up.

45. 2026-10-21, APPLIED (uncommitted), `tccgen.c` decl0 (non-deferred definitions) + unary() call
    site: a non-weak void function whose body is `{ }` gets func_fold = 1 (peeked with next()/
    unget_tok('{')), so direct calls to it are dropped and their arguments not referenced: the
    kernel's `void __init_or_module noinline apply_retpolines(s32 *start, s32 *end) { }` stubs
    called with __retpoline_sites/__return_sites/__cfi_sites/__ibt_endbr_seal (linker-script
    symbols that exist only with the mitigation).

46. 2026-10-21, APPLIED (uncommitted), `tccgen.c` decl0 + gen_inline_functions() + `tcc.h`
    (InlineFunc.sec/is_static, FuncAttr.func_used from attribute((used)) in parse_attribute/
    merge_funcattr): static non-inline functions are recorded like static inline ones and only
    emitted at the end of the unit when referenced (sym->c), as gcc -O2 drops unused static
    functions; exceptions: attribute used/constructor/destructor/alias definitions. The
    section attribute is now honoured for deferred functions (fn->sec, flags made executable),
    which also fixes `static inline __init` functions that landed in .text. An alias target that
    is a function gets its ELF symbol created at the alias declaration so it is emitted.
    Kernel: static helpers that are only called from folded-away code (mm/rmap.c
    try_to_unmap_poisoned_hugetlb_one -> huge_pte_dirty, kernel/sched/fair.c eenv_pd_max_util).

47. 2026-10-21, APPLIED (uncommitted), `tccgen.c` gen_opic(): `x & 0` and `x * 0` with a
    non-constant x (not in constant expressions) leave x evaluated (volatile x is loaded) and
    yield the constant 0; `mapping->host && (mapping->host->i_flags & S_DAX)` with S_DAX 0 then
    folds (mm/truncate.c -> dax_*).

Verification of 42-47: scratch dce2.c (transitive stubs with parameters, impure/volatile stubs
not folded, parameter shadowing a function name, side effects in dead arms, empty/weak functions,
unused/used/section/alias/address-taken/forward-declared statics, nested constant switch, dead
for-loop with if body) gives gcc's output and exactly the expected undefined symbols; `make test`.

48. 2026-10-21, APPLIED (uncommitted), `tccpp.c` pragma_parse() + `tcc.h` (TCCState.vis_stack/
    vis_stack_ptr) + `tccgen.c` decl0 (file-scope declarations without an explicit visibility
    attribute get the pragma's) + `x86_64-gen.c` sym_is_local() used by load()/store()/
    gen_modrm_impl(): `#pragma GCC visibility push(hidden|default|internal|protected)` / `pop`
    is implemented (it was silently ignored), and hidden/internal symbols are addressed like
    static ones (`lea sym(%rip)`, direct RIP-relative loads/stores, R_X86_64_PC32) instead of
    through the GOT. Problem: the kernel's position independent code (arch/x86/boot/startup/*.pi.o,
    the decompressor) force-includes include/linux/hidden.h; with tcc the `mov sym@GOTPCREL(%rip)`
    (fix 4) was relaxed by the non-PIE vmlinux link to an absolute `mov $sym` (48 c7 c0 imm32), so
    __startup_64() -> arch_test_bit(boot_cpu_data...) touched the kernel virtual address before
    paging was set up: page fault -> triple fault, no console output (first boot of the tcc-built
    bzImage, survey 13). gcc emits RIP-relative accesses there because of the pragma.
    Verification: hidden -> R_X86_64_PC32 and ELF HIDDEN, default -> REX_GOTPCRELX; two-file
    program with hidden/default globals gives gcc's output; `make test` passes.

49. 2026-10-21, APPLIED (uncommitted), `i386-asm.c` subst_asm_operand(): a constant "i"/"n"
    asm operand was printed with "%d" of an int, truncating 64-bit constants. The kernel's
    runtime_const_ptr() (arch/x86/include/asm/runtime-const.h, used for dentry_cache in
    fs/dcache.c) emits `mov %1,%0` with "i"(0x0123456789abcdefull) and later patches the 8
    immediate bytes at `1b - 8`; tcc produced `mov $-1985229329,%rax` (7 bytes, sign-extended
    imm32), so the patch overwrote the preceding `jmp`'s displacement -> jump to
    __d_alloc+0x18 with 0x80000000 added -> oops "unable to handle page fault for address
    ffffffff012e322b", panic in vfs_caches_init (second boot attempt, survey 14). Now "%lld".

50. 2026-10-21, APPLIED (uncommitted), `i386-asm.c` parse_operand()/asm_opcode(): an immediate
    in 2^31..2^32-1 also gets the OP_IM64 bit (it is an imm32 for 32-bit instructions but
    `mov $0x80000000,%rdi` sign-extended it to 0xffffffff80000000), and for a 64-bit register
    destination the generic 0xb0 (register-sized) mov entry is always skipped, so values that
    fit int32 take the 0xc7 form and the others the imm64 (movabs) entry. 10 encodings
    byte-identical to GNU as (movabs is still not a known mnemonic; the kernel's C code does
    not use it). `make test` passes.

--- Fixes 51+ come from building musl 1.2.6 and busybox with tcc for the tcc-linux initramfs ---

51. 2026-10-21, APPLIED (uncommitted), `tccasm.c` asm_expr_unary() identifier case.
    Problem: the assembler rejected `call exp2l@PLT` / `jmp setjmp@PLT` ("end of line
    expected"); musl's hand-written x86_64 asm (src/math/x86_64/expl.s,
    src/signal/x86_64/sigsetjmp.s) and gcc -fPIC output use the suffix.
    Fix: after a symbol, accept `@PLT` and ignore it (call/jmp already emit R_X86_64_PLT32);
    any other `@suffix` is a clear "unsupported symbol suffix" error instead of a syntax error.
    Verification: objdump -dr byte- and reloc-identical to GNU as for call/jmp sym@PLT;
    `tests/asmtest.S` gained `call L4@PLT` / `jmp L4@PLT` (compared against gas by the asmtest
    target); `make test` ALL TESTS PASSED.

52. 2026-10-21, APPLIED (uncommitted), `i386-asm.c` (constraint_priority, asm_compute_constraints,
    subst_asm_operand, asm_gen_code, asm_clobber) + `x86_64-gen.c` NB_ASM_REGS 16 -> 26 with
    NB_ASM_GREGS 16 for the general-register loops.
    Problem: inline asm constraints "x" (SSE register), "t"/"u" (x87 st(0)/st(1)), "X" (any
    operand) and clobbers "st"/"st(N)"/"xmmN" were "unknown constraint" / "invalid clobber
    register"; all 18 musl src/math/x86_64/*.c files (fabs, sqrt, lrint, llrint, rintl, fmodl,
    remainderl, remquol, ...) use them.
    Fix (x86_64 only, #ifdef TCC_TARGET_X86_64): the asm allocator tracks xmm0-7 (TREG_XMM0..7)
    and st(0)/st(1) (TREG_ST0, pseudo TREG_ST1) besides the 16 GPRs; "x" needs a float/double
    operand and takes a free xmm register (load()/store() already know movd/movq for xmm);
    "t"/"u" need a long double, "u" is input-only; operands print as %xmmN / %st / %st(1);
    loads happen in three passes (GPR/xmm, then st(1), then st(0)) so the x87 stack is in the
    order the asm expects; after the asm, "=t"/"+t" outputs are stored with store() (keeps
    st(0)) followed by `fstp %st(0)`, and every x87 input not tied to an output is popped
    unless the asm clobbered "st"/"st(1)" (GCC's rule: a clobbered x87 input was popped by the
    asm itself), so lrintl's `"fistpll %0" : "=m"(r) : "t"(x) : "st"` gets no extra pop.
    "X" behaves like "g". st/xmm clobbers do not block allocation (tcc holds no live values
    in them across an asm statement thanks to save_regs()).
    Verification: a test file with all 13 musl patterns (plus operands through pointers and
    1000 iterations to check x87 stack balance) gives the same output as gcc, except remquol's
    quotient where tcc matches glibc (3 / -4) and gcc's build of the musl snippet does not;
    generated fmodl code is `fldt y; fldt x; fprem; fnstsw; fld %st; fstpt x; mov %ax; fstp;
    fstp`; `make test` ALL TESTS PASSED.

53. 2026-10-21, APPLIED (uncommitted), `libtcc.c` tcc_set_linker()/args_parser_add_group()/
    tcc_add_group() + `tcc.c` main file loop + `tcc.h` (struct filespec.group, PUB_FUNC
    tcc_add_group).
    Problem: `-Wl,--start-group ... -Wl,--end-group` was "unsupported linker option"; busybox
    links 30 per-directory lib.a archives with circular references (applets -> coreutils ->
    libbb -> ...) inside a group, and without it tcc's single pass left ~400 `*_main` and
    libbb symbols unresolved (archives are only searched when they are reached).
    Fix: the two options become marker entries in s->files; at --end-group the archives of the
    group (-l entries and plain files starting with "!<arch>\n"; sources and objects are
    skipped) are added again until a pass changes neither the number of symbols nor the number
    of undefined ones, like GNU ld's rescan. --end-group without --start-group is an error.
    PUB_FUNC because tcc.c calls it (the dlltest links tcc.c against libtcc.so).
    Verification: a 3-object circular case (main -> liba.a:a -> libb.a:b -> liba.a:a_helper)
    fails without and links with the group, also with -l names and with objects inside the
    group; GNU ld behaves the same; busybox links; `make test` ALL TESTS PASSED.

54. 2026-10-21, APPLIED (uncommitted), `tccgen.c` inline_fold_check(), decl0() empty-function
    case, unary() call site.
    Problem: the trivial-body fold (fixes 38/45) lived only in the function *type* (FuncAttr
    func_fold), so every symbol sharing that type Sym was folded too: musl's exit.c has
    `static void dummy(){}` and `weak_alias(dummy, __stdio_exit)` = `extern __typeof(dummy)
    __stdio_exit __attribute__((weak, alias("dummy")))`; the call `__stdio_exit()` in exit()
    was dropped although the link resolves the weak alias to the real __stdio_exit.o, so
    stdout was never flushed at exit: `hexdump -C`/`od` lost their last partial buffer.
    Fix: the defining symbol's token is stored in the function type Sym's `c` field (unused
    for function types, -1) when func_fold is set, and unary() folds only a direct call whose
    symbol token matches; weak aliases and `extern __typeof(f) g;` declarations keep the call.
    Verification: test with a weak alias overridden by a strong definition and a `__typeof`
    declared second function: tcc output equals gcc -O2 (calls kept, `dummy()`/`zero()` still
    folded); musl's exit() calls __stdio_exit again (objdump); busybox hexdump/od output equals
    the gcc build's; `make test` ALL TESTS PASSED.

55. 2026-10-21, APPLIED (uncommitted), `x86_64-asm.h` (table), `i386-asm.c` (OPC_0F3A, map byte
    insertion, xmm8-15 operands, sha256rnds2 3-operand form), `i386-tok.h` (xmm8-15 tokens),
    `tccasm.c` + `tcctok.h` (`.octa`), `tests/asmtest.S`.
    Problem: busybox's SHA1/SHA256 hwaccel `.S` files (CONFIG_SHA*_HWACCEL, defconfig) need
    xorps, movhlps, shufps, pshufb (SSSE3), palignr, pinsrd, pextrd (SSE4.1), sha1rnds4,
    sha1nexte, sha1msg1/2, sha256rnds2 (with an explicit `%xmm0` first operand), sha256msg1/2
    (SHA-NI), `%xmm8`-`%xmm15`, and `.octa` 128-bit constants for the shuffle masks; movaps/
    movups register-to-register forms were "bad operand" because the table gave the load forms
    an `OPT_EA | OPT_REG32` source (a general register is invalid there, an xmm register is).
    Fix: new table entries (0x66 prefix in the high opcode byte as for the existing 0x66..
    entries, map from the new OPC_0F3A flag or OPC_0F38); the 0F 38/0F 3A map bytes are ORed
    into the opcode right after the OPC_0F expansion so that the later special cases (imul,
    int3, arith `v <= 5`) never see e.g. pshufb's 0x00; `%xmm8-15` are tokens outside the
    8-per-class register block, parse_operand() gives them OP_SSE with reg 8-15 and asm_rex()
    already emits REX.R/REX.B for them; `sha256rnds2 %xmm0, src, dst` drops the implicit
    operand (error if it is not %xmm0); `.octa` parses hex/decimal literals (optionally
    negated) into two 64-bit halves without __int128 (tcc self-hosts) and emits 16 bytes LE.
    Verification: a 38-instruction test file (all forms incl. memory, RIP-relative and
    xmm8-15 operands) disassembles identically to GNU as; the `.text.sha1_process_block64_shaNI`
    (508 bytes) and `.text.sha256_process_block64_shaNI` (661 bytes) sections of the two
    busybox objects and the 6 `.octa` constants are byte-identical to GNU as; busybox
    sha1sum/sha256sum of 14 sizes (0..1000000 bytes) match coreutils on a SHA-NI host (so the
    hwaccel code actually ran) and the "abc" test vectors; the forms are appended to
    tests/asmtest.S (that target's gas reference is already broken by the host binutils on
    `lar`, unrelated); `make test` ALL TESTS PASSED.

56. 2026-10-21, APPLIED (uncommitted), `tccpp.c` parse_define().
    Problem: in a `.S` file a macro body is tokenized with PARSE_FLAG_ASM_FILE cleared (so
    that `#` is not a comment there), and with dollars_in_identifiers (on by default) `$`
    then starts an identifier: `#define IMM $0x50` + `mov IMM, %eax` silently assembled to
    `mov 0x0,%eax` with an R_X86_64_32S relocation against a symbol named `$0x50`;
    `#define SHUF(a,b,c,d) $((a)+((b)<<2)...)` gave "register expected" (busybox's shufps).
    Fix: while parsing a #define in an asm file, `$` is temporarily removed from the identifier
    characters (set_idnum('$', 0), restored at the end, like the existing '.' handling for
    macro parameter lists), so it stays the immediate marker exactly as when assembling.
    Verification: `mov IMM, %eax` through a macro gives `b8 50 00 00 00` like GNU as; the
    SHUF() macro assembles; C files still accept `$` in identifiers (`int $x`);
    `make test` ALL TESTS PASSED.

Wrapper/config (not tcc): `minimal/tcc-kcc` passes -U__OPTIMIZE__ (kernel compiler_types.h
documents it: __compiletime_assert -> undefined __compiletime_assert_N when the compiler does
not fold); `minimal/tcc.config` sets SECTION_MISMATCH_WARN_ONLY=y (static inline __init-only
helpers are real .text functions with tcc -> benign modpost mismatches).
K5. 2026-10-21, APPLIED (uncommitted), `include/linux/seqlock.h`: `|| defined(__TINYC__)` in the
    #if that selects the empty `__scoped_seqlock_bug()` stub (the extern canary assumes the
    compiler proves ss_done impossible after inlining).
    2026-11-06: DROPPED from the series (with K6, patch 0005). The same empty stub is now
    `kernels/linux/tcc-canary.h`, given to every kernel compile by `KCFLAGS=-include` from
    scripts/build.sh and build-kernel.c; the tree is unchanged here (PORT-NOTES, the
    vanilla-kernel section).
K6. 2026-10-21, APPLIED (uncommitted), `include/linux/seqlock.h`: under `__TINYC__`
    `__scoped_seqlock_invalid_target()` is an empty static inline instead of the extern canary
    (the switch on the constant target is only folded after inlining).
K7. 2026-10-21, APPLIED (uncommitted, semantics-preserving, unguarded), `arch/x86/kernel/fpu/
    signal.c`: `ia32_fxstate_possible()` macro (X86_32 || IA32_EMULATION) used where
    ia32_fxstate is tested (copy_fpstate_to_sigframe, __fpu_restore_sig), so the code paths
    with convert_to/from_fxsr() are dead without propagating the constant through the variable.
K8. 2026-10-21, APPLIED (uncommitted, semantics-preserving), `kernel/dma/direct.c`:
    `if (IS_ENABLED(CONFIG_ARCH_HAS_DMA_SET_UNCACHED) && set_uncached)` (arch_dma_set_uncached).
K9. 2026-10-21, APPLIED (uncommitted, semantics-preserving), `kernel/dma/direct.c`:
    `if (!IS_ENABLED(CONFIG_DMA_COHERENT_POOL)) { WARN_ON_ONCE(1); return NULL; }` instead of
    `if (WARN_ON_ONCE(!IS_ENABLED(..)))` (the constant does not survive WARN_ON_ONCE's local).

Port notes: PORT-NOTES.md in this directory; the patch series: ../patches/ (formerly the diffs in
/home/nika/Documents/linux-claude/patches/).

Wrapper (not tcc): until fix 60 `tcc-kcc` routed the arch/x86/entry/vdso/ C files to gcc
(the vDSO is userspace linked without libc and tcc emitted memcpy calls there); since
2026-10-22 nothing goes to gcc (see the entries below and `kernels/linux/tcc-kcc`).

57. 2026-10-22, COMMITTED, `x86_64-asm.h`: lretq (0x48cb, also with an imm16), movabs/movabsq
    (always the 10-byte REX.W B8+r imm64 form, like GNU as), `ud1 r/m, r` (0F B9 /r, the
    kernel's "ud1 (%edx), %rdi" reachability annotation in arch/x86/entry/entry.S), sysretl
    (plain 0F 07); later in the day (fix 68) also bswap of a 64-bit register, the SSE2
    integer forms movdqu, movdqa, paddq, pshufd, pslldq, psrldq, punpcklqdq, punpckhqdq.
    Verification: encodings byte-compared with GNU as on snippets of every form.

58. 2026-10-22, COMMITTED, `libtcc.c`, `tcc.c`, `tccasm.c`, `tcc.h` (asm_text_only): `-S`.
    Problem: Kbuild makes include/generated/asm-offsets.h (and bounds.h, rq-offsets.h,
    devicetable-offsets.h) from `cc -S` output: the `.ascii "->SYM $value comment"` lines that
    `asm volatile("\n.ascii \"->" #sym " %0 " #val "\"" : : "i"(val))` produces. tcc had no -S
    at all ("invalid option").
    Fix: -S is accepted like -c for the compiler action (the "i" operands must be evaluated);
    in that mode every asm statement is written to the output file as text after operand
    substitution instead of being assembled, and -MD/-MMD still write the dependency file.
    Verification: the kernel's asm-offsets pattern gives exactly gcc's `.ascii` lines; Kbuild's
    sed turns them into the same #defines; the kernel's four offsets files are generated by tcc.

59. 2026-10-22, COMMITTED, `tccasm.c`, `tccpp.c`, `tcctok.h`: assembling the kernel's `.S` files.
    Problem: the kernel's x86 assembly (entry_64.S, head_64.S, the lib/ routines, the boot and
    realmode code, the alternative/annotation headers) uses GNU as features tcc lacked: macro
    bodies had to be re-created from tokens (which lost adjacency: `\op\()_safe_regs`), quoted
    macro arguments kept their quotes, arguments separated by blanks or in parentheses were
    not split like GNU as (`idtentry 0 asm_exc_de exc_de has_error_code=0`,
    `ftr2=ALT_NOT(X86_FEATURE_ALWAYS)`), no `:req`/`:vararg`/defaults, no `.elseif`/`.ifdef`/
    `.ifb`/`.ifeq` family, no `.incbin`, `.comm`, `.local`, `.zero`, `.uleb128`, `.equ`,
    `.print`, `.err`, `.cfi_*`; `.type name STT_FUNC` without a comma; `.section` ignored
    `@nobits` (the decompressor's `.pgtable` became PROGBITS with 24 KB of zeros) and gave
    every new section SHF_ALLOC; `.word`/`.byte` of a symbol were errors; `.if \base == %rsp`
    (unwind hints) and `$0x0700a169U` (cpufeaturemasks.h) were expression errors; the `.skip`
    padding of the ALTERNATIVE macros subtracts labels defined later in the *file*, which only
    the inline-asm two-pass handled; tccpp did not predefine `__CHAR_BIT__`/`__SIZEOF_*__` for
    assembler files (asm-generic/bitsperlong.h: "Inconsistent word size") and a `##` paste
    that does not form one token (`.L__sym_size_##\name`) inserted a blank.
    Fix: macro bodies and invocation lines are kept as text reconstructed from the
    preprocessed tokens with blanks preserved (PARSE_FLAG_SPACES) and strings as written;
    GNU-as argument splitting; parameters with qualifiers and defaults; `.exitm`, `.irpc`,
    `.rept` on text; the conditional family with proper nesting; the directives above;
    `.section` flags replace the defaults, which depend on the name as in GNU as, and the type
    is honoured; 8/16-bit relocations; registers compare by identity in expressions; C
    integer suffixes; a whole file is assembled twice when needed, via tccpp's new
    `preprocess_restart()` (re-reads the file keeping the token table and symbols, dropping
    the file's #defines and the include-once cache); asm-mode predefines; glued pastes.
    Verification: all 42 x86_64 `.S` files of the kernel assemble; `make test` passes; the
    kernel built from them boots (see K10-K12 and the port notes).

60. 2026-10-22, COMMITTED, `tccgen.c`, `x86_64-gen.c` (gen_struct_fill), `libtcc.c`
    (-fno-builtin, -ffreestanding), `i386-gen.c` (gen_struct_fill, fix 67).
    Problem: the vDSO is linked with --no-undefined and without libc; lib/vdso/getrandom.c
    copies with `__builtin_memcpy(&v, src, sizeof v)` and tcc called memcpy/memset for those
    and for the zero-filling of local initializers (init_putz). GCC expands constant-size
    memcpy/memset inline.
    Fix: a call of memcpy or memset (by either name, also the `__builtin_` declarations with
    asm("memcpy")) whose length is an integer constant up to 4096 becomes the struct-copy
    sequence or `rep stosb`, with the destination as the expression value; init_putz uses the
    fill; -fno-builtin/-ffreestanding (the kernel's real-mode code wants its own memcpy) and
    bounds checking keep the calls. Patch 0069: the do_bounds_check test needs
    CONFIG_TCC_BCHECK (the guest tcc is configured without it).
    Verification: against gcc on a program covering all size classes, return values, nested
    calls, a 0-length copy with a side-effecting argument, struct copies, a 4800-byte memset
    (stays a call); vgetrandom.o has no undefined memcpy/memset; `make test`.

61. 2026-10-22, COMMITTED, `include/limits.h` (new).
    Problem: with `__GNUC__` defined, glibc's <limits.h> expects the compiler's own limits.h
    (GCC's `_GCC_LIMITS_H_` guard, `#include_next`) and defines INT_MAX & co. only when the
    compiler is not GCC. The kernel's host tools (tools/include) need `__GNUC__` (for
    `__must_be_array`), so `kernels/linux/tcc-hostcc` claims GCC 4.2 and host tools failed with
    "include file 'limits.h' not found" / INT_MAX undeclared.
    Fix: a limits.h with the C limits and `#include_next <limits.h>`, no include guard of its
    own (the directory is on the search path twice, -I and -B, and each copy must pass on).
    Verification: INT_MAX/LONG_MAX/PATH_MAX match gcc with and without the GCC claim.

62. 2026-10-22, COMMITTED, `libtcc.c`, `tcc.h`: `-m16`, `-mregparm=N`, GCC `-m` options.
    Problem: the kernel's arch/x86/boot/*.c are compiled with REALMODE_CFLAGS (`-m16
    -mregparm=3 -march=i386 -mpreferred-stack-boundary=2 ...`) and the x86_64 tcc could not
    produce 16-bit i386 code.
    Fix: `-m16` on the x86_64 tcc execs `i386-tcc -m16` (like -m32 already did); the i386 tcc
    sets the 16-bit code mode for the code generator and the assembler (`.code16gcc`
    semantics); `-mregparm=N` makes GCC's register argument passing the default calling
    convention; the other `-m` options are accepted. `scripts/build.sh` builds `i386-tcc` in
    the host-tcc step.

63. 2026-10-22, COMMITTED, `i386-asm.c`, `i386-tok.h`, `x86_64-asm.h`, `Makefile`, `tccelf.c`,
    `i386-link.c`: one x86 assembler with runtime `.code16`/`.code16gcc`/`.code32`/`.code64`.
    Problem: the kernel switches code mode inside one object (compressed/head_64.S and
    la57toggle.S: .code32 then .code64 in an ELF64 object; realmode/trampoline_64.S,
    reboot.S, boot/pmjump.S: .code16/.code32/.code64 in an ELF32 object); tcc's assembler
    decided everything at compile time from the target.
    Fix: one instruction table (x86_64-asm.h, also for the i386 build; i386-asm.h removed)
    and one token set; 0x66/0x67 rules, GNU `.code16gcc` defaults (call/ret/jmp/push/pop
    32-bit), rel16/disp16 with R_386_16/PC16/8/PC8, REX and 64-bit registers only in 64-bit
    mode, OPC_NO64/OPC_ONLY64 entries, GNU as's prefix order for same-line lock/rep/addr32/
    data16, GNU relocation types in .code32 of ELF64 (R_X86_64_32/PC32), ~40 new mnemonics,
    REL in-place addends added in the field width (rel_add_addend).
    Verification (`tests/m16-check.sh asm`): 168 .code16gcc, 168 .code16, 174 .code32 (i386),
    174 .code32 (x86_64) and 108 .code64 (ELF32) snippets byte-identical to GNU as, including
    relocations.

64. 2026-10-22, COMMITTED, `tccgen.c`: a tentative definition followed by an initialized
    definition in a named section (`static __videocard video_vga;` ... `= { ... }` in the
    boot video drivers) made the section NOBITS without data (upstream tcc crashes too).
    Fix: the section becomes PROGBITS again and the definition reuses the tentative slot (no
    zeroed duplicate entry in `.videocards`).

65. 2026-10-22, COMMITTED, `i386-gen.c`, `tccgen.c` (post_type): 16-bit code generation and
    GCC's regparm.
    Fix: with -m16 every instruction gets the operand/address size prefixes GCC's -m16 output
    has (prolog, inline-asm register loads, flag-output movzbl included); GCC's regparm
    assignment (dword-wise, long long = 2 registers, structs in registers while they fit,
    the first non-fitting argument stops, floats skip, the sret pointer is the first argument
    in %eax and not callee-popped, variadic functions on the stack); -mregparm's default is
    applied in post_type; indirect regparm calls go through `call *disp(%ebp)` (all three
    allocatable registers carry arguments); inline `rep movsl` struct copies (and, fix 67,
    `rep stosb` fills).
    Verification (`tests/m16-check.sh codegen regparm`): all 20 arch/x86/boot/*.c compiled
    with -m16 and -m32 give identical instruction streams (objdump -M i8086 vs -M i386);
    gcc-main + tcc-callee, tcc-main + gcc-callee and tcc + tcc 32-bit programs pass 12
    regparm cases; the kernel's boot objects copy.o, realmode header.o and stack.o are byte-
    and relocation-identical to GNU as's.

66. 2026-10-22, COMMITTED, `tests/m16-check.sh` (+ m16-asm-cmp.sh, m16-file-cmp.sh, the
    snippet lists m16-asm-16/32/64.txt, tests/m16/regparm_*.c): the verification of fixes
    62-65 as a script (codegen, asm, files, regparm, link).

    Follow-up 2026-10-22 (before publishing): m16-file-cmp.sh had the kernel build directory
    hard-coded as an absolute path of this machine; it now takes $KBUILD like m16-check.sh
    (which exports KBUILD and KSRC), default ../../build/x86_64/linux relative to the tcc tree.
67. 2026-10-22, COMMITTED, `tccasm.c`, `i386-asm.c`, `i386-gen.c`: fixups after merging the
    -m16 work with fix 59: a named label defined later in the file is known in the second
    pass (`.skip 32 - (.Lret1 - 1f)` in entry_64.S); `sym - 1f` with a forward local label of
    the current section is PC-relative like with a defined one (`.byte start_of_setup-1f` in
    the boot header); gen_expr8/16 use gen_expr32's PC-relative convention; gen_struct_fill
    for i386.
    Verification: a file of .long/.word/.byte "sym - label" expressions across sections links
    to GNU as's bytes for ELF64 and ELF32.

68. 2026-10-22, COMMITTED, `tccasm.c`, `i386-asm.c`, `x86_64-asm.h`, `tcc.c`: the SSSE3
    crypto assembly and the linker scripts.
    Problem: lib/crypto/x86/sha256-ssse3-asm.S, sha256-ni-asm.S and blake2s-core.S define
    register aliases (`X0 = %xmm4`, `CTX = %rdi`, rotated inside macros: `X_ = X0`), use
    `&&` in `.if`, write displacements as `(\i + 12)*4(%rsi)` and need movdqu/movdqa & co.;
    Kbuild preprocesses the linker scripts with `cc -E -MMD` and tcc wrote no dependency file
    for -E (fixdep failed).
    Fix: register aliases usable wherever a register is (also as base/index); `&&`/`||`
    (results 1/0 like GNU as); a parenthesized displacement is an expression, not `(%reg)`;
    the SSE2 forms (see 57); -E writes -MD/-MMD.
    Verification: the three files assemble to the same sizes as GNU as (instruction streams
    equal except jump encodings and alignment padding); a snippet of every new form matches
    GNU as byte for byte.

69. 2026-10-22, COMMITTED, `i386-asm.c` (gen_expr32), `tccdbg.c` (lazy .eh_frame).
    Problem: `addq $(init_top_pgt - __START_KERNEL_map), %rax` in head_64.S is
    init_top_pgt + 0x80000000; the addend went through gen_addr32()'s int and became
    - 0x80000000, which does not fit R_X86_64_32S at link time. Every assembler file also got
    a 24-byte `.eh_frame` with a CIE and no FDE (an orphan section for the kernel's linker
    script).
    Fix: the 64-bit assembler emits the relocation with the 64-bit addend as computed; the
    .eh_frame section and its CIE are created at the first FDE, so files without functions
    have none (GNU as emits none).
    Verification: relocations identical to GNU as's for the three forms (32S immediate, mov
    imm, .quad); C output unchanged; `make test`.

70. 2026-10-22, COMMITTED, `tccasm.c` (asm_expr_sum order), `i386-asm.c` (parse_operand).
    Problem: `leal rva(gdt)(%ebp), %eax` (rva(X) = X - startup_32) and `.quad gdt - gdt64` in
    the compressed head_64.S subtract labels of one section where the first is defined later;
    the PC-relative conversion ran before the two-pass resolution and produced absolute
    R_X86_64_32/64 relocations, which the -pie link of the decompressor refuses (and the
    .quad had the wrong value); a parenthesized displacement lost its pcrel flag.
    Fix: the difference of two labels of one section is resolved to a constant whenever the
    second pass knows them, before the PC-relative forms; bracketed displacements keep pcrel;
    `.quad sym - label` across sections gets R_X86_64_PC64.
    Verification: the compressed head_64.o has only PC32/PLT32 relocations like GNU as's
    object; the PC-relative data test still links to GNU as's bytes; `make test`; the
    decompressor links with -pie and the kernel boots.

71. 2026-10-22, COMMITTED, `i386-asm.c` (imm_type, imm_truncated, asm_opcode).
    Problem: with CONFIG_SMP (the self-hosting image needs `make -j` in the guest),
    `arch/x86/kernel/head_64.S` has `andl $(~STARTUP_PARALLEL_MASK), %ecx` with the mask
    0xFF000000; the 64-bit assembler evaluates `~0xFF000000` as 0xFFFFFFFF00FFFFFF, classified
    it as a 64-bit immediate and found no encoding: "bad operand with opcode 'andl'". GNU as
    takes a constant in the operand size of a b/w/l operation (andl $0x00ffffff).
    Fix: when an instruction-table entry takes an immediate smaller than 64 bits and the
    operand size is known (the suffix, else a register operand; only the arith and b/w/l/q
    families, not `ret $N`/`int $N`/shift counts), a constant is truncated to that size and
    taken as signed in it, so `andw $0xffff` becomes the imm8 form (66 83 e1 ff) like GNU as.
    A 64-bit operation whose constant does not fit a sign-extended imm32 (`andq $0xffffffff`)
    is now rejected instead of silently sign-extended; GNU as rejects it too.
    Verification: 70 immediate forms in 64-bit mode and 14 in 32-bit mode byte-compared with
    GNU as 2.47 (all equal except the pre-existing `shll $1` long form and constructs GNU as
    rejects); `make test`; `tests/m16-check.sh asm`; the SMP kernel builds and boots.

72. 2026-10-22, COMMITTED, `tccgen.c` (the section attribute).
    Problem: the CONFIG_SMP link failed the linker script's `ASSERT(__per_cpu_hot_end -
    __per_cpu_hot_start <= 64, "percpu cache hot data too large")`: every cache-hot per-cpu
    variable has a section of its own (`.data..percpu..hot..<name>`, sorted by alignment), and
    tcc's `new_section()` gives every section the pointer size as alignment, so the bool, u16
    and int variables took 8 bytes each: 9 x 8 = 72 bytes where gcc's objects (section
    alignment = the largest alignment of the contents, as GNU as computes it) give 55.
    Fix: a section created by a `section` attribute starts at alignment 1 and the objects
    placed in it raise it (`section_add`), as the assembler already did for `.section`.
    Verification: a test file with char/short/int/long/struct/aligned(64) variables in named
    sections has the same section alignments as gcc's object; `make test`; the SMP kernel
    links and boots. Also makes tcc's other table sections (`__ex_table`, `.modinfo`, ...)
    pack like gcc's.

73. 2026-10-22, COMMITTED, `tccasm.c` (asm_expr_unary).
    Problem: inside the self-hosting guest, tcc (built against musl) failed on
    `lib/crypto/x86/sha256-ssse3-asm.S`: "local label '0' not found backward" at `pshufd
    $0b11111010, ...`. The assembler left numbers to `strtoull(p, &p, 0)`: glibc 2.38+ accepts
    the C23 binary prefix, so the host tcc assembled the constant by luck; musl's strtoull stops
    at the `b`, which then read as the backward reference to local label 0.
    Fix: `0b`/`0B` followed by a binary digit is parsed as a base-2 constant explicitly; `0b`
    alone stays the local label reference.
    Verification: binary constants and `0b`/`1b`/`1f` references byte-compared with GNU as; the
    musl tcc produces the same object as the glibc tcc for the SHA-256 file; the guest build.
    Lesson for the self-hosting image: the host tcc is compiled by gcc against glibc, the guest's
    by tcc against musl, so libc-dependent parsing differs; `scripts/selfhost-test.sh host` does
    not catch that class (it uses the host tcc), only the guest run does.

74. 2026-10-23, COMMITTED, `i386-gen.c` (PIC, gen_gotoff32, got_sym, the prologue written by
    gfunc_epilog), `libtcc.c` (-f options), `tccpp.c` (predefines), `tcc.h` (TCCState.pic).
    Problem: the 32-bit kernel's decompressor is compiled with -fPIE (it runs where the
    bootloader loaded it and copies itself to the end of its buffer) and the 32-bit vDSO with
    -fpic (a shared object mapped into every process); the decompressor's linker script
    refuses any run-time relocation and vdso2c fails on them. tcc's i386 code generator only
    produced absolute addresses (R_386_32) and ignored the options; x86_64 needed nothing
    here (RIP-relative addressing).
    Fix: -fPIC/-fpic/-fPIE/-fpie set `s->pic` (-fno-pic/-fno-PIE clear it). With it the i386
    code generator addresses every symbol `sym@GOTOFF(%ebx)` (R_386_GOTOFF): gen_modrm for
    memory references, load() for addresses (`lea sym@GOTOFF(%ebx)` instead of `mov $sym`);
    the prologue saves %ebx and loads the GOT address into it (`call 1f; 1: pop %ebx; add
    $_GLOBAL_OFFSET_TABLE_+3, %ebx`, R_386_GOTPC), the epilogue restores it; calls stay
    R_386_PC32. That is gcc's -fPIE model with hidden symbols (no GOT, no PLT), which is what
    both kernel users compile with (hidden.h, -Bsymbolic); -fPIC gets the same code.
    `__PIC__`/`__pic__` (2) and `__PIE__`/`__pie__` are defined like gcc. Not with -m16 (the
    real-mode code is never position-independent). Inline asm using %ebx is unaffected: tcc
    saves and restores it around the asm (asm_gen_code).
    Verification: a libc-free test program (globals, statics, strings, function pointers,
    long long, double, struct copies, 64-bit shifts, bit scans) linked with `tld -pie` runs
    correctly as a PIE and gives the same output as the absolute build and as gcc; the
    decompressor and the vDSO link under tld's PIE check (no R_386_32 against a defined
    symbol); the kernel boots.

75. 2026-10-23, COMMITTED, `tccasm.c` (asm_expr_unary: `@GOTOFF`), `i386-asm.c` (gen_expr32:
    R_386_GOTOFF, `_GLOBAL_OFFSET_TABLE_` as R_386_GOTPC, asm_insn_start), `tcc.h`
    (ExprValue.gotoff).
    Problem: compressed/head_32.S computes the GOT address with `call 1f; 1: popl %edx; addl
    $_GLOBAL_OFFSET_TABLE_+(.-1b), %edx` and addresses everything `sym@GOTOFF(%edx)`; the
    assembler rejected `@GOTOFF` and took `_GLOBAL_OFFSET_TABLE_` for an ordinary symbol.
    Fix: `sym@GOTOFF` marks the expression (ExprValue.gotoff) and gen_expr32 emits
    R_386_GOTOFF; the symbol `_GLOBAL_OFFSET_TABLE_` emits R_386_GOTPC, and like GNU as the
    addend grows by the offset of the field within the instruction (GNU as takes the symbol's
    value relative to the instruction start: the kernel's `addl $_GLOBAL_OFFSET_TABLE_+(.-1b)`
    gets the addend 3, not 1), for which asm_opcode records where the instruction began.
    Verification: head_32.S's forms byte-compared with GNU as (identical apart from the known
    symbol-vs-section spelling of local relocations); tld links the decompressor; the kernel
    boots.

76. 2026-10-23, COMMITTED, `i386-asm.c` (asm_clobber).
    Problem: the kernel's shared x86 headers clobber "rax", "rcx", "rdx" (nospec-branch.h) in
    32-bit code too, and busybox's tls_pstm_mul_comba.c spells clobbers "%eax"; gcc accepts
    both, tcc said "invalid clobber register".
    Fix: the 64-bit register names mean the 32-bit registers in 32-bit code, and a leading
    '%' is skipped.
    Verification: both files compile; the registers are saved around the asm as before.

77. 2026-10-23, COMMITTED, `i386-asm.c` (asm_opcode: size inference, operand size prefix).
    Problem: entry_32.S's `mov PT_FS(%esp), %fs` has no suffix and no sized register:
    "cannot infer opcode suffix".
    Fix: a mov between a segment register and memory is a 16-bit one (GNU as), and, also
    like GNU as, the store form (`mov %fs, mem`, opcode 0x8c) never takes the 0x66 prefix
    (the load form 0x8e already did not); push/pop of a segment register keep their rule.
    Verification: the eight mov forms with segment registers byte-identical to GNU as;
    `tests/m16-check.sh asm` (push/pop %seg in every mode) passes.

78. 2026-10-23, COMMITTED, `tccgen.c` (gen_opic, the symbol + constant case).
    Problem: arch/x86/kernel/doublefault_32.c initializes `.__cr3 = __pa_nodebug(
    swapper_pg_dir)` = `(unsigned long)swapper_pg_dir - 0xC0000000`: "initializer element is
    not constant". The folder refuses symbol addends that do not fit 32 bits signed, and
    -0xC0000000 does not.
    Fix: on a 32-bit target the addend wraps like the address arithmetic does (`l2 =
    (int)l2`): sym - 0xC0000000 is sym + 0x40000000 in 32 bits.
    Verification: the file compiles with the relocation addend 0x40000000, as with gcc; the
    kernel boots (the double fault TSS's CR3 is that value).

79. 2026-10-23, COMMITTED, `x86_64-asm.h`.
    Problem: mnemonics of the 32-bit kernel missing from the table: `sysenter`
    (vdso32/system_call.S), `ud2a` (vdso32/sigreturn.S), and `rdpid %eax` (segment.h's
    vdso_read_cpunode) and `invpcid mem, %eax` (invpcid.h) with a 32-bit register, which the
    table only had with a 64-bit one.
    Fix: ud2a (= ud2), sysenter (0f 34), sysexit (0f 35), and the 32-bit register
    alternatives of rdpid and invpcid.
    Verification: byte-compared with GNU as in 32-bit mode; the 64-bit forms unchanged.

80. 2026-10-23, COMMITTED, `i386-asm.c` (asm_opcode).
    Problem: the 32-bit vDSO's system call is `ALTERNATIVE("ds;ds;ds;int $0x80", "call
    __kernel_vsyscall", ...)` (asm/vdso/sys_call.h): a segment register name as a statement
    is its prefix byte; tcc took `ds` for an opcode with a bad operand.
    Fix: `es`..`gs` alone on a statement emit the override prefix; followed by an instruction
    on the same line they prefix it (GNU as behaviour).
    Verification: `ds`, `ds;ds;int $0x80`, `ds int $0x80` byte-identical to GNU as; the vDSO
    links.

81. 2026-10-23, COMMITTED, `tccasm.c` (.previous).
    Problem: vdso32/sigreturn.S ends with `.previous` after a `.text` directive, having never
    used `.section`: "no previous section referenced".
    Fix: like GNU as, the section in force at the start (.text) is the previous one of a file
    that has not switched sections yet.
    Verification: the file assembles; `make test`.

82. 2026-10-23, COMMITTED, `include/tccdefs.h` (`__builtin_mul_overflow`).
    Problem: every 32-bit kernel object referenced `__udivdi3`: the macro checks the overflow
    of the 64-bit product with a division (`__m / __ma != __mb`), a libtcc1 call on a 32-bit
    target, and the kernel's size_mul()/check_mul_overflow() (overflow.h) are everywhere.
    Fix: the division is compiled only when the operands' sizes add up to more than 8 bytes
    (two 32-bit magnitudes cannot overflow a 64-bit product); the condition is a constant, so
    tcc does not generate the dead arm.
    Verification: `__builtin_mul_overflow` on 32- and 64-bit operands gives gcc's results
    (value and overflow flag); size_mul() no longer references `__udivdi3`.

83. 2026-10-23, COMMITTED, `i386-gen.c` (gen_shift64), `tccgen.c` (gen_opl), `tcc.h`.
    Problem: a long long shifted by a variable count called `__ashldi3`/`__lshrdi3`/
    `__ashrdi3` on i386; the vDSO (vclock_gettime.c) and the kernel have no such helpers,
    gcc inlines them.
    Fix: gcc's sequence inline: the value in %edx:%eax, the count in %cl, `shld`+`shl` (or
    `shrd`+`shr`, `shrd`+`sar`), `test $32, %cl` and the fix-up of the halves; with -m16 the
    operand-size prefixes.
    Verification: the three shifts of nine 64-bit values by 0..63 give gcc's results
    (absolute and PIE builds; the -m16 encoding inspected); `make test`.

84. 2026-10-23, COMMITTED, `tccgen.c` (gen_opl).
    Problem: an unsigned 64-bit division or modulo by a constant power of two called
    `__udivdi3`/`__umoddi3` (page sizes and alignments in the kernel).
    Fix: a shift or a mask, as gcc does at every optimization level (signed division keeps
    the call: it needs the rounding fix-up).
    Verification: x / 4096, x % 4096, x / 1, x % 1, x / 2^63 on nine values against gcc.

85. 2026-10-23, COMMITTED, `tccgen.c` (block_cleanup). A pre-existing upstream bug; it
    crashed the x86_64 compiler on the same code too.
    Problem: kernel/futex/pi.c crashed tcc (SIGSEGV in gsym_addr) in
    futex_get_value_locked(): `guard(pagefault)()` (a cleanup variable) plus
    get_user_inline(), whose expansion `goto`es to a `__label__` local label of a statement
    expression from nested cleanup scopes. When that label's statement expression ended,
    label_pop marked it LABEL_GONE (3); block_cleanup tested `r & LABEL_FORWARD` (1), took the
    gone label for a pending forward one and followed the pending nodes freed when the label
    was defined, patching a stale jump index.
    Fix: `== LABEL_FORWARD`.
    Verification: the reduced test case and the kernel file compile on i386 and x86_64; a
    destructor-order test (gotos out of nested cleanup scopes, local labels, statement
    expressions) gives gcc's output; `make test`.

86. 2026-10-23, COMMITTED, `tccgen.c` (decl_initializer_alloc).
    Problem: found with the test of fix 85: a `goto` out of the initializer of a cleanup
    variable ran that variable's cleanup (it was registered before the initializer was
    parsed); gcc does not, the variable's lifetime has not begun.
    Fix: the cleanup is registered after the initializer.
    Verification: the destructor-order test matches gcc on every path.

87. 2026-10-23, COMMITTED, `i386-gen.c` (gen_bitscan, gen_bitscan64), `tccgen.c`, `tcc.h`.
    Problem: `__builtin_clzll` (seq_file.c, lib/math/div64.c, bitfield.h) and the other
    bit-scan builtins were library calls on i386 (fix 47 inlined them for x86_64 only).
    Fix: `bsr`/`bsf` inline for 32-bit values (the x86_64 sequence) and, for 64-bit values on
    i386, the halves in %edx:%eax with a scan of the second half when the first is zero
    (ffs: 0 for 0); with -m16 the prefixes.
    Verification: clz/ctz/ffs of 7 32-bit and 10 64-bit values (and ffs(0)) against gcc,
    absolute and PIE; `make test`.

88. 2026-10-23, COMMITTED, `i386-gen.c` (gfunc_call). A bug in the regparm code of fix 62/65.
    Problem: `entry->read(entry, &out)` under -mregparm=3 (cpuid_parser.c, the first use of
    cpuid in the 32-bit kernel) called address 0: the function pointer's address stayed in
    %eax while the arguments were popped into %eax/%edx, and was dereferenced afterwards.
    gfunc_call's stack-slot path for such calls rotated the wrong way (vrott brings the first
    argument to the top, not the function) and spilled the argument instead.
    Fix: vrotb/vrott swapped: the function value is loaded and spilled to a stack slot before
    the arguments, and the call goes through `call *disp(%ebp)`.
    Verification: indirect regparm calls through struct fields, array elements, globals and
    locals give the right results; the kernel boots.

89. 2026-10-23, COMMITTED, `i386-gen.c` (gen_struct_fill). A bug in fix 67's i386 fill.
    Problem: __init_waitqueue_head() wrote the spinlock through a NULL pointer: `*lock =
    __SPIN_LOCK_UNLOCKED(lock)` zero-fills a compound literal with `rep stosb` and copies it;
    the fill moved the value into %eax behind the register allocator's back and clobbered
    the destination pointer of the copy that the allocator held in %eax.
    Fix: the value is allocated to %eax by gv2(RC_INT, RC_EAX), like the x86_64 version's
    RC_RAX, which spills whatever else lives there.
    Verification: struct assignments from zero-initialized compound literals (4 and 41 bytes,
    with regparm and PIE) give the expected memory contents; the kernel boots.

90. 2026-10-23, COMMITTED, `i386-asm.c` (constraints 't'/'u', ASM_ST0/ASM_ST1), `i386-gen.c`
    (NB_ASM_REGS 10).
    Problem: musl's i386 math (`fabs`: `"+t"(x)`, `fmod`: `"+t"(x) : "u"(y)`) uses the x87
    constraints, which fix 52 implemented for x86_64 only, and for long double only.
    Fix: on i386 st(0)/st(1) are asm register numbers 8 and 9 (TREG_ST0 is 4, the asm number
    of %esp), mapped to TREG_ST0 for the loads and stores, and any floating type is accepted
    (the x87 is the float unit there); the "st"/"st(0)"/"st(1)" clobbers too.
    Verification: fabs/fabsl/fmod/fmodl/fsqrt through these constraints give the right
    results; musl's math builds.

91. 2026-10-23, COMMITTED, `i386-asm.c` (asm_opcode, segment prefix).
    Problem: musl's i386 system call is `call *%gs:16` (the vDSO pointer in the TLS). The `*`
    was parsed with the segment register and lost when the memory operand was re-parsed
    after the `:`, so tcc assembled a direct `gs call 16` (a PC32 relocation against the
    absolute symbol, which tcc's own linker then rejected as an invalid relocation entry in
    libc.a).
    Fix: the indirection flag survives the re-parse.
    Verification: `call *%gs:16`, `call *%gs:(%eax)`, `jmp *%gs:0x10`, `call *16`, `call *foo`
    byte-identical to GNU as; musl's hello program links and runs.

92. 2026-10-23, COMMITTED, `i386-asm.c` (asm_compute_constraints: the 'm' case and the copy).
    Problem: busybox's i386 comba multiply (tls_pstm_mul_comba.c, MULADD) has three "=r"
    outputs, "%eax"/"%edx" clobbers and two "m" inputs reached through pointers
    (`*tmpx++`, `*tmpy--`): tcc needs a register for the address of such an operand, and
    with eight general registers none was left ("asm constraint 7 ('m') could not be
    satisfied"); gcc addresses the operands with whatever it has.
    Fix: an "m" input of scalar integer or pointer type that gets no register is copied to a
    stack temporary before the asm, and the temporary is the operand (`disp(%ebp)`): for an
    input that is invisible. The copy is emitted at the end of asm_compute_constraints, before
    the operand text is substituted; every register is free there (save_regs(0) opens the asm
    statement), %eax is the scratch register; long long values are copied in two halves.
    Verification: the MULADD loop over three 0xffffffff digits gives the 96-bit result of a
    64-bit reference computation (3 fffffffa 2); busybox builds; `make test`.

93. 2026-10-23, COMMITTED, `i386-link.c` (gotplt_entry_type, relocate).
    Problem: tcc's own linker (the musl-tcc wrapper links busybox with `i386-tcc`) stopped at
    musl's sigsetjmp.o: "Unknown relocation type for got: 23". R_386_PC8 comes from `jecxz
    1f` (a rel8-only jump) and the other 8-/16-bit relocations from the assembler work of fix
    63; the link tables only knew R_386_16/PC16, and applied those only to 16-bit binary
    output.
    Fix: R_386_8/PC8 classified like 16/PC16, and all four applied for any output format,
    with GNU ld's overflow check.
    Verification: a program with a forward `jecxz` in inline asm linked and run by tcc
    itself; busybox links; `make test`.

94. 2026-10-23, COMMITTED, `tccasm.c` asm_fixup_local_label_relocs() (code of fix 67).
    Problem: the first i386 self-hosting run that got past `touch` (C1) ended with the guest's
    tcc crashing on lib/klist.o ("Segmentation fault", error 4 in tcc). Reproduced on the host
    with the guest's binary (the i386 tcc compiled by i386-tcc against musl) and the same
    command line; the host's gcc-built i386-tcc and the x86_64 guest's tcc-built musl
    i386-tcc compile the file. Bisecting the 80 options: it needs `-fno-asynchronous-
    unwind-tables`; gdb on a `-g` build (the musl-tcc wrapper, ONE_SOURCE): the fixup loop
    kept `esym`, a pointer into `symtab_section->data`, across asm_section_sym(), which
    added the section symbol `L..altinstructions` for the `.pushsection .altinstructions`
    an ALTERNATIVE() statement had just created and reallocated the table (gdb: `esym`
    0xf7da72b0, the table now at 0xf7dfecd0); `esym->st_value` then read freed memory.
    glibc's realloc left the old block readable, musl's allocator had unmapped it; a
    use-after-realloc, not a code generation bug.
    Fix: `st_value` is read into a local before the call and used after it.
    Verification: the patched i386 tcc (musl, debug build) compiles klist.c and its object is
    byte-identical to the host i386-tcc's (14 088 bytes); `make test`; the i386 and x86_64
    self-hosting loops with the rebuilt guest compilers (see PORT-NOTES "Self-hosting").

95. 2026-10-23, COMMITTED, `tccrun.c` (tcc_run_add_libc_syms, rt_mem), `tccelf.c`
    (tcc_add_runtime), `tcc.h`.
    Problem: tcc's `make test` inside the self-hosting guest (`./run.sh --selfhost --auto=test`:
    build-toolchain --test, both architectures) failed almost everywhere: every tests2 case
    with the program's output cut after its first line, test3 and cross-test (tcc compiling
    and running its own source in memory) with a silent SIGSEGV, on i386 also memtest,
    40_stdio and 46_grep. Reproduced on the host with the guest's own static musl tcc
    (`-nostdinc -isystem build/x86_64/musl/install/include -L build/x86_64/musl/lib -run`):
    `tcc -run prog.c | cat` prints one line, `fflush(stdout)` in the program does not help,
    `environ` is NULL inside the program, and a program doing 10 000 reallocs dies; a `-bt`
    build of the same tcc (an in-tree copy configured for musl) put the crash in musl's
    `__malloc_alloc_meta` under `__libc_realloc`. Cause: a static tcc has no dynamic symbol
    table, dlsym() resolves nothing, so tcc_add_runtime links libc.a into the run image
    (static_link): a second libc instance that __libc_start_main never initialized. Its
    mallocng runs a second brk heap over tcc's own and the two allocators corrupt each other;
    its `__environ` is NULL; its stdout is line buffered until the first write finds no tty
    and is never flushed afterwards (hence exactly one line); its `__libc` has no auxv, page
    size or TLS sizes. Upstream's CONFIG_TCC_STATIC path (a four-entry dlsym() table) has the
    same design and the same problem.
    Fix: before libc.a is searched, the exports of the libc.a members that hold that state
    (mallocng's malloc.o, lite_malloc.o, free.o, realloc.o, calloc.o, libc_calloc.o,
    aligned_alloc.o, memalign.o, posix_memalign.o, malloc_usable_size.o, donate.o,
    replaced.o; __environ.o; stdin.o, stdout.o, stderr.o, ofl.o; libc.o; __init_tls.o: 49
    symbols) are defined as the addresses of tcc's own copies, taken through weak
    `__asm__`-labelled references (a dynamically linked musl tcc sees none of the hidden ones
    and is left alone). None of those members is loaded any more and the image shares
    malloc, environ, the standard streams and `__libc` with the running tcc, as it does with
    a shared libc. The run memory of such a tcc is mmap'ed with MAP_32BIT instead of
    malloc'ed: the image's R_X86_64_PC32 references to that data must reach the executable,
    which tcc's linker places at 0x400000 ("relocation '2' out of range" otherwise). All
    under `CONFIG_TCC_MUSL && !CONFIG_TCC_STATIC` and memory output with static_link; glibc
    builds are unchanged.
    Verification: the in-tree musl build of the patched tree on the host: the realloc
    program, piped output, environ, `tcc -run tcc.c -v` and `make -k test CONFIG_dll=no`
    (ALL TESTS PASSED; dlltest, 113_btdll and 148_linker_symbols need a dynamic loader);
    the glibc host `make test`; the guest runs on both architectures (PORT-NOTES,
    "Self-hosting").

96. 2026-10-23, COMMITTED, `include/limits.h` (fix 58's file).
    Problem: on musl every program including `<limits.h>` got "CHAR_MIN redefined" and a
    dozen more warnings (tests2/118_switch failed on them, in the guest and in the musl
    build on the host): fix 58's limits.h defines the ISO limits before `#include_next`ing
    the C library's file, as glibc expects when __GNUC__ is defined, but musl's limits.h
    defines them all itself, with other spellings.
    Fix: the C library's file first (glibc skips its own #include_next because
    _GCC_LIMITS_H_ is defined by then and leaves the ISO limits out under __GNUC__), then
    the limits under #ifndef, so a library that has them keeps its own. A second copy of the
    file on the path (-I and -B) still passes on: the #include_next stays outside the guard.
    Verification: CHAR_MIN, INT_MAX, LONG_MAX, PATH_MAX, MB_LEN_MAX printed by the musl tcc
    (-128 2147483647 9223372036854775807 4096 4), by the glibc tcc and by gcc (... 4096 16)
    agree per library, no warnings with -Wall; make test on both.

97. 2026-10-23, COMMITTED, `tccgen.c` (the bit-scan builtins of fix 29/40/87).
    Problem: `__builtin_clzl`, `ctzl`, `ffsl` and `popcountl` were folded and generated as
    64-bit operations on every target (`bits = index % 3 ? 64 : 32`), so on i386
    `__builtin_clzl(1)` was 63 instead of 31, as a constant and at run time. Found by the
    new tests2/152_gnu_extensions (`_Static_assert(__builtin_clzl(1) == 8 * sizeof(long)
    - 1)`) on the i386 guest compiler; not hit by the kernel (x86's `fls`/`__fls` are asm).
    Fix: the width of the `l` variants is `LONG_SIZE`.
    Verification: 152 and 156 on the i386 tcc (native, through the musl wrapper) and in
    the i386 guest; `make test` on the host.

--- Fixes 98-105 (2026-10-23): the bugs the new regression tests found; each verified with the
extended tests (152, 155, 157, asmtest.S), `make test` on the host and in both guests, and
`tests/m16-check.sh asm` for the assembler table (792 snippets identical to GNU as). ---

98. 2026-10-23, COMMITTED, `x86_64-asm.h`, `i386-tok.h`.
    Problem: `ud1 %eax, %ebx` and the kernel's `ud1 (%edx), %rdi` (fix 57) got a 0x66
    prefix and `ud1l`/`ud1q` were unknown: the entry was declared under its bare name with
    OPC_WLX, which the size inference takes for the 'w' token (s = 1). `ljmpw *(%esi)`
    (asmtest.S line 349, accepted by the upstream tcc) was rejected since fix 63's table
    merge: the 16-bit far jump and call through memory (66 ff /5, 66 ff /3) carried
    OPC_NO64, but they exist in 64-bit mode.
    Fix: `DEF_WLX(ud1)` tokens and the `ud1w` entry (as lar, bsf); OPC_NO64 only on the
    immediate forms (0x9a/0xea), which indeed do not exist in 64-bit mode.
    Verification: ud1 in all sizes and register widths, lcallw/ljmpw through memory with
    32- and 64-bit bases byte-identical to GNU as; asmtest.S; m16-check asm.

99. 2026-10-23, COMMITTED, `i386-asm.c` (asm_opcode: the REX.W decision, the operands of
    movabs).
    Problem: `lar %ax,%rdx` (an original asmtest.S line), `lsl %ax,%rdx`, `mov %gs,%rax`,
    `mov %rax,%gs` got REX.W; GNU as emits none (the upper half of the destination is zero
    anyway), so the asmtest reference never matched. `movabs $-1, %rcx` was "bad operand":
    the entry takes OPT_IM64 and a small constant has no OP_IM64 bit.
    Fix: no REX.W for opcodes 0F 02/0F 03 and for 8C/8E with a segment register operand;
    movabs/movabsq make their immediate OP_IM64 whatever its value.
    Verification: the forms above with 32- and 64-bit registers and r8-r15 byte-identical
    to GNU as (REX.B/REX.R still emitted); asmtest.S; m16-check asm.

100. 2026-10-23, COMMITTED, `i386-asm.c` (constraint_priority, subst_asm_operand).
    Problem: the `"X"` constraint (any operand) was accepted under TCC_TARGET_X86_64 only
    (fix 52); gcc takes it on i386 too. A constant `"i"` operand printed as its 64-bit value
    (fix 49's "%lld"), gcc prints it sign-extended in the width of its type:
    `"i"(0x80000000u)` is `$-2147483648` (so `movq %1, %0` sign-extends with gcc and
    zero-extended with tcc), `"i"((unsigned char)200)` is `$-56`, a `_Bool` 0 or 1.
    Fix: `'X'` outside the ifdef; a non-symbol constant is cast to int32/int16/int8 for
    VT_INT/VT_SHORT/VT_BYTE operands (checked against gcc 15 for both targets).
    Verification: 155 (`movl %1, %0` with the three unsigned types equals gcc's values,
    `"X"` on i386); `make test`.

101. 2026-10-23, COMMITTED, `tccgen.c` (decl_initializer_alloc, the `__auto_type` branch).
    Problem: `__auto_type c = ci;` with `const int ci` kept the const (fix 7 dropped only
    the storage bits): `c = 8` warned "assignment of read-only location"; gcc declares a
    plain int, like C23's `auto`.
    Fix: VT_CONSTANT and VT_VOLATILE are cleared too (the pointee's qualifiers stay).
    Verification: 152 (`_Static_assert(_Generic(&c, int *: 1, ...))`, the assignment).

102. 2026-10-23, COMMITTED, `tccgen.c` (mark_pending_alias_targets, before
    gen_inline_functions).
    Problem: `int f(int) __attribute__((alias("g")));` followed by `static int g(int) {...}`
    without a forward declaration of g: "alias target 'g' of 'f' is not defined". Fix 17
    records the alias as pending; fix 46 drops static functions that have no ELF symbol
    at the end of the unit, and the pending alias is resolved after that. The kernel's
    SYSCALL_DEFINEx declares `__se_sys_*` first, which is why it never saw this.
    Fix: before the deferred functions are decided, every pending alias target that is a
    function gets its symbol (as the alias declaration already did for a declared target).
    Verification: 152 (the forward declaration removed); 120_alias; `make test`.

103. 2026-10-23, COMMITTED, `x86_64-link.c` (code_reloc, gotplt_entry_type, relocate).
    Problem: `jrcxz 1f` or `loop 1f` in inline asm (R_X86_64_PC8 from fix 63's shared
    table) made tcc's own linker stop with "Unknown relocation type for got: 15"; fix 93
    had added R_386_8/16/PC8/PC16 to the i386 linker only. The upstream tcc failed earlier
    ("invalid displacement"); the kernel (tld) was never affected, tcc-linked programs were.
    Fix: the four types classified like their i386 counterparts and applied with GNU ld's
    overflow check (RELA: the addend comes with the value).
    Verification: 155 on x86_64 (`jrcxz`/`loop` forward, `-run` and a linked executable).

104. 2026-10-23, COMMITTED, `tccasm.c` (asm_fixup_local_label_relocs), `tccelf.c`
    (tccelf_end_file).
    Problem: a forward `jecxz 1f` in inline asm on i386 failed to link once the statement
    sat more than 128 bytes into `.text` ("relocation 23 at ... truncated to fit"): fixes
    26 and 34 rewrite relocations against local labels against the section symbol with
    the label's offset as the addend, and in a REL object the addend lives in the
    relocated field, which an 8- or 16-bit relocation cannot hold (fix 93 was verified on
    a small program whose label offset fitted). The same for `.byte 1b`/`.word 1f`.
    Fix: on i386 a local label referenced by an 8/16-bit relocation keeps its own symbol
    (both fixups skip it; tccelf_end_file marks such symbols in its relocation scan);
    x86_64 objects are RELA and unaffected.
    Verification: 155 on i386 (the asm after ~1 KB of code), the reproducer with 300 bytes
    of padding; the i386 kernel and musl still build (the 16-bit code's local labels now
    stay in the symbol tables of objects that use rel8/rel16 forms).

105. 2026-10-23, COMMITTED, `i386-gen.c` (gfunc_call, gfunc_prolog).
    Problem: regparm(3) and `-mregparm=3` (fixes 62/65) with a floating-point argument:
    `f(int a, double d, int b)` -- the caller took the first N *arguments* as the register
    ones (pushed `b`, then the double, popped `a` and the low half of the double into
    %eax/%edx), the prologue, following gcc's rule (floating-point arguments take no
    register and stop nothing), took `b` from %edx and the double from the stack: caller
    and callee disagreed, with gcc's callee too. A variadic function with the attribute
    took its named arguments in registers while va_arg walked the stack (gcc passes
    everything on the stack for variadic functions; -mregparm already excluded them).
    Fix: gfunc_call decides per argument (regparm_words' rule) and reorders the value
    stack so that the floating-point arguments and everything from the first integer
    argument that does not fit are pushed first, the register arguments last (popped into
    %eax, %edx, %ecx as before); FUNC_ELLIPSIS functions are cdecl in both gfunc_call and
    gfunc_prolog. Not reachable from the kernel (no floating point there).
    Verification: 157 (double, float and long double arguments in every position, a long
    long after a float, a variadic function, a function pointer with a double argument;
    attribute and -mregparm=3); the regparm part of m16-check.sh still passes (gcc caller
    against tcc callee and the reverse).

tld (tools/tld, 2026-10-23, for the i386 target): `ld` applies R_386_GOTOFF and R_386_GOTPC
against a linker-defined `_GLOBAL_OFFSET_TABLE_` (absolute 0 unless the script defines it;
no GOT is built) and refuses R_386_32 against a defined symbol in a PIE like the x86_64
check. `objcopy` recomputes a PT_LOAD's p_filesz/p_memsz from the sections it still holds
(GNU objcopy behaviour): the kernel strips `.modinfo` out of vmlinux.unstripped, an alloc
section the linker script places after .bss/.brk, and while it is there the data segment's
file size spans the NOBITS sections (GNU ld lays it out the same way); with the headers
copied unchanged the 32-bit decompressor's parse_elf() copied 2.8 MB of "file" over its own
relocated code and stack. Both builds had filesz == memsz; the x86_64 decompressor sits
higher in memory and survived.

Kernel-side changes (separate from tcc, kept to a minimum; repo /home/nika/Documents/linux):
K14. 2026-10-23, COMMITTED (upstreamable), `init/Kconfig` (CC_IS_TCC), `lib/Kconfig`,
    `lib/math/Makefile`, `lib/math/divdi3.c`, `arch/x86/Kconfig`: GENERIC_LIB_DIVDI3 provides
    `__divdi3`, `__moddi3`, `__udivdi3` and `__umoddi3` on top of lib/math/div64.c, selected
    for X86_32 when the compiler is tcc (CC_IS_TCC: `$(CC) -v` says "tcc version"). gcc
    strength-reduces every 64-bit division by a constant on 32-bit x86, so no gcc build links
    them; tcc emits the calls (`/ 8`, `/ 100`, ... in a dozen objects of mm, fs and sched).
K15. 2026-10-23, COMMITTED (upstreamable, semantics-preserving), `include/linux/swiotlb.h`: the
    three swiotlb_*() wrappers test `IS_ENABLED(CONFIG_SWIOTLB) && unlikely(pool)`: without
    SWIOTLB (32-bit x86 does not select it) swiotlb_find_pool() is a stub returning NULL and
    the __swiotlb_*() functions are not built; a compiler that does not propagate the NULL
    through the local keeps the calls (undefined references from kernel/dma/mapping.o).
K16. 2026-10-23, COMMITTED (upstreamable), `arch/x86/include/asm/pgtable.h`:
    __HAVE_ARCH_PMDP_TEST_AND_CLEAR_YOUNG and the declaration of pmdp_test_and_clear_young()
    only under the conditions pgtable.c defines it (THP or ARCH_HAS_NONLEAF_PMD_YOUNG),
    pudp_test_and_clear_young() only with THP; otherwise the generic stub applies. On 32-bit
    x86 (two-level page tables, no THP) the arch declared a function it never defined, and
    clear_refs_pte_range()'s dead THP branch referenced it.
    DROPPED 2026-11-04 without a tcc change: with fixes 119 to 121 the branch is dead for tcc
    too (the `pmd_trans_huge_lock()` stub folds to NULL, the local `ptl` carries it to the
    test); the four i386 objects naming the functions, compiled from the vanilla header, have
    no undefined reference; both kernels rebuilt on the 8-patch series (1932 and 2059 tcc
    invocations) and pass devices-test, 13 checks each. 8 kernel patches remain.
C1. 2026-10-23, configuration (not a patch), `kernels/linux/i386.config`: `CONFIG_COMPAT_32BIT_TIME=y`.
    Problem: the first i386 self-hosting run stopped at Kbuild's first `touch` ("Function not
    implemented", `.checked-atomic-long.h`). tinyconfig leaves the 32-bit time_t system calls
    out (COMPAT_32BIT_TIME defaults to y on 32-bit but allnoconfig says n), and musl's
    utimensat() calls the time32 syscall (320) whenever the times fit in 32 bits, falling back
    to the time64 one (412) only when 320 returns ENOSYS -- here it did, and so did the
    further fallbacks futimesat/utimes. A probe in the guest: 412 -> 0, 320/271/265 -> ENOSYS;
    the host check (`selfhost-test.sh host`) could not see it because the host's kernel has
    the option. Verification: with the rebuilt i386 kernel (COMPAT_32BIT_TIME=y, 1 826 816
    bytes) the guest build runs until fix 94's crash, and completes with that fix; see
    docs/PORT-NOTES.md "Self-hosting".
N1. 2026-10-23, not a bug: the real-mode setup's `earlyprintk=serial` output doubled every
    character ("eeaarrllyy ccoonnssoollee") on i386 and, as it turned out, on x86_64 too. The
    setup code's putchar() writes to the BIOS teletype (int 0x10) and to the UART; under QEMU
    `-nographic` SeaBIOS turns its serial console on (fw_cfg etc/sercon-port) and forwards
    the teletype output to the same UART. `-machine graphics=on` prints each character once.
    No change to tcc's -m16 code generation; the item is closed in PORT-NOTES.
K2. 2026-10-20, APPLIED (uncommitted), `mm/slab.h`: `typedef u128 freelist_full_t;` now under
    `#ifdef __SIZEOF_INT128__`, else a 16-byte `struct { u64 lo, hi; }` (only its size is used
    when system_has_cmpxchg128 is undefined).
K3. 2026-10-20, APPLIED (uncommitted), `arch/x86/include/asm/asm.h`: under `#ifdef __TINYC__`,
    rip_rel_ptr() is a statement-expression macro so the "i" operand is the caller's constant
    (tcc does not inline __always_inline functions).
K4. 2026-10-20, APPLIED (uncommitted), `arch/x86/include/asm/cpufeature.h`: under
    `#ifdef __TINYC__`, `_static_cpu_has(bit)` is `boot_cpu_has(bit)` (dynamic test) because
    __static_cpu_has()'s asm goto needs "i" immediates that only exist after inlining.
K10. 2026-10-22, COMMITTED (upstreamable), `Makefile`, `scripts/Makefile.lib`: a make variable
    `OBJTOOL=<path>` names the objtool to run instead of building tools/objtool (which needs
    libelf). `kernels/linux/objtool-stub` (exit 0) is used: with UNWINDER_GUESS, no jump
    labels, no mitigations and no IBT objtool only validates and records static-call sites;
    without `.static_call_sites` the kernel keeps calling through the trampolines.
K11. 2026-10-22, COMMITTED (upstreamable), `arch/x86/Kconfig.assembler`, `lib/crypto/Makefile`,
    `lib/crypto/x86/{sha256.h,blake2s.h,blake2s-core.S}`: the CONFIG_AS_AVX2 / CONFIG_AS_AVX512
    probes (removed in v5.8) are back and gate sha256-avx-asm.S, sha256-avx2-asm.S and the
    AVX-512 BLAKE2s function; tcc's assembler has no VEX/EVEX encodings, the glue falls back
    to the SSSE3 and generic code. With binutils nothing changes.
    DROPPED 2026-11-04 with tcc fix 122 (the VEX and EVEX encodings): the vanilla files
    assemble, instruction for instruction as with GNU as; 6 kernel patches remained (4 after
    fix 125).
K12. 2026-10-22, COMMITTED (upstreamable), `arch/x86/Kconfig`, `arch/x86/boot/Makefile`,
    `arch/x86/boot/video.c`: `X86_BOOT_VIDEO_MODES` (default y, hidden unless EXPERT) builds the
    BIOS video mode setting (vga=, the menu, the VGA/VESA/BIOS drivers, EDID); without it
    set_video() only records the firmware's text mode. tcc's 16-bit code is about twice the
    size of gcc -Os's (39 488 vs 19 399 bytes of setup) and the setup must fit in 32 KB; with
    the option off the tcc setup is 27 328 bytes. `kernels/linux/tcc.config` sets it off:
    `vga=` has no effect on the direct boot (VGA text console); the ISO's framebuffer comes
    from GRUB's gfxpayload and is unaffected.
K13. 2026-10-22, COMMITTED (upstreamable), `include/linux/gfp.h`: `vma_thp_gfp_mask()` gets an
    inline stub returning 0 without CONFIG_TRANSPARENT_HUGEPAGE (it is defined in
    mm/huge_memory.c, THP-only, but declared unconditionally). With CONFIG_SHMEM/TMPFS
    (the self-hosting image's build directory) shmem_get_folio_gfp() calls it under
    `if (orders > 0)` where orders is the 0 of an inline helper; tcc keeps the call and the
    link failed with an undefined reference.
K1. 2026-10-20, APPLIED (uncommitted), `arch/x86/include/asm/cmpxchg_64.h`: wrapped the
    128-bit section (union __u128_halves .. system_has_cmpxchg128) in `#ifdef __SIZEOF_INT128__`,
    because <linux/types.h> only defines u128 under that macro and tcc has no __int128.
    Kconfig already reports CC_HAS_INT128=n for tcc, so nothing else uses 128-bit arithmetic.

C17. 2026-11-03, configuration, `kernels/linux/minimal.config`, `scripts/build.sh` (initramfs),
    `run.sh`, `boot/mkiso.sh`, `scripts/devices-test.sh`: the busybox image is a gzip-compressed
    cpio (`CONFIG_RD_GZIP=y`, `out/<arch>/initramfs.cpio.gz`; the libc-free and the
    self-hosting images stay plain) and QEMU gets 256 MB by default (`MEM`). The file manager's
    five static X programs (each with the whole Xft stack inside: 15.8 MB), Unifont and the
    thumbnailer's libraries took the image from 39 to 60 MB; the kernel keeps the loaded image
    reserved while it unpacks it into the ramfs, so an uncompressed image costs its size twice
    at boot: `Memory: 38392K/130544K available`, then "Out of memory and no killable
    processes ... System is deadlocked on memory" before `/init`. Compressed, the image is 22 MB
    (x86_64) / 21 MB (i386) and the ISOs shrink accordingly; the 60 MB of ramfs plus the X
    server, JWM, links and xfiles still want more than 128 MB leaves (`free` after boot at 256
    MB: 150 MB free). Not a tcc matter; the kernel's inflate compiled with tcc unchanged.
    Verification: both images boot into the graphical mode at 256 MB; `free` in the guest.

C18. 2026-11-03, build recipe (not a patch), `scripts/build.sh` step `xfiles`, `userland/startx.c`,
    `userland/xdm/Xsession.c`: libX11's locale data (`locale.alias`, `locale.dir`, `compose.dir`,
    the `C` and `en_US.UTF-8` tables) is staged under `/usr/share/X11/locale` and the session
    sets `XLOCALEDIR` to it and `LANG=C.UTF-8`. libX11 looks for the data in the directory it
    was configured with, the build tree (`--prefix=build/<arch>/x/usr`), so in the guest
    `XSupportsLocale()` was false for every program ("could not set locale" from xfiles and
    xmenu, "warning: no locale support" from dmenu) and `XOpenIM()` failed, on which dmenu
    exits ("XOpenIM failed: could not open input device"): Ctrl-L in xfiles opened nothing.
    Verification: dmenu embedded in xfiles with the variable set, the warnings gone.

C19. 2026-11-03, COMMITTED (patches/xmenu/upstreamable/0002, patches/xfiles/upstreamable/0002),
    xmenu's and xfiles' shared `control/font.c` (ctrlfnt_free, the error paths of ctrlfnt_open
    and opennewfont): XftFontOpenPattern keeps the pattern in the XftFont and XftFontClose
    destroys it (libXft xftfreetype.c), and the module destroyed each pattern a second time: a
    use after free that read freed memory on x86_64 unnoticed and crashed at exit on i386
    ("segfault at b7f6b41c ip 0822a1de ... in xmenu", the instruction `mov (%eax),%eax` of
    fontconfig's FcRefIsConst: musl had returned the block to the kernel with munmap). Found
    with the kernel's segfault line and the `Code:` bytes located in the binary (a `-g` build of
    the same sources mapped the pattern to FcRefIsConst). Not a tcc matter.
    Verification: xmenu exits cleanly on i386 after the menu (no segfault in dmesg).

C20. 2026-11-03, COMMITTED (patches/xmenu/upstreamable/0003), xmenu `xmenu.c` (xkeypress): the
    keys did nothing in xmenu on either architecture (Escape, the arrows, Return): it
    translated keycodes with XkbKeycodeToKeysym, which libX11 answers with NoSymbol when the
    server has no XKB extension (TinyX's kdrive; `_XkbUnavailable` in XKBBind.c), while
    XkbLookupKeySym, which xfiles uses, falls back to the core keymap. The patch uses the
    latter with no modifiers, the same unshifted keysym where XKB exists. Not a tcc matter.
    Verification: Escape closes the menu, Down/Return choose an item, on both architectures.

C21. 2026-11-03, COMMITTED (patches/xmenu/upstreamable/0004), xmenu `xmenu.c` (xkeypress): Down or
    Up with nothing selected (the menu opens beside the pointer, so no item is under it)
    dereferenced `menu->selected`, NULL ("segfault at 18 ip 0813c349" on i386: `mov 0x18(%eax)`
    with %eax 0, the `next` field); with C20 the keys reach the handler for the first time on
    this server. Down now selects the first item, Up the last. Not a tcc matter.
    Verification: Down, Down, Escape in the menu on i386, no segfault in dmesg.

C22. 2026-11-03, COMMITTED (patches/xmenu/upstreamable/0005), xmenu `xmenu.c` (initxconn, drawmenu):
    no highlight on the entry under the pointer or chosen with the keys, and a black menu
    background whatever the resources said. xmenu draws a background and a foreground layer
    and merges them with PictOpOver, which needs an alpha channel; it asks for a 32-bit
    TrueColor visual and falls back to the default one, and TinyX has no 32-bit visual, so the
    layers were x8r8g8b8 pictures whose cleared pixels are opaque black: the foreground layer
    covered the background, and the select canvas looked like the normal one. Found by
    replacing the background composite with a plain fill (no change) and then the final
    XRenderComposite with XCopyArea (no change): the layers themselves were black. Fix: the
    layers and the normal/select canvases are depth-32 pictures in PictStandardARGB32 whatever
    the visual; only the final canvas, the window's background pixmap, has the window's depth,
    and drawmenu composes the unselected menu into it before setting it. Not a tcc matter.
    Verification: the menu's grey background, the blue highlight following the pointer and the
    Down key, a click choosing the entry under the pointer, on both architectures.
C23. 2026-11-13, COMMITTED (patches/xfiles/features/0005), xfiles `widget.c`: the desktop
    (`xfiles -d`) hid the wallpaper: its full-screen window is filled with the background
    colour, and on TinyX (no 32-bit visual, patch 0004) its layers are opaque, so nothing of
    the root window shows through. The desktop now reads the root window's `_XROOTPMAP_ID`
    and draws its icons on that picture (on TinyX each cleared area of the icon layer, the
    label pixmap and the canvas gets the piece of wallpaper under it; on a 32-bit visual the
    wallpaper goes under everything); a `PropertyNotify` reloads it. Not a tcc matter.
    Verification: icons, thumbnails and shadowed labels on the photograph, a new wallpaper
    picked up at once (x86_64, QEMU screendumps).
C24. 2026-11-13, build recipe (not a patch), `scripts/build.sh` step `wallpapers`: file names
    with spaces ("Pablo Garcia Saldana.jpg") cannot go into the initramfs: gen_init_cpio reads
    its manifest with `sscanf("%s")`, and dir2list.sh's lines are split at the spaces. The
    step stages them with '_' for ' ', and `wallpaper -m` shows the labels with spaces. Not a
    tcc matter.
C25. 2026-11-13, COMMITTED (patches/xdm/upstreamable/0002), xdm `greeter/Login.c`: a new resource
    `backgroundProperty` (a root window PIXMAP property; the greeter's background becomes the
    part of that screen-sized pixmap under its window) for the frosted login box, and the
    failure message erased with XClearArea when the background is a pixmap (the non-Xft
    greeter erased it by drawing the text again in the background colour, which left the
    letters' shape on the picture). Not a tcc matter. Verification: QEMU screendumps of the
    greeter before, during and after a failed login (x86_64, i386).
C26. 2026-11-13, COMMITTED (patches/xdm/upstreamable/0003), xdm `greeter/Login.c` (realizeCursor): with
    Xft and DejaVu Sans the text cursor's foot was drawn on the input field's lower frame line,
    and erasing the cursor with the field colour left a gap per character typed; its height is
    limited to the field's interior. Not a tcc matter.
C27. 2026-11-13, COMMITTED (patches/xdm/upstreamable/0004), xdm `greeter/Login.c` (VALUE_X): the
    password field started one space right of the name field (SetPrompt pads prompts to two
    trailing spaces, VALUE_X measured against the unpadded defaults); both start after the
    wider of the current prompts. Not a tcc matter. Verification for both: QEMU screendumps
    (field frames intact after typing; both fields' left edges at the same x), x86_64 and i386.
C28. 2026-11-17, COMMITTED (patches/libXaw/upstreamable/0001), libXaw `src/TextSink.c`
    (XawTextSinkConvertPropertyList): one property naming a font the server lacks discarded the
    whole property list. xedit's syntax modes name Courier and LucidaTypewriter for every property
    (lisp/modules/syntax.lsp); TinyX has only its built-in fonts, so every mode failed with
    "PROPERTY-LIST: NIL is not an integer" and C files showed no colours. The property now keeps
    no font of its own (warning "..., using the default font") and its colours. Not a tcc matter:
    xedit itself compiled with tcc unpatched. Verification: i386 QEMU screendump of /root/hello.c
    in xedit (comments, preprocessor lines, strings and format specifiers coloured), Ctrl-X
    Ctrl-S wrote the edited file.
C29. 2026-11-17, COMMITTED (patches/tinyx/features/0006), TinyX `os/osinit.c` (OsInit): on a 256 MB
    machine (the user's ISO boot) resizing links while it showed a 1920x1200 photograph ended links
    or the whole session (back to xdm's greeter): the kernel's OOM killer (the user's trace: links
    76 MB, Xfbdev 40 MB, 97 MB of unevictable ramfs root, 1 MB free). links' peak while rescaling
    is bounded (VmHWM 82.6 MB flat over 200 random resizes at 512 MB: no leak), so this is memory,
    not a links bug. The server now writes -1000 to /proc/self/oom_score_adj at start (it runs as
    root), so the OOM killer takes the client; and run.sh gives the graphical boots (--xdm,
    --startx, --iso) 512 MB by default. Not a tcc matter. Verification (x86_64, QEMU, xdm session,
    xresize test tool): at 256 MB, Xfbdev's oom_score_adj -1000, the OOM killer killed links after
    50 fast resizes and the session stayed; at 512 MB, 200 resizes, nothing killed.
C30. 2026-11-19, COMMITTED (patches/tinyx/features/0007), TinyX `kdrive/fbdev` (fbdevInitialize,
    fbdevMapFramebuffer, -shadow/-noshadow in fbinit.c): on the first real machine (an Acer Aspire,
    x86_64 ISO, i915drmfb) links -g redrew very slowly. Xfbdev drew straight into the mmap'd frame
    buffer unless rotated; on real hardware that is uncached/write-combined video memory, and
    scrolling (CopyArea), blended inactive windows and xcompmgr's compositing all read it. The
    server now times reading 256 KB of the frame buffer against RAM at start and uses kdrive's
    shadow framebuffer (draw in RAM, shadowUpdatePacked copies the damage write-only, like Xorg's
    ShadowFB) when the frame buffer is over 4x slower; -shadow/-noshadow force it; speeds and the
    choice go to /tmp/Xfbdev.log. QEMU (fb = RAM: 6117 vs 6402 MB/s) keeps drawing directly,
    where the shadow costs ~35% more server CPU (40 page scrolls of links at 1920x1080: 165 -> 229
    ticks with xcompmgr, 90 -> 121 without; xcompmgr alone nearly doubles the server's work).
    Not a tcc matter. Verification: x86_64 QEMU at 1920x1080: same rendering with the shadow,
    a -shadow server repaints fully after a VT round trip; the laptop not yet re-tested.
C31. 2026-11-20, COMMITTED (patches/netsurf/upstreamable/0001), NetSurf
    `content/fetchers/curl.c`, `content/fetchers/about/certificate.c`: every LibreSSL was taken for
    OpenSSL 1.0.x, whose X509/RSA structures the code reads directly; LibreSSL 2.7 has the 1.1
    accessors and 3.x made the structures opaque, so with 4.4.0 the build stopped with
    "dereferencing incomplete type 'x509_st'". The 1.0.x path is now for LibreSSL < 2.7 only
    (LibreSSL reports OPENSSL_VERSION_NUMBER 0x20000000 and takes the 1.1.1 code). Not a tcc
    matter.
C32. 2026-11-20, COMMITTED (patches/netsurf/upstreamable/0002), NetSurf `utils/talloc.c`: talloc
    assumed va_copy only for `__GNUC__ > 2` and otherwise defined it as `(dest) = (src)`, an array
    assignment on x86_64 ("lvalue expected" under tcc, which reports `__GNUC__` 2); it now also
    takes the `<stdarg.h>` macro when `va_copy` is defined. Not a tcc bug.
C33. 2026-11-20, COMMITTED (patches/netsurf/upstreamable/0003), NetSurf `Makefile`: the link line
    always had `-Wl,--trace` (for the relink dependency file), which tcc's linker rejects
    ("unsupported linker option '--trace'"); a test link decides now. Not a tcc bug (tcc has no
    --trace; NetSurf only loses the relink-when-a-library-changed dependency).
C34. 2026-11-20, COMMITTED (patches/netsurf/upstreamable/0004, 0005), the Makefiles of nsgenbind and
    libnslog: the bison parsers include the flex lexers' headers without a rule saying so, and
    flex/bison wrote into the build directory before it existed; parallel builds (-j4) failed
    about every second time ("include file 'nsgenbind-lexer.h' not found", "No rule to make target
    ...-lexer.c", "flex: could not create ..."). The generators wait for the build directory's
    stamp and the lexer headers are PRE_TARGETS. Not a tcc matter. Verification: six clean -j8
    builds of each in a row.
C35. 2026-11-20, build recipe (not a patch), the netsurf step: `tools/gperf/gperf.c`, the subset of GNU
    gperf (C++, so neither on the host nor buildable with tcc) that libhubbub's element-type.gperf
    and libsvgtiny's colors.gperf use (%struct-type, %ignore-case, lookup-function-name; a sorted
    table and a binary search instead of the perfect hash). Verified against both inputs: every
    keyword finds its own entry, HTML tags case-insensitively, SVG colour names case-sensitively,
    prefixes and longer strings are not found. `scripts/pkg-config.sh` accepts options after the
    package names (NetSurf's makefiles run `pkg-config libcss --cflags`); its output for the
    existing X builds is unchanged (compared with the old script on --cflags/--libs/--variable/
    --exists queries). The libressl step no longer installs its libtool .la files, whose libdir
    (/usr/lib) made libtool link curl against the host's path. Not a tcc matter.
C36. 2026-11-20, build recipe, the curl step: libcurl's configure found eventfd() in musl, but the guest
    kernel is tinyconfig-based with CONFIG_EVENTFD (and epoll, signalfd, timerfd) off, so
    curl_multi_init failed in the guest and NetSurf stopped with "NetSurf failed to initialise"
    (on the host it worked). curl is configured with `ac_cv_func_eventfd=no` (a socketpair
    instead), and a configure re-run is followed by `make clean` (no dependency tracking).
    Verification: x86_64 QEMU, startx: NetSurf renders the host's test page (CSS float, table
    cells, borders, FreeType faces, a Duktape script's result), https://en.wikipedia.org/wiki/NetSurf
    (SVG and PNG images; 31 MB resident) and its DuckDuckGo start page; the guest's curl gets
    HTTP/1.1 200 from https://example.com/ and rejects untrusted-root.badssl.com (error 60).
    NetSurf, its libraries, Duktape (a 100 000-line file) and curl all compiled with tcc
    unpatched: no tcc fix.
C37. 2026-11-20, COMMITTED (patches/netsurf/features/0006), NetSurf's JavaScript on QuickJS 2026-06-04
    (sources.lock `quickjs`) instead of Duktape 2.7 (ES5.1: every script with ES2015+ syntax
    stopped at a SyntaxError; BBC News: 47 of 52 script errors). The bindings use 93 Duktape
    C API functions; `duk_quickjs.c` implements them on QuickJS and includes quickjs.c, so that
    the bindings and the 108 000 lines nsgenbind generates compile unchanged (duktape.h includes
    `duk_quickjs.h` under NETSURF_JS_QUICKJS; NETSURF_USE_QUICKJS/NETSURF_QUICKJS_DIR select it).
    Model: one runtime and context per heap; each Duktape thread a QuickJS global object of its
    own (JS_CLASS_GLOBAL_OBJECT, the built-ins and the window object's properties copied), swapped
    into the context with its global lexical scope when the thread is used; a value stack per
    thread with the C strings handed out kept until the value goes; pointers as BigInts; "\xFF"
    keys as private symbols; errors by longjmp to the innermost C function or protected call;
    finalizers (NetSurf sets them on the prototypes) recorded at duk_set_prototype and, because
    QuickJS frees the properties before the class finalizer and forbids calls during collection,
    queued and run after the next top-level call on a stand-in object carrying the dead object's
    hidden pointers; heap destruction runs the ones queued while the context goes in a second
    context; Promise jobs after each top-level call. QuickJS needs `<stdatomic.h>`, which musl
    lacks: the netsurf step puts tcc's own (alone) on the include path. No tcc fix: QuickJS
    compiled unpatched, and its test suite (test_closure, test_language, test_builtin --std,
    test_loop, test_bigint, test_cyclic_import, test_worker, test_std, test_rw_handler) passes
    with a tcc-built qjs (test_bjson and examples/test_point need shared-library modules).
    Verification: host (-f ram, verbose log): ES2023 page (classes with #private fields, arrow
    functions with default/rest, destructuring, Map/Set, ?. ??, BigInt, Object.groupBy,
    async/await, Promise.then, setTimeout, try/catch) and DOM calls; an event page gives the
    same output on both engines (inline onclick/onload compiled, listeners, uncaught errors
    logged); a stress page (90 000 DOM wrappers, then navigation, which destroys the heap): no
    crash, 132 MB peak, 18 MB after (Duktape: 101 MB peak, 99 MB after); BBC News 8 script
    errors, none syntax (missing APIs: performance, ...); MDN fails on ES modules
    (`<script type=module>` runs as a classic script) with both. x86_64 QEMU: the test page's
    ES2023 results on screen, BBC News renders. Known: NetSurf 3.11 does not redraw DOM changes
    made after the page loaded (timers, promises: they run, the screen keeps the old text), with
    either engine; libnsfb's X window has no WM_DELETE_WINDOW, so JWM asks "Kill this window?"
    on Alt-F4 (OK closes it), with either engine (fixed by C38).
C38. 2026-11-20, COMMITTED (patches/netsurf/upstreamable/0007, 0008), libnsfb `src/surface/x.c` and
    NetSurf's framebuffer front end: the X window had no WM_PROTOCOLS, so JWM answered Alt-F4 and
    the close button with "Kill this window?", and no title or class (an empty title bar and task
    list entry). libnsfb now names WM_DELETE_WINDOW and turns that client message (SendEvent: type
    | 0x80) into NSFB_CONTROL_QUIT, sets WM_CLASS netsurf/NetSurf, and has a new optional surface
    call nsfb_set_title() (WM_NAME + _NET_WM_NAME); the front end's set_title shows "<page title> -
    NetSurf". Also in x.c: select() got the millisecond remainder as microseconds (a 50 ms wait
    lasted 50 us). Not a tcc matter.
C39. 2026-11-20, COMMITTED (patches/netsurf/features/0009, 0010), NetSurf `content/handlers/html` (html.c,
    dom_event.c, box_construct.c, box_special.c, box_textarea.c) and `css/select.c`: DOM changes
    made after the page was laid out (timers, events, promises) ran but were never drawn: NetSurf
    builds the box tree once ("NS layout is static"). A DOMSubtreeModified on a rendered node now
    schedules html_rebox (debounced; at least 3x the last rebuild apart; only when the content is
    DONE; not for form controls, options, title, script, head, nor for documents with frames or
    iframes). It resets focus/selection/drag, drops libcss's cached node data
    (nscss_reset_node_data: without it libcss asserted "old_node_data == NULL" in
    set_libcss_node_data), builds a new tree in one go (dom_to_box_sync) in its own talloc context,
    re-extracts image maps, releases the old objects after the new ones hold the cached contents,
    clears node data that still points into the old tree, frees it, reformats and redraws. Form
    gadgets keep their text areas and select options. Not a tcc matter. Verification: host
    (-f ram): a page changing text, list items, a class and inserting an image every 300 ms
    rebuilt 5 times in 0-1 ms each, the input kept its value; the stress page (13 rebuilds), the
    event and ES pages, BBC News and Wikipedia: no crash. 0010: a rebuilt tree takes over the old
    tree's loaded objects for the same URL (html_fetch_object during the rebuild; only objects that
    had a box, whose callback handles animation frames), so images do not vanish until a cache
    fetch returns; and the last object that arrives after the page is DONE reformats (before, one
    arriving within the minimum time between reformats stayed invisible: a script-inserted <img>).
    x86_64 QEMU: a page that changes text, a class and list items and inserts an image every second
    shows every change, the static image stays, the input keeps its value; the test page's
    await-after-setTimeout text, never drawn before, appears.
C40. 2026-11-20, COMMITTED (patches/netsurf/upstreamable/0011), libnsfb `src/surface/x.c`,
    `src/cursor.c` and the framebuffer front end (framebuffer.c, fbtk/fbtk.c): the X window had
    min = max size hints, so JWM showed no maximize button and could not resize it; it now has
    only a minimum (300x200), asks for StructureNotify, a ConfigureNotify with a new size becomes
    NSFB_EVENT_RESIZE (the front end's gui_resize existed for SDL), and x_set_geometry re-creates
    the image (SHM or not) and the pixmap on a live surface. The window hid the X pointer and
    libnsfb drew NetSurf's pointer bitmaps into the page; nsfb_cursor_set_system() (new, optional
    surface call) shows the X server's pointer from the cursor font (left_ptr, hand2 over links,
    xterm over text fields, watch, fleur), as JWM does, and the software cursor is no longer drawn
    (its location is still tracked); surfaces without one keep the software cursor. Not a tcc
    matter. Verification: x86_64 QEMU: maximize button in JWM's title bar, Alt-F10 maximizes, the
    toolbar and page reflow to 1024 px; the X arrow over the page, the hand over a link (status bar
    shows its URL), the I-beam over the URL bar.
C41. 2026-11-20, COMMITTED (patches/netsurf/upstreamable/0012, 0013), found investigating why
    youtube.com stays blank (it needs XMLHttpRequest/fetch, Custom Elements, Shadow DOM,
    MutationObserver, ... which NetSurf lacks, and spends ~6 s compiling its 10.9 MB app script; its
    first error was "argument 2 (capture) requires a bool"). 0013, NetSurf's JavaScript events: the
    WebIDL declared addEventListener/removeEventListener's third argument "optional boolean
    capture", so the generated binding rejected options objects ({passive: true}, {once: true});
    now "any" (the binding already read the object). event_target_register_listener and
    _unregister_listener scanned the callback instead of the listener array and compared the wrong
    stack slots: every addEventListener replaced the previous listener of that event, and
    removeEventListener removed nothing. dukky_shuffle_array deleted one past the moved last element
    (it stayed twice), the dispatch loop skipped the listener after a once listener, and an
    element's libdom listener was registered for the phase of its first script listener only (later
    listeners of the other phase never ran): elements now get a bubbling and a capturing libdom
    listener, every script listener runs once at the target. 0012, libdom
    (`_dom_node_dispatch_event`): the target was in the capture/bubble array as well as in its own
    phase, so its listeners ran twice (the "click fires twice" noted under C37), and events with
    bubbles = false bubbled. Not tcc matters, and the same with Duktape. Verification (host, -f
    ram): options objects, once, removeEventListener with {capture: true}, two listeners on one
    event, capture/target/bubble order over div and body, a non-bubbling event; the event, dynamic,
    stress and ES test pages unchanged.

C42. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0013 amended), found by the new test
    page tests/netsurf/pages/events-options.html: removeEventListener("click", h) did not remove
    a listener added with {passive: true}, and a second addEventListener of the same callback with
    other passive/once options added it twice. event_target_register_listener and
    _unregister_listener compared all listener flags; the DOM's listener identity is type,
    callback and capture only. Both compare the capture bit now. Verification: tests/netsurf/run.sh
    (events-options passes).

C43. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0015), found writing the NetSurf test
    pages (phase 0 of docs/NETSURF-JS.md): a local page's <script src="x.js"> never ran ("failed:
    UnacceptableType"). The framebuffer front end's fetch_filetype, which types file: URLs by
    their extension, knew CSS and images only and called everything else text/html, which is no
    script type. .js and .mjs are application/javascript now, .json application/json, .txt
    text/plain. This affected local pages in the guest too. Verification: every test page loads
    harness.js.

C44. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0017), found by the test page
    events-load.html (phase 0) and phase 1 of docs/NETSURF-JS.md: html.c never fired
    DOMContentLoaded (the place had only a comment), the load event called only window.onload or
    <body onload> and never the listeners added with window.addEventListener, and
    EventTarget.dispatchEvent returned at once for a target that is no node (the Window). Now
    DOMContentLoaded is fired at the document (bubbling) when the parser is done, and
    dukky_dispatch_to_object runs a non-node target's listeners (once listeners dropped) for
    js_fire_event and dispatchEvent. Verification: events-load.html, events-ctor.html.

C45. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0018), found writing dom-select.html:
    the list proxies of generics.js (childNodes, getElementsByTagName, attributes) tested
    typeof key == 'number', but property keys reach a Proxy as strings, so list[0] was undefined;
    methods fetched through the Proxy ran with it as this. HTMLCollection had no length, item or
    namedItem; document fragments got Node's prototype (no DocumentFragment members). Fixed, with
    Element.namespaceURI and Document.readyState implemented and duk_is_object added to the QuickJS
    layer. Verification: dom-select.html, dom-api.html.

C46. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0016): nsgenbind defined WebIDL
    operations as non-writable and non-configurable and attributes as non-configurable; WebIDL's
    ECMAScript binding makes both configurable (operations writable too). Scripts and polyfills
    could not replace any member, so webapi.js (features/0019) could not fill in the stubs. Also
    found: Element.innerHTML's getter returned "" and HTMLElement.style a new empty object on every
    read (both now in webapi.js). Verification: tests/netsurf/run.sh, 14 pages.

C47. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0022), found writing MutationObserver
    (phase 3 of docs/NETSURF-JS.md) on libdom's mutation events: removeChild dispatched
    DOMNodeRemoved itself and again through _dom_node_detach (every removal reported twice);
    replaceChild dispatched no mutation event at all (_dom_node_replace relinks the nodes
    directly); nodeValue of a Text, Comment or CDATASection node set the value without
    DOMCharacterDataModified. removeChild now leaves the event to the detach, replaceChild
    dispatches the removal and an insertion per new node, and nodeValue goes through
    dom_characterdata_set_data. Verification: observe-mutation.html.

C48. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0023), found by observe-mutation.html:
    CharacterData's data, length, substringData, appendData, insertData, deleteData and
    replaceData were nsgenbind's empty stubs (text.data read undefined, writes were lost; the
    NETSURF_JS_TRACE line named them). CharacterData.bnd binds them to libdom's characterdata
    calls. Verification: observe-mutation.html.

C49. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0025), found by observe-mutation.html in
    the x86_64 guest (passed on the host): the framebuffer front end's scheduler added each
    callback at the front of its list and ran the due ones from the front, so callbacks due in the
    same run ran newest first (setTimeout(a, 0); setTimeout(b, 0) ran b, then a). Under X the main
    loop polls less often than with the ram surface, and MutationObserver's delivery timer for the
    parser's records ran after a later script's timer. The list is kept in time order now, equal
    times in the order added (the windows, atari and monkey front ends have the same code; not
    built here). Verification: timers.html (new check "0 ms timeouts in order", failed before:
    "c,b,a"), observe-mutation.html in the guest.

C50. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0026), found running YouTube (phase 4 of
    docs/NETSURF-JS.md; a crash right after DOMContentLoaded, backtrace from a dev binary linked
    with tcc -g, which keeps the symbol table): libdom's _dom_event_initialise never set an event's
    target and current target, and dispatch stored them as plain pointers. event.target of an event
    a script made and dispatched at the Window read garbage (a jump into the heap), and an event
    kept after its node was freed pointed at freed memory. Both start as NULL and hold a node
    reference now. Same patch: changing the data of a text node without a parent dispatched
    DOMSubtreeModified at NULL (textContent or data of a detached text node crashed).
    Verification: events-window.html, observe-mutation.html (new checks; the old build crashed).

C51. 2026-11-21, COMMITTED (patches/netsurf/upstreamable/0027), found by YouTube's Web Components
    polyfill (phase 4): DOMContentLoaded never reached the Window's listeners (fired at the
    Document only, and libdom's tree ends there), events at the Window had no target (the polyfill's
    listener wrappers dropped load), document.currentScript was approximated by the last <script>
    of the document (BBC's chunk loader read another script's src), errors thrown in event listeners
    were logged at DEBUG level only and promises rejected without a handler were dropped by the
    QuickJS layer (the BBC page had 45 such rejections, all from the currentScript error),
    timer handles started at 0 so clearTimeout(0) cancelled the first timer, script elements
    never got their load or error event (a loader waiting for onload stalled), and
    classList.value of an element without a class attribute read a NULL dom_string (a crash).
    All fixed; createComment and createProcessingInstruction implemented, template elements get
    HTMLTemplateElement's prototype, doctypes DocumentType's. Verification: events-window.html,
    errors.html (3 expected uncaught errors), timers.html, dom-interfaces.html.

C52. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0029), found probing why YouTube's app
    stamped nothing (run.sh --probe): Element.innerHTML ran a document parse and took the body of
    the fragment's first child; markup starting with a comment puts the comment first, so the
    result was empty (YouTube's Polymer templates all start with <!--css-build:shady-->).
    Attribute nodes were bare Nodes (attr.name undefined: Polymer's template parser failed).
    textContent of an empty element was undefined (YouTube's render check reported "zc").
    The list proxies indexed through target.item(), which ShadyDOM replaces with i => list[i]
    (an endless recursion). html_begin_conversion runs again whenever a script or style sheet
    added after the parse finishes, and fired DOMContentLoaded each time (a listener deleting
    its own global then failed). An on<event> handler set to a non-function was called. QuickJS
    allowed scripts 1 MB of C stack, too little for Polymer's nested element construction
    (stack overflow). All fixed. Verification: dom-interfaces.html, dom-api.html,
    events-window.html (new checks failing on the old build); YouTube search results render
    (20 ytd-video-renderer with their titles).

C53. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0031), found when YouTube's search page
    crashed NetSurf in the x86_64 guest (a NULL document in createElement, from dmesg's ip mapped
    on a copy of the build tree relinked with tcc -g) and, run on the host at 25% CPU
    (NETSURF_TEST_CPU), its app script ended in "InternalError: interrupted": js_newheap was given
    the script_timeout option and ignored it for a fixed 10 s, so on a slow machine the 10 MB app
    script was stopped half-way through its setup. The option is honoured now (0: no limit) and
    userland/netsurf/Choices sets 120 s. Also (features/0032): SVG elements had no style, so
    el.style = "..." made a string property and el.style.cssText then threw (YouTube's icons).
    Verification: style.html (SVG checks), the slowed-down host run (no interruption).

C54. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0033), found because YouTube's thumbnails
    stayed visibility: hidden after their "ytCoreImageLoaded" class was added (phase 5): libdom
    caches an element's classes for selector matching and built the cache only when the class
    attribute was created, so changing an existing class attribute never restyled (selectors kept
    matching the old classes). _dom_attr_set_value now rebuilds the cache for a class attribute.
    Verification: style.html ("class change restyles" failed before: 50->50).

C55. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0034 and features/0035), found probing
    YouTube's search page (phase 5): images never got load or error events (the object callback
    now fires them); document.all was undefined, so "x === document.all" held for every undefined x
    and YouTube's polymer-resin sanitizer turned undefined bound values into "zClosurez" (the
    results container was hidden with hidden="zClosurez"); it is now a collection with QuickJS's
    [[IsHTMLDDA]] (falsy, typeof "undefined", not === undefined). Also: interface objects had no
    name; IntersectionObserverEntry members were own properties, so YouTube's observer polyfill
    replaced ours, and that polyfill and our observers' polling ran on the page's wrapped timers.
    Verification: images.html, dom-interfaces.html, observe-geometry.html; YouTube's search page in
    the guest shows its results with thumbnails.

C56. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0036), found when libcss's new var()
    support (features/0037) turned YouTube's results into black blocks: NetSurf has no opacity, so
    a box with opacity: 0 was drawn opaque, and the hover layers pages keep invisible that way
    (YouTube's yt-interaction .fill, background-color: var(...)) covered the content; before var()
    their colour was dropped. Boxes with opacity 0 and their contents are no longer drawn; other
    opacities are still drawn opaque. Verification: YouTube's search page in the guest.

C57. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0038), found because YouTube's search
    header overlapped the masthead: layout_next_margin_block went down into absolutely positioned
    and fixed boxes when it looked for the box a margin collapses to. Inside the fixed masthead it
    found the 56px flex bar, made it the collapse target, and the page manager's
    margin-top: var(--ytd-toolbar-height) was never applied (even 100px !important was ignored).
    Such boxes and their margins now take no part in the collapse. Found by replaying a captured
    copy of the live DOM offline, hiding parts until the margin came back. Verification: style.html
    ("margin after a fixed sibling", 300 before, 356 now); YouTube's results start below the
    masthead in the guest.

C58. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0039), found serialising YouTube's DOM:
    document.createElementNS read both the namespace and the name from argument 0 (an upstream
    NetSurf bug), so every element it made was named after its namespace
    (<http://WWW.W3.ORG/2000/SVG>). libdom also upper-cased SVG names and gave them HTML element
    types (an SVG a was an HTMLAnchorElement). Foreign-namespace elements now keep their names and
    are plain elements. Verification: dom-api.html (two new checks failed before).

C59. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0040), found while testing C57: a <style>
    element made by a script never applied (only the parser registered style elements), and a
    style sheet that finished loading after conversion was ignored ("NS layout is static"). Script
    <style> elements are registered on insertion. A sheet that finishes later rebuilds the selection
    context from the loaded sheets and the box tree, and the content still goes on to done. A rebox
    requested during the first box conversion now runs when it finishes (it was dropped before).
    Verification: style.html ("style elements added by a script": 946,946,946 before, 11,22,33 now).

C60. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0042), found while adding mask-image:
    the framebuffer front end's path plotter was a stub ("path unimplemented"), so NetSurf on the
    framebuffer never drew an SVG image (img, background or mask). Paths are now flattened, filled
    by the non-zero winding rule with a scanline filler, and stroked. libnsfb's own path joins the
    subpaths into one polygon, which fills the holes in letters. Verification: page mask (an SVG
    <img>, a ring with a hole) in the guest; YouTube's logo.

C61. 2026-11-23, COMMITTED (patches/netsurf/features/0045), found from YouTube's 42 console
    errors "cannot set property 'cssText' of undefined": features/0032 had put style on
    Element.prototype too, for SVG elements, whose wrappers were plain Elements. YouTube's component
    wrapper (_.hB) gives each declared prop whose name is own on Element.prototype
    (XGy = Object.getOwnPropertyNames(Element.prototype)) an accessor without a getter. So
    el.style of yt-attributed-string read undefined. SVGElement is now declared as an Element
    (cssom.idl, SVGElement.bnd), SVG-namespace nodes get it, and style is on HTMLElement and
    SVGElement only, as in browsers. Verification: style.html (two checks failed before); no
    console errors on YouTube's search page.

C62. 2026-11-23, COMMITTED (patches/netsurf/features/0047), found because YouTube's icon
    placeholders stayed empty: our fetch and XMLHttpRequest sent no Origin header, and
    www.gstatic.com answers with Access-Control-Allow-Origin only to requests that have one
    (Vary: Origin). Our CORS check then refused the icons. Cross-origin CORS-mode requests and all
    non-GET/HEAD requests now send Origin; a script's forbidden headers are dropped.
    Verification: net-fetch.html, net-xhr.html (new acao=origin endpoint in tests/netsurf/server.py;
    the checks failed before); YouTube: 0 of 102 icon fetches fail (dozens did).

C63. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0046), found drawing YouTube's outline icons:
    libsvgtiny read path arc arguments with sscanf %f, so the flags, which SVG lets be written
    without separators ("a9 9 0 110 18", "0 00.152"), were read as numbers and the path broke. Rings
    were drawn as discs. The flags are now read as single characters. Verification: YouTube's info,
    person and clear icons in the guest.

C64. 2026-11-23, COMMITTED (patches/netsurf/features/0049), found because YouTube's icon wrappers
    were 0x0: libcss dropped every rule using :is() or :where() (YouTube sizes icons with
    :where(.ytIconWrapperHost)). Selectors are expanded when parsed ("A:is(X, Y) B" becomes
    "A X B, A Y B"). Verification: style.html (4 new checks failed before).

C65. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0050), found by tests/netsurf/run.sh's new
    crash report: YouTube's search page segfaulted the browser in about half the runs, a NULL
    read in dom_document_create_element_ns (from the kernel log: segfault at 0, mapped through an
    unstripped relink of the same tree). A temporary trace in libdom's inline wrappers led to the
    createElement binding with a NULL document: the generated bindings took this's private data
    as their interface's without checking this, so Document.prototype.createElement.call(window)
    read Window's private data as a Document's (an upstream NetSurf bug). nsgenbind now emits a
    check (dukky_this_is: the interface's prototype on this's chain), and the call throws
    TypeError: Illegal invocation, as in browsers. About 300 KB more code. Verification:
    dom-api.html (the old build crashes on it); six YouTube runs without a crash.

C66. 2026-11-23, COMMITTED (patches/netsurf/upstreamable/0051), found because YouTube's search
    button was 16 px tall in its 40 px bar: (1) a flex item stretched to its line was laid out
    again, but height: 100% inside it saw its height: auto and fell back to content height (CSS
    Flexbox 9.8: the stretched size is definite). It is now marked DEFINITE_HEIGHT while it is laid
    out again. (2) Inline children of a flex container (a span) were not blockified, and box_button
    made every button an inline block, even a flex item, so neither stretched. Verification:
    style.html (two checks failed before); YouTube's search and filter buttons in the guest;
    DuckDuckGo unchanged.

C67. 2026-11-24, COMMITTED (patches/netsurf/upstreamable/0052), found on YouTube's watch page in the
    guest: "Assertion failed: old_node_data == NULL" in set_libcss_node_data. A node can be selected
    twice while the box tree is made in slices (a script moves it after it was selected). The stale
    data is freed. Release builds crashed there instead (a segfault on the watch page).

C68. 2026-11-24, COMMITTED (patches/netsurf/upstreamable/0053), libcss truncated rgba() alpha to a
    byte (0.05 became 12, 0.5 became 127). It now rounds, as browsers do. Verification: translucent.html.

C69. 2026-11-24, COMMITTED (patches/netsurf/upstreamable/0054), translucent colours were drawn
    opaque on the framebuffer (YouTube's rgba(0,0,0,0.05) overlays were black boxes). libnsfb
    ignores the 255-alpha byte of NetSurf's colours. Fills are blended with the screen; one-colour
    plots get the colour over white (text over its background); the toolkit's 0xff colours stay
    opaque; translucent fills knock nothing out (desktop/knockout.c). Verification: translucent.html
    by eye in the guest; YouTube's watch page buttons.

C70. 2026-11-24, COMMITTED (patches/netsurf/upstreamable/0055), inline-flex boxes were not placed on
    their line in the last pass of line layout, and the line was not made as tall as them (YouTube's
    logo fell out of the masthead). Verification: style.html ("line with an inline-flex box", 0 before).

C71. 2026-11-24, COMMITTED (patches/netsurf/features/0057), html_rebox_walk (features/0009) walked each
    sibling list n squared times. Rebuilding YouTube's watch page box tree took 14-18 s on the host,
    now 0.8 s. Found by sampling backtraces under gdb (user-space perf is not allowed on this host).

C72. 2026-11-24, COMMITTED (patches/netsurf/upstreamable/0058), the body's overflow was not
    propagated to the viewport (CSS 2.1 11.1.1). With body { overflow-y: scroll } (YouTube) the body
    was a scroll box one screen tall: the window never scrolled and scripts saw a one-screen document.
    Verification: YouTube's scrollHeight (632 before, 6012 now); scroll.html.

C73. 2026-11-24, COMMITTED (patches/netsurf/upstreamable/0060, 0061, features/0062), reported by the
    user: searching from YouTube's home page in the host browser (tests/netsurf/browse.sh) showed
    garbage, with "InternalError: stack overflow" logged thirty times. The search navigated to a new
    results page, and the browser window's single JavaScript heap kept the interface prototypes,
    which belong to the heap, across pages. The new page's Custom Elements polyfill took the old
    polyfill's createElement for the native one, and each constructor created the next element
    without end (40 levels before the 8 MB limit, unbounded after it). Each page now gets its own
    heap (0060). Found on the way: script elements ran again when inserted again (libdom's
    "already started" flag was never used, 0061); scripts may now use up to 48 MB of stack
    (~6700 calls, was ~900); and our createElementNS wrapper could reenter a page's createElement
    (0062). Verification: realm-1-set/realm-2-check (failed before); YouTube search from the home
    page, 20 results and no overflow.

C74. 2026-11-24, COMMITTED (patches/netsurf/upstreamable/0063), found because YouTube's result links had
    no href and the home page showed nothing: libdom checked attribute names against XML's Name rule,
    so the HTML parser's attributes with other characters were dropped and setAttribute refused
    them. Polymer templates bind attributes with names such as href$= and title$=, so every
    attribute binding was lost. Names are now valid as the DOM standard has them (no whitespace,
    NUL, /, = or >). Verification: dom-api.html (two checks failed before); links with href went
    from 58 to 159 on the search page; the home page shows its history-off notice in the guest.
C75. 2026-11-26, COMMITTED (patches/tinyx/features/0008), TinyX `kdrive/linux/mouse.c` (MouseInit,
    EvAbsScan/EvAbsOpen/EvAbsRead): mouse integration in virtual machines. Absolute pointers (QEMU's
    USB tablet, VMware's vmmouse, VirtualBox's vboxguest "mouse integration" device, tablets,
    touchscreens) reached Xfbdev only through /dev/input/mice as relative motion, which the
    server accelerated: the X pointer drifted from the host's (QMP testing had to step the
    pointer 3 px at a time). Every /dev/input/event* with ABS_X/ABS_Y that is not a touchpad
    (INPUT_PROP_POINTER, or BTN_TOOL_FINGER without INPUT_PROP_DIRECT), joystick or accelerometer
    is now grabbed (EVIOCGRAB: mousedev no longer sees it) and moves the pointer to its position
    scaled to the screen, with its left/middle/right buttons (BTN_TOUCH = left). Not a tcc matter.
    Verification: QEMU's USB tablet and vmmouse (x86_64), VirtualBox's integration device (x86_64
    and i386): the cursor within 2 px of each of four points set from the host; right click opens
    JWM's menu; relative PS/2 motion still moves the pointer.
C76. 2026-11-26, COMMITTED (patches/tinyx/upstreamable/0009), TinyX `fb/fbwindow.c`
    (fbCopyWindow): the Composite port left out X.Org's translation of the copy region by the
    window pixmap's -screen_x, -screen_y, so moving a child of a redirected window copied the
    wrong rows (past the pixmap's end low on the screen: JWM's tray re-laid out after a resize,
    a segfault in fbBlt found with a frame-pointer backtrace and a CopyWindow log). Not a tcc
    matter. Verification: the session through six resizes with xcompmgr, no crash.
C77. 2026-11-26, COMMITTED (patches/tinyx/features/0010), TinyX `kdrive/fbdev/kms.c` (new),
    `fbdev.c`, `fbdev.h`, `fbinit.c`: KMS mode, so that the screen can change size (the fbdev
    emulation cannot grow). Two bugs on the way: the KMS update function was never chosen,
    because `scrpriv->randr` is RR_Rotate_0 = 1 and the rotation branch took it (no DIRTYFB:
    a black screen); after a shrink, damage of the larger screen still pending was copied past
    the new buffer (now clipped to it). vboxvideo drops VBVA updates around a mode change, so
    the whole buffer is marked dirty again 0.3 s and 1.5 s after a resize. Not a tcc matter.
C78. 2026-11-26, COMMITTED (patches/xcompmgr/upstreamable/0001, the component's first patch),
    xcompmgr `configure_win()`: after a root resize the new back buffer was painted only where
    damaged and then copied whole to the screen, and the windows' named pixmaps kept showing
    the old ones (the desktop's picture at the old size); now the whole screen is damaged and
    the pixmaps, pictures, shadows and the root tile are made anew. Not a tcc matter.
C79. 2026-11-26, COMMITTED (patches/xfiles/features/0006), xfiles `widget.c`: the desktop window
    follows the root's size (StructureNotify on the root; the idle tick checks the real size,
    JWM's restart may drop the request) and reloads the wallpaper, whose pieces in the icon
    layer were cut from the old one. Not a tcc matter.
C80. 2026-11-26, COMMITTED (patches/jwm/upstreamable/0004), JWM `src/event.c`
    (HandleConfigureNotify): JWM restarts in place on a new root size and then reads
    DisplayWidth/DisplayHeight, which Xlib keeps from the connection's start, so a later change
    back to that size went unnoticed; the Screen structure gets the new size. Not a tcc matter.
C81. 2026-11-26, COMMITTED (patches/xdm/upstreamable/0007), xdm `greeter/Login.c` (RootEvent,
    PlaceBox, Realize, Destroy, SetBackgroundFromProperty) and userland/xdm/xdm-help.c: the login
    screen follows the screen's size. The greeter watches the root (XtRegisterDrawable + a raw
    event handler): a new size re-centres the box, above xdm-help's band (_XDM_HELP_TOP), a new
    frosted wallpaper is cut again; xdm-help redraws the greeter's wallpaper for the new size and
    moves its band, its text wrapped to the screen's width at the largest size (10.5 to 5.5
    points) that leaves room for the box, so that none of it is lost on a small screen. Xft's
    DPI comes from the screen's size in millimetres, which Xlib keeps from the connection's
    start: xdm-help, the greeter and JWM scale it with the pixel size from the values at
    start (and the server from its first size), or the text shrank with every resize. Not a
    tcc matter. Verification: nine sizes down to 640x360 and a session round trip in
    VirtualBox, both arches, the greeter on QEMU's standard VGA unchanged.

## The device drivers (2026-10-26)

`kernels/linux/drivers.config` (PCI, TCP/IP with Ethernet, Wi-Fi, Bluetooth, sound, USB, mouse,
KMS video; see `kernels/README.md`) took the kernel from 1588 to about 3500 configuration lines
and tcc through the block layer, SCSI, USB, DRM, ALSA, mac80211, the Bluetooth stack and the
crypto library for the first time. The x86_64 build of it needed six compiler fixes, a set of
assembler opcodes and three kernel patches, the i386 build and boot three more compiler fixes (the last, 114, for the
shell's signal handling, found the day after);
the whole kernel is still compiled, assembled and linked by tcc and tld (x86_64: 2085 tcc
invocations, 0 gcc, a 6.5 MB bzImage; i386: 2099, a 6.0 MB bzImage) and a kernel patch (K20) corrects the
convention of the K14 division helpers.

106. 2026-10-26, COMMITTED, `tccgen.c` (gen_cast_to_union).
    Problem: `lib/crypto/aes.c` and `net/bluetooth/smp.c` call `aes_encrypt(&key->aes, ...)`
    whose parameter is a transparent union of `const struct aes_enckey *` and `const struct
    aes_key *`: the argument is a `struct aes_enckey *` (not const), the member match was an
    exact one (fixes 25/32) and failed: "cannot convert 'struct aes_enckey *' to 'union
    <anonymous>'". GCC passes any argument that could be assigned to a member.
    Fix: when no member matches exactly, the first pointer member whose target type is the
    argument's ignoring qualifiers (or either side void) takes it; an integer constant 0 goes
    into the first pointer member as a null pointer.
    Verification: 161 (const members, non-const, void and null arguments); aes.c and smp.c
    compile; the Bluetooth stack initializes in the guest.

107. 2026-10-26, COMMITTED, `include/tccdefs.h`.
    Problem: `crypto/ecc.c` calls `__builtin_usubll_overflow()` when the compiler has no
    `__builtin_subcll()`: implicit declaration. Only the type-generic
    `__builtin_add/sub/mul_overflow` existed (fix 82).
    Fix: the 18 typed forms `__builtin_{s,u}{add,sub,mul}{,l,ll}_overflow` as macros that cast
    the operands and the result pointer and call the generic ones.
    Verification: 161 (usubll, uadd, sadd, smulll, umul with and without overflow; gcc's
    values); ecc.c compiles.

108. 2026-10-26, COMMITTED, `tccgen.c` (decl0).
    Problem: `drivers/gpu/drm/drm_modes.c`: `int vsyncandback_porch, __maybe_unused vback_porch,
    hblank;` -- an attribute before a declarator that is not the first of its declaration:
    "identifier expected".
    Fix: `parse_attribute()` on the declarator's attributes before `type_decl()` at the top of
    the declaration loop (the first declarator's attributes are taken by parse_btype already,
    so nothing changes for it).
    Verification: 161 (unused, aligned, in a static declaration list too); drm_modes.c compiles.

109. 2026-10-26, COMMITTED, `tcc.h` (INCLUDE_STACK_SIZE 32 -> 200).
    Problem: `block/blk-mq-dma.c` nests 33 headers deep (... little_endian.h, linux/swab.h,
    uapi/linux/swab.h, uapi/asm/swab.h; `gcc -H` counts the same): "#include recursion too
    deep" at a depth gcc allows (its limit is 200).
    Fix: the stack holds 200 entries (pointers; the memory is negligible).
    Verification: 161 includes a header that includes itself 40 times; blk-mq-dma.c compiles.

110. 2026-10-26, COMMITTED, `tccgen.c` (struct_decl, enum part).
    Problem: the first boot with the USB stick attached died with a NULL dereference in
    `blk_mq_tag_is_reserved()` from `__blk_mq_free_request()` (the SCSI scan of the stick
    freeing its first request; the trace resolved with System.map). The disassembly showed
    `rq->tag != BLK_MQ_NO_TAG` compiled as `movslq %eax,%rax; mov $0xffffffff,%ecx; cmp
    %rcx,%rax`: a 64-bit comparison of the sign-extended int tag with 0x00000000ffffffff,
    which a tag of -1 never equals, so the function went on to put a tag that was never
    taken through a NULL `hctx->tags`. `block/blk-mq.h` declares `enum { BLK_MQ_NO_TAG = -1U,
    BLK_MQ_TAG_MIN = 1, BLK_MQ_TAG_MAX = BLK_MQ_NO_TAG - 1 }`: while the list is parsed every
    enumerator was pushed as an `int`, so `BLK_MQ_NO_TAG - 1` folded as a signed int (-2),
    the enum's range became [-2, 0xffffffff] and the enum and BLK_MQ_NO_TAG became `long`.
    C23 6.7.3.3 (and GCC) give an enumerator whose value does not fit int the type of its
    expression inside the list (unsigned int here), so the subtraction folds unsigned.
    Fix: the enumerator's provisional type is its expression's type when the value does not
    fit int; the final pass that types the members from the completed enum resets the
    provisional types (a decimal 4294967295 is a `long` expression and ends as an unsigned
    int, as in gcc).
    Verification: 161 (`is_no_tag(-1)` true with an int argument, the sizes of the
    constants, the folded value); `sizeof`/comparison results of eight enum shapes identical
    to gcc's; the stick's SCSI scan completes and `/dev/sda` appears (see the boot below).

111. 2026-10-26, COMMITTED, `libtcc.c` (guess_filetype).
    Problem: `tcc -run` on a C script whose name has an unknown extension -- udhcpc's
    `/usr/share/udhcpc/default.script`, a `#!/usr/bin/tcc -run` program as every script of the
    image -- refused it as "unrecognized file type" (only `.c/.h/.i`, `.S/.s` and no extension
    are C or assembly; anything else is a binary).
    Fix: a file with an unknown extension whose first two bytes are `#!` is C.
    Verification: the script runs under its name; udhcpc configures eth0 in the guest.

112. 2026-10-26, COMMITTED, `tccgen.c` (unary, TOK_LAND).
    Problem: the i386 kernel's link had an undefined `__here` from drm_mode_config.o. The
    generic `_THIS_IP_` is `({ __label__ __here; __here: (unsigned long)&&__here; })` (x86_64
    uses a rip-relative `lea` instead), and as a `return` value the statement expression's
    value leaves the block before any code references the label; label_pop() defines the ELF
    symbols only of labels that already have one (`s->c`, set by the first relocation), so
    the kept label (LABEL_GONE) never got its symbol and the later relocation made an
    undefined one. Reproducer: `unsigned long f(void) { return _THIS_IP_; }` on both targets
    (as a call argument or in an `if` it worked by chance of evaluation order).
    Fix: taking the address of an already defined label calls put_extern_sym() at once.
    Verification: 161 (the address lies inside the function, two addresses differ by less
    than 64 bytes); the i386 kernel links.

113. 2026-10-26, COMMITTED, `tcc.h` (FuncAttr.func_cdecl), `tccgen.c` (parse_attribute,
    post_type, merge_funcattr, is_compatible_func, patch_type).
    Problem: the first i386 boot with networking died in `csum_partial` (arch/x86/lib/
    checksum_32.S): a page fault in the unrolled adc block with ECX = 0x171ea6b blocks to go
    and EDX (the length) = 0xc0dd3838, a pointer. The caller, mld_sendpack (the first IPv6
    MLD report), had passed the arguments in %eax/%edx/%ecx: `pushl`×3 then `popl` into the
    registers, the -mregparm=3 convention, while the assembly reads them from the stack. The
    prototype is `asmlinkage` = `__attribute__((regparm(0)))`, and regparm(0) set nothing in
    tcc (`if (n > 0) func_call = FASTCALL1 + n - 1`), so the function was indistinguishable
    from one without an attribute and got the default (fix 65 added -mregparm). The x86_64
    kernel has no asmlinkage callee that C calls with arguments through the stack, and the
    earlier i386 kernels had no networking: csum_partial was the first.
    Fix: a FuncAttr bit `func_cdecl` records an explicit cdecl or regparm(0); post_type does
    not apply the -mregparm default to it; a redeclaration without the attribute is
    compatible with it (is_compatible_func) and takes it over (merge_funcattr, now also
    called for a later prototype in patch_type), as GCC merges attributes across
    declarations.
    Verification: 162 on i386 with -mregparm=3 (the attribute on the prototype or on a later
    one, called from C and the way assembly calls, through pushed arguments; a function
    without the attribute called through registers); the i386 guest's DHCP, ICMP, HTTP and
    IPv6 checks pass (see below).

K20. 2026-10-26, COMMITTED (upstreamable; completes K14), `lib/math/divdi3.c`: the four libgcc
    division routines are `asmlinkage`. tcc calls `__divdi3` & co. the way it calls any libgcc
    helper, with both operands on the stack, also under -mregparm=3, while the kernel compiled
    them with its default register convention: `a` was taken from %eax:%edx (the caller's
    leftovers) and `b` from where the caller had pushed `a`, so every 64-bit division by a
    constant on i386 (`/ 8`, `/ 100`, `/ PAGE_SIZE`) had computed a wrong quotient since
    K14 without anybody noticing, until `__find_get_block_slow()` divided by zero mounting
    the first FAT filesystem (i386 devices-test). Found because fix 113 made regparm(0)
    effective: before it the attribute would have changed nothing. (Not a tcc change: the
    compiler's libcall convention is cdecl, as libtcc1's routines expect.)

114. 2026-10-27, COMMITTED, `tcc.h` (ASMOperand.reg2), `i386-asm.c` (asm_compute_constraints,
    asm_gen_code).
    Problem (reported by the user: running tcc in the i386 guest made QEMU exit): every return
    from a signal handler in the 32-bit guest was refused, "sh[108] bad frame in 32bit
    sigreturn", so the interactive busybox shell died on the SIGCHLD of its first child and
    init rebooted. The gen-2 kernel of 2026-10-23 did the same; the same busybox runs on the
    host kernel. gdb on the guest (`run.sh -- -gdb tcp::1234`, breakpoints in the sigreturn
    path): `copy_sigframe_from_user_to_xstate()` returned -EINVAL because the xstate header in
    the user frame read `xfeatures = 0xc24ebcc4_00000003`, a kernel stack address in the high
    half. `set_xfeature_in_sigframe()` reads and writes that 64-bit field with `__get_user`/
    `__put_user`, whose i386 forms bind the value to a register variable (`register u64
    __val_pu asm("%eax")`, "r"(__val_pu)) and expect the pair %eax:%edx (getuser.S/putuser.S:
    `movl %eax,(%ecx); movl %edx,4(%ecx)`); tcc loaded only %eax and left %edx as it was.
    Fix: a 64-bit register variable operand is a double register value: the named register
    and GCC's next one (eax:edx, edx:ecx, ecx:ebx, ebx:esi, esi:edi) in a new `reg2`, loaded
    and stored like the "A" constraint's pair, both allocated, and the generic 'r' allocation
    no longer drops the pair.
    Verification: 157 (input, output and read-write pairs on eax and edx; gcc agrees); the
    i386 guest's shell survives `tcc -run hello.c`, a program's SIGUSR1 handler returns (the
    SIGALRM one too, once C4 gave the kernel alarm()), devices-test still passes on both
    architectures.

115. 2026-11-03, COMMITTED (patches/tinycc/bugfixes/0111), `tccgen.c` (decl_initializer).
    Problem: a scalar's braced initializer may end in a comma like any other initializer
    list (C99 6.7.8: `{ initializer-list , }`), and xfiles' `control/dragndrop.c` passes
    `&(long){ 0x7FFFFFFF, }` to XChangeProperty; tcc wanted the closing brace right after
    the value: "'}' expected (got ',')". GCC accepts `long x = { 1, };` and the compound
    literal alike. Fix: after the value of a braced scalar initializer an optional comma is
    skipped before the brace. Test: 161_gnu_extensions2.c (a global, a local and a compound
    literal with the trailing comma, and a plain braced scalar).
    Verification: 161 passes, `make test` ALL TESTS PASSED on the host, xfiles compiles;
    the kernel (both architectures), musl, busybox and the rest rebuilt with the fixed
    compiler as before.

116. 2026-11-03, COMMITTED (patches/tinycc/bugfixes/0112), `tcc.h` (FuncAttr.func_stdcall),
    `tccgen.c` (parse_attribute, merge_funcattr, is_compatible_func), `i386-gen.c` (gfunc_call,
    gfunc_prolog).
    Problem: the i386 self-host loop with the file manager in the image failed in Kbuild's
    atomic-header check: busybox's `sha1sum` and `sha256sum` segfault in the i386 guest on a CPU
    with SHA-NI (KVM passes the host's `sha_ni`; `-cpu host` since 2026-10-23, so the earlier
    i386 loops ran the C fallback or a TCG CPU): "segfault at 80827e4 ip 08082987 error 7 in
    busybox", the `movups %xmm0,0x4c(%eax)` of `sha1_process_block64_shaNI` with %eax holding a
    code address. busybox declares the assembly `FAST_FUNC` = `__attribute__((regparm(3),
    stdcall))` and the .S reads the context from %eax; tcc kept one calling convention per
    function (`func_call`), so the attribute parsed last won: stdcall, every argument on the
    stack. C callers and C callees agreed with each other, only the hand-written assembly saw
    the difference (md5sum, whose hwaccel is x86-64 only, worked). GCC: registers for the first
    three integer arguments and the callee pops the rest.
    Fix: a FuncAttr bit `func_stdcall` records "the callee pops its stack arguments" apart from
    the register convention; stdcall sets it and leaves a regparm(n) in place (either order;
    regparm(0),stdcall is plain stdcall), gfunc_call skips the caller's `add $n,%esp` and
    gfunc_prolog emits `ret $n` for the stack part when it is set (not for variadic
    functions, which stay cdecl as before), merge_funcattr and is_compatible_func carry it.
    Test: 157 (an asm callee that records eax/edx/ecx and the fourth argument and returns with
    `ret $4`; the caller's %esp compared before and after; both attribute orders and a C callee
    through a function pointer). First attempt crashed the compiler: gfunc_prolog's `sym`
    walks the parameter list and is NULL at the end, the flag is taken before the walk.
    Verification: 157 (plain and -fPIC, as a static i386 binary on the host), `make test` ALL
    TESTS PASSED on the host. Not enough on its own: busybox calls the block function through
    `ctx->process_block`, whose declaration carries FAST_FUNC after the declarator (117).

117. 2026-11-03, COMMITTED (patches/tinycc/bugfixes/0113), `tccgen.c` (type_decl).
    Problem: with 116 in place the rebuilt i386 busybox still crashed at the same instruction.
    `libbb.h` declares `void (*process_block)(struct md5_ctx_t*) FAST_FUNC;`: an attribute after
    the declarator of a pointer to a function, which GCC moves to the function type; tcc left
    it on the variable (it even warned "assignment from incompatible pointer type" when a
    FAST_FUNC function was stored), so the call through the pointer used the default
    convention and the assembly read the context from an %eax that held something else.
    Fix: type_decl copies the convention bits of the trailing attributes (func_call,
    func_stdcall, func_cdecl) into the pointed-to function type when the declared type is a
    pointer to a function. Test: 157 (a structure field like busybox's, called through).
    Verification: 157, `make test` ALL TESTS PASSED on the host. Still not the busybox crash:
    the rebuilt sha1sum failed at the same instruction, since FAST_FUNC was empty under tcc (118).

118. 2026-11-03, COMMITTED (patches/tinycc/compatibility/0114), `tccpp.c` (tcc_predefs), `libtcc.c`
    (-std), `tcc.h` (TCCState.strict_std).
    Problem: the root cause of the busybox crash of 116: platform.h defines FAST_FUNC as
    `regparm(3),stdcall` only under `__GNUC_PREREQ(3,0) && defined(i386)`, the plain `i386`
    that GCC predefines in its GNU modes (also `unix`, `linux`); tcc defined only the reserved
    spellings, so FAST_FUNC was empty, every C function was cdecl, and the SHA-NI assembly,
    assembled under `defined(__GNUC__) && defined(__i386__)` (true: the build adds
    `-D__GNUC__=4`), read the context from %eax. The i386 busybox had been living with this
    mismatch since the start; only a CPU with SHA-NI runs the assembly.
    Fix: a TCCState flag `strict_std`, set by `-std=cXX` and not by `-std=gnuXX` or no `-std`
    (GCC's default is a GNU mode), and tcc_predefs adds `unix` and `linux` (not on PE, Mach-O or
    the BSDs) and `i386` on the i386 target unless it is set. `__STRICT_ANSI__` is not added.
    Test: 157 (`defined(i386) && defined(linux) && defined(unix)`).
    Verification: `i386-tcc -dM -E` shows the three, `-std=c99` none, the x86_64 tcc unix and
    linux; `make test` ALL TESTS PASSED on the host. The rebuilt i386 busybox (FAST_FUNC in
    effect everywhere, so 116 and 117 carry it): sha1sum and sha256sum work in the guest on the
    SHA-NI CPU, and the i386 self-host loop passes (PORT-NOTES).

119. 2026-11-03, COMMITTED (patches/tinycc/compatibility/0115, test 0116), `tccgen.c` (kval,
    krecord, KSnap/kacc, loop_tokens, kscan_labels, block, expr_cond, expr_landor, vstore, gv,
    gen_op, gen_cast, decl), `tccasm.c` (parse_asm_operands), `tccpp.c` (pragma_parse1, next1),
    `tcc.h` (Sym.kst/kval, TokenString.pragma_live, cur_save_str).
    Problem: four kernel patches (0007, 0008, 0014, 0018) existed only because tcc kept a
    call that an optimizing compiler proves dead when the IS_ENABLED() constant reaches the
    condition through a local variable (dma_direct_alloc()'s `set_uncached`, WARN_ON_ONCE()'s
    `__ret_warn_once`) or through the return value of a stub (swiotlb_find_pool(),
    shmem_allowable_huge_orders(), acpi_device_handle() without their subsystems): the callee
    does not exist in the configuration and the link fails. `if (0)` and a stub called in the
    condition itself were already folded (37, 42); `int o = stub(); if (o) f();` was not.
    Fix: constant propagation through local scalars. A local (integer or pointer, not volatile,
    address never taken) whose last store was a plain constant (no symbol address: its Sym, a string literal's or a static local's, may be gone when the variable is read) is known to hold it (Sym kst/kval,
    recorded by vstore, initializers included); a read of it (gv, gen_op, gen_cast, the
    conditions, `__builtin_constant_p`, asm inputs without a memory constraint) is the constant,
    marked VT_NONCONST so that it is no constant expression of the language. Stores are always
    generated. The control flow conservatively: at a join only what both paths agree on stays
    known (snapshots for if/else, ?:, &&, ||; accumulators of the breaks and continues of a
    loop or switch, and of the gotos to a label); the variables a loop may assign are unknown
    throughout it (loop_tokens scans the statement's tokens at the head: `x =`, `x op=`,
    `++`/`--`, `&x`, identifiers in asm, also through parentheses, resolved after a for loop's
    init declared its variable); a label that a later or a computed goto reaches is a loop head
    where everything is unknown (kscan_labels scans the function's gotos first: every function
    body is now compiled from saved tokens, as the static ones were); asm outputs, taking the
    address, and dead code: unknown / not recorded. The switch value is loaded after the body
    and is therefore never taken from a value known then (found by test3: tcc miscompiled
    itself). Found by `make test` too: a #pragma inside a body compiled from saved tokens
    (pack, comment(option)) took effect at save time, a latent bug of the static-function path
    (42): pragma_parse keeps the directive in the saved tokens (TOK_LINEFEED TOK_PRAGMA ...
    TOK_LINEFEED, cur_save_str) and next1 executes it when the body is compiled
    (TokenString.pragma_live; a scan skips it; push_macro, pop_macro and once act at
    preprocessing time); the saver's lookahead after the closing brace must not defer the next
    file-scope pragma; the state is reset per compilation (`tcc -dt` runs many). Not covered: a
    constant through a function parameter (fpu/signal.c, kernel patch 0006; mm/swap_state.c's
    `__swap_cache_alloc(..., order, ...)` with `vma_thp_gfp_mask()` under `if (order)`, so 0012
    stays although shmem.c's caller folds), through a struct member (seqlock's ss_tmp, 0005),
    `c ? 0 : 0`.
    Test: 163 (the dead references that must go, and some 40 cases where the knowledge must be
    dropped, against gcc -O2).
    Verification: `make test` ALL TESTS PASSED on the host (x86_64; the i386 cross compiler
    builds the i386 kernel objects); kernel/dma/direct.o and mm/shmem.o (x86_64),
    kernel/dma/mapping.o, drivers/bluetooth/btintel.o and direct.o (i386), compiled from the
    vanilla sources, have no reference to arch_dma_set_uncached, dma_alloc_from_pool,
    vma_thp_gfp_mask, __swiotlb_*, acpi_has_method; patches 0007, 0008, 0014 and 0018 dropped
    from patches/linux/series (15 kernel patches left); both kernels rebuilt with the new
    compiler on the reduced series (2093 and 2041 tcc invocations, no gcc) and booted:
    `scripts/devices-test.sh` passes its 13 checks on x86_64 and on i386 (the initramfs is the
    one built before, by the previous tcc).

120. 2026-11-04, COMMITTED (patches/tinycc/compatibility/0117, test 0118), `tccgen.c` (inline_call,
    block TOK_RETURN, decl, gen_inline_functions, free_inline_functions, gen_function,
    save_lvalues, kval/krecord/kdurable, KSnap/kacc, kcond, gen_opic, kscan_labels, loop_tokens,
    kkill/kadd2, unary `__builtin_constant_p`), `tccasm.c` (parse_asm_operands, asm_instr),
    `i386-asm.c` (asm_opcode, asm_compute_constraints), `tcc.h` (Sym.ksym/inl, InlineFunc).
    Problem: four kernel patches existed because tcc never inlined: an `"i"` asm operand taken
    from a parameter of an `__always_inline` function is never an immediate in a called function
    (0003: `rip_rel_ptr()`'s `asm("leaq %c1(%%rip), %0" : "=r"(p) : "i"(p))`; 0004:
    `__static_cpu_has()`'s asm goto with `"i"(bit)`, `"i"(1 << (bit & 7))` and
    `"i"(&caps[bit >> 3])`), and a canary called under a condition on a parameter stays
    referenced when the caller's constant does not reach the body (0017: `field_multiplier()`'s
    `__bad_mask()` behind the mask check, in every FIELD_PREP() user; 0012: `vma_thp_gfp_mask()`
    behind `if (order)` in `__swap_cache_alloc()`, whose caller `swap_cache_alloc_folio()` sets
    `order = highest_order(orders)`, a stub returning 0 without THP, and reassigns it in its loop
    with `next_order()`, another; also `__scoped_seqlock_invalid_target()` behind the switch on
    the target of `__scoped_seqlock_next()`, half of 0005).
    Fix: the call of an `__always_inline` function, or of a merely static one given a constant
    argument that its body tests, is compiled in place of a call (inline_call(), from the token
    string of the body that fix 119 keeps for every static or inline function; an
    `__always_inline` function that is neither is kept too, decl()): the arguments, evaluated
    and converted as for the call, initialise locals named as the parameters in a scope of
    their own, so that a constant argument is a known local (fix 119) and folds in the body;
    the body is parsed from its tokens (kscan_labels() first, its own label stack, the pragma
    replay); a `return` stores to a result variable (a kprop local too: a body whose returns
    all give one constant is that constant at the call) and jumps to the end of the body; the
    caller's locals and labels are unlinked from the identifier table around the body and
    relinked after it (only those that are linked: the locals of a statement expression stay
    on local_stack unlinked); funcname, the return type, the switch/loop/kprop state of the
    caller are saved around it; the body's stack space is given back (loc; the frame takes the
    low-water mark, inl_loc_min); the end of a body that falls off its last `return` needs no
    jump. Not inlined: in dead code, under -g or -b, variadic or old-style functions, bodies with
    a static local, recursion (busy), a nesting deeper than 24, a merely static function from
    within another one's inlined body, or longer than 1024 tokens, or whose constant parameter
    appears in no condition (kscan_cond: the parentheses of if/while/switch/for, or next to
    `!`, `?`, `&&`, `||`, `==`, `!=`) -- the first version inlined every static function given a
    constant and grew mm/page_alloc.o's text 2.6 times (`___free_pages()` 50 -> 13 478 bytes).
    What the kernel's bodies then needed: (1) a known local may hold the address of a symbol of
    file scope (Sym.ksym; not a string literal's or a static local's, whose Sym dies with its
    block), so that `rip_rel_ptr(&x)` has its `"i"` operand and `if (!fp)` on a known function
    pointer folds (gen_opic: a non-weak symbol's address compared with 0, kcond); (2) an asm's
    outputs are invalidated after its inputs were read (`"=r"(p) : "i"(p)`); (3) asm goto
    targets are gotos for kprop (kscan_labels, klabel_goto from asm_instr); (4) a loop that
    assigns a variable only the constant it holds at the head, a literal or a call of a function
    that folds to it (`order = next_order(&orders, order)` without THP), keeps it known (struct
    kkill cond; the function must be a call at every mention in the loop); (5) `"I"`, `"N"`, `"M"`
    take only 0-31, 0-255, 0-3 and `"e"` a 32-bit signed value (`"Ir"(65)` of a `bt`, `"er"(1
    << 40)` of `arch_atomic64_or()` are registers; tcc took the immediate), and an instruction
    without a suffix, an immediate and a memory operand (`bt $0, (%rax)`) takes the mode's word
    with GNU as's warning instead of "cannot infer opcode suffix", and `%a` of a symbolic
    operand ("the address") is printed rip-relative on x86_64 as gcc prints it:
    `__static_cpu_has()`'s fallback `testb %[bitnum], %a[cap_byte]` got an absolute
    `boot_cpu_data+0x72`, which runs in arch/x86/boot/startup (position-independent, before
    the kernel is mapped where it was linked) and killed the first x86_64 kernel before any
    output, earlyprintk included; (6) `__builtin_constant_p()`
    of a non-constant makes the stub-fold probe impure (`return __builtin_constant_p(x);` folded
    to 0 for every call, before the inliner could make it 1); (7) a cleanup call's
    save_lvalues() stops at the inlined call's vstack base (it turned the enclosing assignment's
    destination into a temporary: `r = f(7)` left r); (8) `i386-asm.c` asm_opcode: a
    rip-relative operand followed by an immediate (`testb $1, sym(%rip)`) adjusted the
    displacement's bytes in place by the immediate's size, which a RELA relocation's consumer
    (tld, GNU ld) ignores: the addend stayed sym-4 instead of sym-5 and `__static_cpu_has()`'s
    fallback tested the byte after the one meant (`pgtable_l5_enabled()` true on a 4-level
    machine: the second x86_64 kernel died in a page-fault recursion out of
    spurious_kernel_fault()); the adjustment goes into the addend now, as GNU as has it, and
    the bytes stay 0, which tcc's own linker, adding the addend to them, needs.
    Test: 164 (the kernel's four patterns and the seqlock switch as dead references that must
    go, the loop rule, a known function pointer; and the semantics: recursion, labels and gotos,
    returns in loops, nested inlining, struct returns, a parameter assigned or its address
    taken, arguments evaluated once, dead code, `__func__`, cleanup, a caller local or label of
    the body's name, a statement expression's local before and after the call, static locals
    and variadics as calls, asm goto, `__builtin_constant_p`, calls in loop headers, conditions,
    switch, sizeof, an immediate after a rip-relative operand), against gcc -O2; 155's
    `test_bit()` gets the kernel's explicit size, since its inlined `"Ir"(0)` is an immediate
    now.
    Verification: `make test` ALL TESTS PASSED on the host (the i386 cross compiler builds the
    i386 kernel objects); 390 x86_64 and 389 i386 kernel objects (kernel, mm, lib, fs/proc,
    arch/x86/kernel and mm, net/core and wireless, ath9k, HD-audio) recompiled from their .cmd
    lines with the vanilla asm.h, cpufeature.h, bitfield.h and gfp.h ahead: all compile, none
    references __bad_mask, vma_thp_gfp_mask, __scoped_seqlock_invalid_target, __static_cpu_has
    or rip_rel_ptr, usercopy_64.o has no call of stac()/clac() left; their text grows by 15.7 %
    (x86_64) and 14.3 % (i386) in all, the always_inline bodies' share of it (lib/sort.o 2.8x,
    mm/folio.o 2.4x at the top), objects of small inline helpers shrink (alternative.o 45 799 ->
    44 568 bytes); patches 0003, 0004, 0012 and 0017 removed from patches/linux/series (11
    kernel patches left) and both kernels rebuilt from the vanilla headers with the new compiler
    (2091 and 2066 tcc invocations, no gcc; bzImage 7 333 376 bytes on x86_64, 6 778 880 on
    i386) and booted: `scripts/devices-test.sh` passes its 13 checks on x86_64 and on i386 (the
    initramfs is the one built before, by the previous tcc). The first two x86_64 kernels did
    not boot, for (5)'s `%a` and (8)'s addend: both bugs lay in code the kernel never asked of
    tcc before the inliner compiled `__static_cpu_has()`. What still does not fold:
    `__scoped_seqlock_bug()` (0005 stays for it: the state is a struct member across loop
    iterations), 0006 (a constant through a function parameter of a non-static function).

121. 2026-11-04, COMMITTED (patches/tinycc/compatibility/0119, test 0120), `tccgen.c` (gen_opl_divc,
    gen_opl, dead_expr_stmt, block, vstore, vpush_helper_func, kscan_labels, inline_call,
    tccgen_init, tccgen_finish), `i386-gen.c` (gen_opi TOK_UDIVL), `tcc.h` (TOK_UDIVL,
    InlineFunc.sret), `tccpp.c` (end_macros), `include/tccdefs.h` (`__builtin_mul_overflow`).
    Problem: two kernel patches existed because tcc called the libgcc division routines on
    i386: gen_opl() compiled every `long long` division or modulo as a call of __divdi3,
    __moddi3, __udivdi3 or __umoddi3 (unsigned by a power of two excepted, fix 84), while gcc
    strength-reduces every division by a constant, so that a gcc-built 32-bit kernel never
    links them and the kernel has none (0013 provided them as `lib/math/divdi3.c` under
    `CC_IS_TCC`, 0019 made them `asmlinkage` for tcc's stack-argument call). 25 of the i386
    objects (mm, fs, lib, sched, perf, net/core, ath9k, hwsim, ptp, badblocks, HD-audio USB)
    called them, at 115 sites: `loff_t / PAGE_SIZE` and `% PAGE_SIZE` everywhere (filemap,
    shmem, truncate, readahead, iov_iter, buffer, ext4, libfs, datagram, skbuff), `/ 8`,
    `/ 2`, `/ 4`, `/ 1024`, `% 8`, `% 1024` signed (sched.h, events/core, page-writeback,
    hwsim_nan, scarlett2, task_mmu), `/ 10000` (backing-dev's BDI_RATIO_SCALE), `/ 12`, `/ 20`,
    `/ 24` unsigned (mballoc, scatterlist, task_mmu); and 13 sites with no constant divisor
    at all, which gcc never reaches: `check_mul_overflow()` of 64-bit values (kstrtox,
    fs/buffer, sched/fair, ptp_clock: tcc's `__builtin_mul_overflow` detected the overflow
    with a division), `tsf / ieee80211_tu_to_usec(SLOT_TU)` (mac80211_hwsim_nan.c: a static
    inline of one `return 1024 * tu;`, which gcc inlines and folds), and block/badblocks.c's
    `rounddown(s, 1 << bb->shift);` and `roundup(...)` statements whose value is unused (six
    of them; gcc drops the dead computation, the 64-bit modulo by a shift count included).
    Fix: (1) gen_opl_divc(): a division or modulo by a constant power of two is a shift or
    a mask also for a signed dividend, with gcc's bias (`q = (x + ((x >> 63) & (2^k - 1)))
    >> k`, `r = ((x + b) & (2^k - 1)) - b`); on i386 any other divisor of at most 32 bits
    is two `divl` through the new pseudo-op TOK_UDIVL of gen_opi() (edx:eax / r32, the
    quotient in the low and the remainder in the high word of a 64-bit result, like
    TOK_UMULL's product): `q_hi = hi / d`, then `(hi % d : lo) / d`, both with the high word
    below the divisor, so divl cannot fault; a signed division goes through the unsigned one
    of |x| = (x ^ s) - s with s = x >> 63, the quotient negated the same way when x and d
    differ in sign (d's sign is known: s or ~s), the remainder with the sign of x; LLONG_MIN
    works (|x| = 2^63 unsigned). A divisor above 32 bits, or zero, still calls the helper (as
    gcc calls __udivdi3 for a variable divisor; the kernel has no such division: do_div()).
    Other 32-bit targets keep the helper except for the power-of-two case. (2)
    `__builtin_mul_overflow` (tccdefs.h) of 64-bit magnitudes checks the product through its
    32-bit halves: overflow when both high halves are set, when the sum of the cross
    products reaches 2^32, or when adding it shifted to the low product carries; the stored
    value is the wrapped product in every case, as gcc's. (3) inline_call(): a merely static
    function whose body is one `return` statement (kscan_labels() sees `{ return ...; }` with
    one `;`, up to 64 tokens) is inlined when given a constant argument, whatever the body
    does with it (the rule of fix 120 wanted the parameter in a condition): the known
    parameter folds in the expression and the call is a constant. (4) dead_expr_stmt(),
    from block(): an expression statement whose value is unused is dropped when it has no
    effect. Its tokens are read into a string (tok_str_add_tok, as loop_tokens() saves a
    loop body), and a scan refuses what is not a plain expression or a statement
    expression's declaration: assignments other than an initializer, a call (an identifier
    before `(`; the builtins are keywords and pass), `++`/`--`, jumps, asm, control
    statements, labels (a `:` without a `?`), attributes, storage classes; the rest is parsed
    without code at nocode_wanted == fold_probe_level, as fold_probe_expr() probes a stub,
    and anything with an effect met there keeps the statement: a store (vstore(); except to
    a local of the statement itself, below dead_probe_loc, such as `__x` of rounddown()), a
    call (gfunc_call()), a volatile read (gv()); a helper call (vpush_helper_func(), the
    64-bit modulo) is a computation, not an effect, unlike in the stub probe. The locals,
    anonymous types, kprop state (a KSnap), loc and the warnings (silenced during the probe)
    are restored; the string is replayed for the real compilation when the statement stays,
    the `;` through unget_tok(). (5) tccgen_finish() pops the macro stack (end_macros(), new
    in tccpp.c) before the saved bodies are freed: an error inside a function body left the
    body's token string on the stack for preprocess_end() to walk after free (a pre-existing
    hazard, harmless while nothing reused the memory; the probe's string did).
    Test: 165 (unsigned and signed `/` and `%` by 1, 2, 3, 7, 8, 10, 100, 1000, 4096, 10^9,
    2^31, 2^32-1, 2^32-2, 2^32, 2^32+1, 256*10^9, 2^63, 2^64-1, a 64-bit odd number, the
    negatives of the signed ones, LLONG_MIN and LLONG_MAX as divisors; dividends 0, ±1, small
    values, the powers of two around 2^31, 2^32, 2^63, LLONG_MIN/MAX, ULLONG_MAX, `hi == d-1`,
    `hi == d`, `hi == d+1` with several low words, ±d, and 4000 pseudo-random values per divisor
    with full, short-high and short-low words; every result compared with the division by the
    same value in a volatile variable, printed values for the record; the kernel's shapes
    (`loff_t / 4096`, a ratio `/ 10000`, `(bits + 63) / 64`, `(tsf & mask) / 1024`);
    `__builtin_mul_overflow` of u64, s64 and mixed operands on 17 edge pairs and 20000 random
    ones against a dividing reference; a one-return static function given a constant folding
    to a constant (`dead_sret()` must not be referenced), kept as a call with a run-time
    argument or a two-statement body; dead statements with `dead_unused`/`dead_unused64`
    references that must vanish (rounddown/roundup of badblocks' shape, `x + 1;`, `(void)x;`,
    a constant-condition `?:`, a comma expression, `sizeof`, a statement expression, under
    `if`) and statements that must stay (a conditional read, a used rounddown, a call in a
    statement expression's initializer or in `?:`/`||`, `++`, `+=`, an assignment in a
    statement expression, a volatile read, a dead expression plus a call), their effects
    counted. The expected output is gcc -O2's; it passes on x86_64 (where gen_opl() is not
    used) and, built with the project's i386 musl-tcc and run on the x86_64 host, on i386 with
    and without `-mregparm=3`.
    Verification: `make test` ALL TESTS PASSED on the host (145 tests2 cases; cross-test builds
    every target: `do_bounds_check` is behind CONFIG_TCC_BCHECK); the 25 i386 kernel objects
    recompiled from their .cmd lines with the new i386-tcc reference none of the four
    helpers (nm -u); patches 0013 and 0019 removed from patches/linux/series (9 kernel
    patches left) and both kernels rebuilt from the reduced series with the new compiler
    (2063 and 2096 tcc invocations, no gcc; bzImage 6 852 608 bytes on i386,
    7 423 488 on x86_64): the i386 link succeeds without `lib/math/divdi3.c` and no object
    of the tree references the helpers; `scripts/devices-test.sh` passes its 13 checks on
    i386 and on x86_64 (the USB-storage check makes, mounts, writes, remounts and reads a FAT
    filesystem on the i386 guest: the `__find_get_block_slow()` division by PAGE_SIZE that
    found 0019 is now two shifts), and test 165's static i386 binary, fetched into the i386 guest with wget and run there, prints gcc's 69 lines byte for byte (md5sum against the .expect: a userland 64-bit division check on the new kernel too). Lessons: the probe's token string must end
    by itself (a 0), and a probe that stops inside its string (a syntax error: `"12"3;` of
    test 60) leaves the string on the macro stack, so the replay must pop it first or the
    stack gets a cycle; an error longjmp out of the probe leaves its globals set (reset in
    tccgen_init) and the body on the macro stack (hence (5)); gcc's `x / -1` is `-x` while
    tcc's idiv traps on LLONG_MIN / -1 (undefined; the test avoids it).

122. 2026-11-04, COMMITTED (patches/tinycc/features/0121, tests 0123), `i386-asm.c` (asm_vex_prefix,
    disp8_fits and asm_modrm, parse_operand, asm_opcode: the OPC_VEX family of table flags, the
    VEX operand roles and the prefix path; OPT_YMM/OPT_VEC, MAX_OPERANDS 4), `x86_64-asm.h` (the
    AVX, AVX2, BMI1/2 and AVX-512VL entries, DEF_ASM_OP4), `i386-tok.h` (ymm0-15, DEF_ASM_OP4).
    Problem: two kernel patches existed because the assembler had no VEX or EVEX encodings. The
    six AVX files of lib/crypto/x86 (sha256-avx-asm.S, sha256-avx2-asm.S, the AVX half of
    sha1-ssse3-and-avx.S, sha1-avx2-asm.S, polyval-pclmul-avx.S and the AVX-512 function of
    blake2s-core.S; 3128 lines) use 27 mnemonics tcc lacked, by frequency rorx 55, vpxor 46,
    vpaddd 38, vmovdqa 35, vpsrld 16, vpshufb 15, vmovdqu 15, vpslld 10, vpshufd 10, vpclmulqdq
    10, vpsrlq 8, vprord 8, vpalignr 8, vpor 6, vperm2i128 4, vpsrldq 3, vpslldq 3, vzeroupper 2,
    vpternlogd 2, vpmovzxbd 2, vpermi2d 2, vextracti128 2, andn 2, vpaddq, vmovq, vmovd and
    vinsertf128 (plus vmovups behind a macro), with xmm, ymm and general registers, immediates,
    `disp(%reg)`, `(%reg,%reg)`, `disp(%reg,%reg,scale)` and RIP-relative memory operands, and up
    to four operands per instruction where the table had three. Patch 0010 had brought the
    `CONFIG_AS_AVX2`/`AS_AVX512` probes back and left out the two SHA-256 files and the BLAKE2s
    AVX-512 function, 0016 did the same for SHA-1 and POLYVAL with a `CONFIG_AS_AVX`. Measured
    before deciding on EVEX: the vanilla `arch/x86/Kconfig.assembler` of this kernel (7.3) has
    one probe, AS_WRUSS, so a vanilla build assembles the six files and the AVX-512 function
    unconditionally on x86_64: EVEX could not be left out (vprord, vpternlogd and vpermi2d are
    EVEX-only; vpmovzxbd with a ymm destination is VEX, AVX2). The i386 kernel builds none of
    the six, the lib's `CRYPTO_LIB_{SHA1,SHA256,BLAKE2S,GF128HASH}_ARCH` options default to y
    on X86_64 only (the x86 code of lib/crypto is 64-bit), so 32-bit code needs the encoder for
    completeness alone (ymm0-7, no R/X/B/W register extension).
    Fix: (1) a register class for %ymm0-15 (OP_YMM; the tokens follow xmm15 outside the
    8-per-class block, parse_operand() gives them OP_YMM with reg 0-15, ymm8-15 in 64-bit code
    only) and the composite template type OPT_VEC = xmm or ymm, so that one entry serves both
    widths and VEX.L follows the operand given; OPT_COMPOSITE_FIRST no longer takes a value of
    its own (the template field has 5 bits and OPT_VEC is the 32nd type). (2) Four operands:
    MAX_OPERANDS 4, DEF_ASM_OP4 in the three expansions of x86_64-asm.h, the decoded op_type
    array sized with it. (3) Table flags OPC_VEX and OPC_EVEX: the entry's 0x66/0xf3/0xf2 high
    byte becomes the pp field, OPC_0F/OPC_0F38/OPC_0F3A the map, a 64-bit register operand or
    OPC_48 (64-bit mode only: vmovq with %rax, vpinsrq, the BMI forms on %rNN) or OPC_VEXW
    (vpsllvq, vpermq, vpternlogq, ...) the W bit, a ymm operand or OPC_VEXL (vzeroall) the L
    bit; OPC_NDD marks the shift-by-immediate forms (vpsrld $7, src, dst: ModRM.reg is the
    group, VEX.vvvv the destination) and blsr/blsmsk/blsi. (4) The operand roles in AT&T order,
    settled after the match: ModRM.r/m is the template's memory-capable operand (in the
    register form of a load or store too, as the legacy entries have it: vmovdqa %ymm1, %ymm2
    is 6F /r, vextracti128 $1, %ymm1, %xmm2 puts %xmm2 in r/m), else the first register
    operand; ModRM.reg is the last register operand, the destination, unless OPC_NDD; VEX.vvvv
    the register operand left -- the middle one of vpaddd src2, src1, dst, the first one of
    shlx %ecx, src, dst and bzhi, 1111 when there is none. The extension bits R (reg), B (r/m
    or base) and X (index) come from registers 8-15 and are stripped from the fields; asm_rex()
    is not called, gen_size_prefixes() gets no operand size (the 0x67 of a 32-bit address
    register and a segment prefix still come first), and the legacy special cases (imul, int3,
    push/pop of a segment register, the arith and x87 groups, which look at the opcode byte) are
    skipped: the entry's low opcode byte alone follows the prefix. (5) asm_vex_prefix(): the
    2-byte form C5 [R vvvv L pp] when the map is 0F and X, B and W are 0, else C4 [R X B mmmmm]
    [W vvvv L pp]; for OPC_EVEX the 4-byte 62 [R X B R' 0 0 mm] [W vvvv 1 pp] [z L'L b V' aaa]
    with R' = V' = 1 (registers below 16), no masking, broadcast or rounding, L'L = 00 or 01;
    the fields are stored inverted as the manual has them, so 32-bit code with registers 0-7
    gets the bytes GNU as emits (C4/C5 are LES/LDS there unless the next byte's two top bits
    are 11, which the inverted R and X of registers 0-7 give). (6) EVEX memory operands scale
    their 8-bit displacement by the operand width (disp8*N, N = 16 or 32 for the full-vector
    tuple of the four instructions): asm_modrm() takes the short form when the displacement is
    a multiple of N whose quotient fits a byte, through disp8_fits() and the file-scope
    evex_disp8_n that asm_opcode() sets around the call. (7) The table: vzeroupper/vzeroall;
    vmovdqa/u, vmovaps/ups, vmovapd/upd, vmovntdq, vmovntdqa, vmovd, vmovq (F3 7E, D6 and the
    W1 general-register forms), vmovhlps/lhps; vpbroadcastb/w/d/q, vbroadcastss/sd/i128/f128,
    vpmovzx*/vpmovsx*; the packed integer arithmetic, logic, compares, unpacks, packs and
    multiplies of the SSE2 table and the SSSE3/SSE4.1 ones as vp*, vpsrlvd/q, vpsravd,
    vpsllvd/q; the floating-point logic, arithmetic and unpacks; vptest, vpabs*, vpermd/ps; the
    shifts by xmm/m128 and by imm8, vpslldq/vpsrldq; vpshufd/hw/lw, vpermq/pd, vshufps/pd,
    vpalignr, vpblendw/d, vperm2i128/f128, vinserti128/f128, vextracti128/f128; vpclmulqdq and
    vaesenc/enclast/dec/declast in their 128-bit forms only (the 256-bit ones are the VPCLMULQDQ
    and VAES extensions, which a Kconfig `as-instr` probe must keep failing); vpinsrb/w/d/q,
    vpextrb/w/d/q; BMI1/2 andn, blsr, blsmsk, blsi, bzhi, sarx, shlx, shrx, pdep, pext, mulx,
    rorx (32- and 64-bit register forms, no suffixed spellings); EVEX vprord/l, vprorq/l,
    vpternlogd/q, vpermi2d/q, vpermt2d/q. Not covered: opmask registers, zmm, broadcast and
    rounding operands, masking, the EVEX spellings of VEX instructions (vmovdqa32, ...); an
    `as-instr` probe of `vpmovm2b %k1,%zmm5` (upstream's old CONFIG_AS_AVX512 test) is still
    rejected, honestly.
    Test: tests/asmtest.S: about 390 lines of forms (every entry, register and memory operands,
    the xmm8-15/ymm8-15, r8-r15, RIP-relative and EVEX disp8*N cases), assembled by GNU as and
    tcc and compared by `make -C tests asmtest` (a target that is not in `make test`'s list
    upstream, "minor differences with gcc": its diff is the 6 symbol-naming lines it had
    before); the same forms were byte-compared with GNU as from separate files in i386-tcc's
    32-bit code and tcc's 64-bit code (281 + 112 forms: identical, except the RIP-relative
    references to a same-section label, which tcc keeps as relocations with the right addends,
    the documented difference); tests/m16-asm-32.txt (25 snippets) and -64.txt (18) for
    `tests/m16-check.sh asm`: 168, 168, 199, 199 and 126 snippets identical with GNU as in
    .code16gcc, .code16, 32-bit, .code32 and .code64 (the last in i386-tcc: ymm8-15 and the W
    forms in a 32-bit object's 64-bit section).
    Verification: the six files assembled with the kernel's own command line (tcc-kcc replaying
    the saved .cmd, the vanilla sources) and with gcc/gas, each object linked alone with a
    fixed section layout and disassembled: sha256-avx-asm (871 instructions), sha1-ssse3-and-avx
    (2080) and sha1-avx2-asm (1746) are instruction for instruction what GNU as makes
    (mnemonics, registers, immediates, displacements, the RIP-relative targets), .text sizes
    equal; sha256-avx2-asm (1124), blake2s-core (190) and polyval-pclmul-avx (304) differ only
    in the targets of 4, 1 and 3 forward jumps that GNU as relaxes to rel8 and tcc keeps rel32
    (.text 4359/4363, 949/952, 1584/1592 bytes: PORT-NOTES open item 2, not an encoding matter).
    Kernel patches 0010 and 0016 removed from patches/linux/series (6 left) and both kernels
    rebuilt from the vanilla lib/crypto with the new compiler (2057 and 2094 tcc
    invocations, no gcc; bzImage 6 852 608 bytes on i386, 7 431 680 on x86_64); the x86_64
    vmlinux has sha256_transform_avx, sha256_transform_rorx, sha1_transform_avx,
    sha1_transform_avx2, polyval_mul_pclmul_avx, polyval_blocks_pclmul_avx and
    blake2s_compress_avx512 (`nm`); `scripts/devices-test.sh` passes its 13 checks on i386 and on x86_64 (the x86_64 guest runs under KVM with
    the host's CPU, AVX-512 included, so the random driver's BLAKE2s took the AVX-512 function
    during that boot). A runtime check of the AVX paths: an x86_64 test kernel with CONFIG_KUNIT and the
    lib/crypto KUnit tests (sha1, sha256, blake2s, polyval, ghash; built in build/vex-scratch/kt
    from the same .config plus RUNTIME_TESTING_MENU, behind which lib/crypto/tests hides;
    lib/kunit/executor.c was compiled by gcc for that scratch kernel alone, since tcc rejects
    its `""[0] ? "" : NULL` static initializer as not constant -- a separate gap, fix 124 the same day)
    booted three times under KVM with the host's CPU features masked on QEMU's side: `-cpu
    host` (SHA-NI for SHA-1/SHA-256, AVX-512 for BLAKE2s, PCLMUL+AVX for POLYVAL), `host,-sha-ni`
    (sha256_transform_rorx and sha1_transform_avx2, the AVX2/BMI2 files) and
    `host,-sha-ni,-avx2,-bmi2` (sha256_transform_avx and sha1_transform_avx, BLAKE2s on SSSE3):
    every suite passed in every boot (blake2s 12, ghash 13, polyval 14, sha1 10, sha224 10,
    sha256 13 tests: vectors, all lengths up to 4096, incremental updates, buffer overruns,
    overlaps, alignment, interrupt context; 0 failures), so the tcc-assembled AVX, AVX2 and
    AVX-512 code computes the right digests. `make test` ALL
    TESTS PASSED on the host.

123. 2026-11-04, COMMITTED (patches/tinycc/bugfixes/0122, test in 0123), `tccpp.c` (next_nomacro1,
    `case '#'`).
    Problem: sha256-avx2-asm.S, assembled for the first time, stopped with "end of line
    expected" at `leaq K256+0*32(%rip), INP ## reuse INP as scratch reg`. In a .S file a `#`
    away from the start of a line is a GNU as comment, but `##` was lexed as the token-pasting
    operator and the comment became operands. The kernel's other `##` comments sit at the start
    of their lines (a preprocessing line, which the asm mode drops), which is why no earlier
    file met it.
    Fix: in an assembler file (PARSE_FLAG_ASM_FILE) every `#` outside a preprocessing line
    starts a comment, `##` included; a `#define` body is read with the flag cleared (fix 56), so
    its `##` still pastes.
    Test: asmtest.S has `movl %eax, %ebx ## a comment of the "##" kind`; `make test` (the pp
    tests included) passes.
    Verification: sha256-avx2-asm.S assembles and matches GNU as (see 122).

124. 2026-11-04, COMMITTED (patches/tinycc/compatibility/0124, test in features/0125), `tccgen.c`
    (kstrlit, kval, expr_const1, unary `case TOK_STR`).
    Problem: lib/kunit/executor.c sets its filter parameters with
    `PARAM_FROM_CONFIG(CONFIG_KUNIT_DEFAULT_FILTER_GLOB)` = `(config[0] ? config : NULL)` on a
    Kconfig string (`""` or e.g. `"sha*"`): "initializer element is not constant". gcc folds
    the read of a string literal's byte at a constant index; in tcc `""[0]` stayed an lvalue
    (VT_CONST | VT_SYM | VT_LVAL on the literal's anonymous rodata symbol, offset 0), so the
    condition of the `?:` was not constant. The one file of a `CONFIG_KUNIT=y` kernel tcc could
    not compile, found on 2026-11-04 while building the scratch KUnit kernel of fix 122 (gcc
    compiled it there). A direct `static char c = "abc"[1];` had worked by accident: init_putv
    copies an anonymous lvalue's bytes from its section (the compound-literal path).
    Fix: kstrlit(), called first by kval() (fix 119's known-value hook, which every place that
    asks for a value calls: gv, gen_op, gen_cast, the conditions of `?:`/`&&`/`||`, the switch
    value, `__builtin_constant_p`): an lvalue at a constant offset from an anonymous symbol in a
    read-only PROGBITS section, of an integer type of 1, 2, 4 or 8 bytes, inside the symbol's
    size and with no relocation in the object (an address stored in a const compound literal),
    becomes the constant read from the section's bytes, normalized by its type (knorm()). Only
    the value is replaced: the lvalue stays, so `&"abc"[1]` is an address and `"abc"[i]` a load,
    and `sizeof` is untouched. expr_const1() calls kval() too, so `case "abc"[1]:`, an
    enumerator, an array size and `_Static_assert` fold as well (gcc rejects those four and a
    wide `L"abc"[1]`; tcc folds them alike), and a string literal in an evaluated constant
    expression (CONST_WANTED and not under sizeof) has its bytes emitted, which NODATA_WANTED
    had kept out, since a constant index may pick one of them (the constant switch's case scan
    of fix 119 included). An index past the literal (`"abc"[5]`) is not folded, as gcc does not
    fold it; as a direct static initializer it still takes init_putv's copy path as before
    (PORT-NOTES open item 4).
    Test: tests/tests2/166_str_index.c: the kernel's construct, `""[0]` and `"abc"[2]` through
    every operator and a cast in static initializers and in `?:`, `&`, sizeof, a run-time index,
    case labels (also in a switch on a constant and in dead code), an enumerator, an array size,
    `_Static_assert`, a wide string (the forms gcc rejects under `__TINYC__`, with gcc's value for
    the expected output). Fails on e23dabe+123p with the kernel's message; `make test` ALL TESTS
    PASSED (host, also under `-b`); the output equals gcc's at -O0 and -O2.
    Verification: the scratch KUnit kernel of fix 122 (build/vex-scratch/kunit-kernel.sh) with
    its gcc-built executor.o removed: tcc compiles lib/kunit/executor.c, 0 gcc invocations, and
    the three boots of kunit-boot.sh (`-cpu host`, `host,-sha-ni`, `host,-sha-ni,-avx2,-bmi2`)
    pass every lib/crypto suite (blake2s 12, ghash 13, polyval 14, sha1 10, sha224 10, sha256 13 passed, 0 failed, the benchmarks skipped, in each boot; the scratch kernel was rebuilt in full by the +125p tcc, 2115 tcc and 0 gcc invocations. The saved kunit-kernel.sh lacked `CONFIG_RUNTIME_TESTING_MENU=y`, behind which the lib/crypto tests hide, so its first run here built a kernel without them that printed the KTAP header and no suite; the script sets it now). Both kernels rebuilt with the new tcc (2057 i386 and 2094 x86_64 tcc invocations, 0 gcc; bzImage 6 852 608 and 7 431 680 bytes, both unchanged),
    `scripts/devices-test.sh` passes its 13 checks on both. The test also passes as a static i386 binary built by build/i386/musl-tcc.

125. 2026-11-04, COMMITTED (patches/tinycc/features/0126 the type and its code generation, 0127
    the native 64x64->128 multiply, test in features/0128), `tcc.h`, `tccgen.c`, `x86_64-gen.c`,
    `tccpp.c`, `tcctok.h`, `tccasm.c`, `include/tccdefs.h`, `lib/libtcc1.c` (about 540 lines).
    Problem: tcc had no `__int128`. `include/uapi/linux/types.h` defines `__s128`/`__u128` only
    under `__SIZEOF_INT128__`, and without them `arch/x86/include/asm/cmpxchg_64.h` (the
    `union __u128_halves` and the `arch_cmpxchg128*()` helpers) and `mm/slab.h` (`typedef u128
    freelist_full_t`) do not compile: kernel patches 0001 and 0002 wrapped the first in
    `#ifdef __SIZEOF_INT128__` and gave the second a two-word structure. With the macro defined
    `init/Kconfig`'s probe (`cc-option -m64 -D__SIZEOF_INT128__=0` under -Werror, which must
    fail: tcc's "redefined" warning becomes an error, checked) turns on `CC_HAS_INT128` and so
    `ARCH_SUPPORTS_INT128`, and the kernel also compiles `include/linux/math64.h`'s
    `mul_u64_u64_shr()`/`mul_u64_u32_shr()` and `include/vdso/math64.h`'s
    `mul_u64_u32_add_u64_shr()` (`(u64)(((unsigned __int128)a * mul) >> shift)`),
    kernel/sched/fair.c's `avg >= (__int128)key * load`, lib/crypto/gf128hash.c's `clmul64()`
    (`a0 * (u128)b0`, xor, `>> 64`), and the SLUB freelist's `try_cmpxchg128` with a real
    `u128` (loads, stores, `==`, the union halves into `cmpxchg16b`).  No 128-bit division or
    modulo anywhere in the kernel, no conversion to or from floating point, no variable shift.
    Fix: `VT_QLONG` (13), until now only the ABI class of a 16-byte integer structure, is the
    type on x86-64 SysV (`TCC_HAS_INT128` in tcc.h; the Win64 ABI passes 16-byte values by
    reference, so PE, i386 and the other targets are untouched and say "'__int128' is not
    supported on this target"): `__int128`/`unsigned __int128` parse (TOK_INT128; `__int128_t`
    and `__uint128_t`, until now a 16-byte structure in tccdefs.h, are typedefs of it there),
    size and alignment 16, an integer for is_integer_btype(), ranked above long long by the
    usual arithmetic conversions, `__SIZEOF_INT128__ 16` predefined (tccpp.c; `tccdefs.h`'s
    column-1 conditional must use the platform macros `__x86_64__`/`_WIN32`, which c2str maps to
    the target macros at tcc's own build time -- `__SIZEOF_INT128__` there was gcc's, and the
    i386 cross compiler then rejected its own predefs).  A value lives in two registers (r, r2)
    like a long long on the 32-bit targets: the two-word machinery of tccgen.c, until now under
    `PTR_SIZE == 4` (lexpand(), lbuild(), gv_dup(), gen_opl() -- renamed gen_opw()), is
    parametrised on the word type and width (VT_WORD2/VT_WORD1/WORD1_BITS: long long in two
    ints, or __int128 in two long longs; TCC_TWO_WORDS), so + - * & | ^, the comparisons and
    the shifts by a constant come out of the same code; a shift by a variable is inline
    (gen_shift128(): shld/shrd and a test of bit 6 of the count, the counterpart of fix 83's
    gen_shift64() on i386; the kernel has no `__ashlti3`), / and % call `__divti3`, `__modti3`,
    `__udivti3`, `__umodti3`, written for libtcc1 in 64-bit arithmetic on a two-word structure
    (the same registers as `unsigned __int128` under the ABI; the kernel never needs them).  A
    constant whose high word x86-64 loads with `xor` would clear the carry between the halves of
    + and -: gen_opw() loads a constant first operand before the low-word operation (found by
    `-x`: 0 - x had the borrow lost).  gen_cast(): widening puts zero or the sign of the 64-bit
    value into the high register (narrower sources are widened to 64 bits first, pointers are
    zero-extended), narrowing keeps the low word (an lvalue is simply re-read as its low bytes);
    constants stay 64-bit: an `__int128` constant is its sign-extended low word, fold_int128()
    folds only what that representation holds exactly (an overflowing + - * <<, a logical shift
    of a negative word, an unsigned division of a value above 2^63 are computed at run time),
    an unsigned 64-bit constant at or above 2^63 cast to `__int128` is materialised in
    registers and refused in a static initializer (`(u128)1 << 64` as an initializer is
    "not constant", as before for anything not folded).  The backend treats a `VT_QLONG` word as
    64 bits (is64_type(): the spill of the second word of a 16-byte value had been a 32-bit
    store), classifies the type as INTEGER (two registers; when they run out, both words are
    pushed, 16-byte aligned), and gen_opi() has TOK_UMULL (`mul`) and the new TOK_SMULL
    (one-operand `imul`) for a 64x64->128 product in %rdx:%rax.  The native multiply (patch
    0127): gen_cast() marks a value it widened with VT_EXT128 in `r` (1: the high register is
    zero, 2: it is the sign of the low one), gv() clears the mark when it reloads the value and
    save_reg_upstack() keeps it when it spills both words (RC_INT has three registers on
    x86-64, so one operand of a 128-bit multiply is spilled while the other is widened);
    gen_opw('*') with two marked (or constant) operands multiplies the two low words with one
    mul or imul instead of the low product plus two cross products: the kernel's
    `mul_u64_u64_shr()`, `(u128)a * ua`, `(s128)key * load` and gf128hash's `a0 * (u128)b0`
    are one multiply each (checked with objdump).  A switch on an `__int128` compares the
    case values widened like the switch value (gcase() had pushed them as int).  Refused with
    a message rather than miscompiled: conversions to and from floating point ("unsupported"),
    an asm operand of 128 bits in a register (a memory constraint, the kernel's `"+m" (*ptr)`,
    is fine; the kernel passes the 64-bit halves), bitfields and 16-byte atomic builtins (the
    existing checks); kprop does not track `__int128` locals.
    Test: tests/tests2/167_int128.c (expected output from gcc -O0, the same at -O2): layout and
    alignment, `_Generic`, constants including those the 64-bit representation cannot fold,
    conversions from and to every integer width and sign, the operators with constant and
    variable shift counts (0, 7, 64, 70, 127), signed and unsigned division through the
    helpers, comparisons, `?:`, compound assignments and ++/--, structs, unions, arrays,
    pointers, globals with initializers, calls with 0 to 7 preceding integer arguments
    (registers and stack), mixed with double/float/long double arguments, recursion, the
    kernel's mul_u64_u64_shr / mul_u64_u32_add_u64_shr / entity_before / cmpxchg128-union /
    gf128hash idioms, a switch, and 2000 pseudo-random 64x64 products and shifts against a
    32-bit-limb reference; passes also under `-b`.  Skipped by tests2/Makefile where the type
    does not exist.  `make test` ALL TESTS PASSED (host, including the cross-test of every
    target compiled by `tcc -run tcc.c`).
    Verification: kernel patches 0001 and 0002 deleted (`scripts/patch.sh --reset linux`, 4 left:
    0005, 0006, 0009, 0011, none a tcc matter); the x86_64 `.config` now has
    `CONFIG_CC_HAS_INT128=y` and `CONFIG_ARCH_SUPPORTS_INT128=y` (the probe compiled by tcc), so
    the vanilla cmpxchg_64.h, slab.h, math64.h, fair.c and gf128hash.c paths with `__int128`
    are the ones built: 2094 tcc and 0 gcc invocations on x86_64, 2057 on i386 (no
    `__int128` there: the probe fails and CC_HAS_INT128 stays off); bzImage 7 431 680 and
    6 852 608 bytes (were 7 431 680 and 6 852 608); `nm -u vmlinux`: no `__divti3`,
    `__multi3` or `__udivti3`; `scripts/devices-test.sh` passes its 13 checks on both (run.sh
    boots with `-cpu host` under KVM, whose cx16 makes `system_has_cmpxchg128()` true, so SLUB's
    128-bit freelist cmpxchg and the scheduler's and timekeeping's 128-bit multiplies are live
    in that boot); a scratch x86_64 kernel with CONFIG_KUNIT and the lib/crypto tests (build/int128-scratch/kunit-kernel.sh, a copy of the fix-122 harness; 1888 tcc and 0 gcc invocations, CC_HAS_INT128=y) booted four times, with `-cpu host`, `host,-sha-ni`, `host,-sha-ni,-avx2,-bmi2` and `host,-pclmulqdq` -- the last one takes the generic gf128hash.c, whose `clmul64()` is the `__int128` code -- passes every suite in every boot: blake2s 12, ghash 13, polyval 14, sha1 10, sha224 10, sha256 13 passed, 0 failed (the benchmarks skipped).

126. 2026-11-04, COMMITTED (patches/tinycc/compatibility/0129, test 0131), `tccgen.c` (block(),
    the `if` statement). Problem: constant propagation through locals (fix 119) took the state
    after an `if` with a constant condition from whatever the branches left, as if the dead
    branch could not run. A label inside it makes its end reachable, from a goto or from an
    asm goto that names it, and at the label's definition the state is that of the gotos
    (klabel_def()); what the branch then assigned replaced the state of the path the
    condition had selected instead of joining it. The kernel's `get_user_inline()`
    (include/linux/uaccess.h) ends with `if (0) { efault: _ret = -EFAULT; }` after the asm
    goto of `unsafe_get_user()`, so `futex_get_value_locked()` (kernel/futex/futex.h) came
    out as `return -EFAULT` for every successful read (the disassembly ends in `mov
    $0xfffffff2,%eax` after the pagefault guard's destructor): `futex_wait_setup()` saw the
    fault, re-read the word with `get_user()`, which succeeded, and retried forever without
    checking signals, so `pthread_join()` never returned and SIGKILL did not end the process.
    Found on 2026-11-04 by the self-hosting test suite run (`./run.sh --selfhost
    --auto=test`): tests2/124_atomic_counter hung inside the guest for 54 minutes, while the
    same test passes on the host under every generation of the compiler (the libc there is
    glibc, the kernel the host's); a 16-thread `pthread_create`/`pthread_join` program compiled
    on the host hung the guest the same way, with one CPU too, and QEMU's monitor sampled the
    stuck CPU in futex_wait_setup / __futex_hash / futex_get_value_locked. The kernel built by
    the 125-patch compiler (before fix 125) hangs the same way: the regression is fix 119's,
    not the `__int128` work. Fix: the `if` snapshots the state before the body for a constant
    condition too and merges or restores it as for an unknown one; only a true condition
    without an else keeps the body's state alone (the else of a true condition, and the body
    of a false one, start dead and matter only through their labels). Reproducer: `int r = 0;
    if (f) goto l; if (0) { l: r = -14; } return r;` returned -14 for f == 0. Verification:
    tests2/168_if0_label (forward goto, with else, the else dead, nested, a return under the
    label, the get_user_inline() shape as a statement expression with a local label and an asm
    goto; expected output from gcc -O0, the same at -O2); `make test` ALL TESTS PASSED;
    kernel/futex/waitwake.o recompiled: futex_get_value_locked() returns `_ret` (kept across
    the destructor call); the guest test suite and the thread programs, see 127.
127. 2026-11-04, COMMITTED (patches/tinycc/bugfixes/0130, test 0131), `tccgen.c` (save_lvalues(),
    expr_eq()). Problem (upstream tcc has it too): save_lvalues(), run before a cleanup call so
    that the cleanup function cannot change an operand already on the value stack, copied
    every symbol lvalue into a temporary, including the destination of the assignment being
    parsed, which expr_eq() keeps on the stack while it parses the right-hand side. A statement
    expression there that declares a `__attribute__((cleanup))` variable, or a `for` loop with
    one, ends its scope with the call, and the store that followed went to the copy: `r = ({
    int *q __cleanup(f) = p; 5; })` left r unchanged (a struct member, a global and a
    compound assignment the same). The kernel's `get_user_inline()` is such a statement
    expression (`scoped_user_read_access()` is a `for` loop with a `__cleanup` pointer), so
    `x = get_user_inline(...)` would never assign x; the kernel's uses are `return
    get_user_inline()` and `if (get_user_inline())`, which were fine, but the shape is one
    line away in every user of the scoped accessors. Fix: expr_eq() records the destinations of
    the assignments in progress (plain and compound; the duplicate a compound assignment
    reads may still be copied) in a stack of value-stack slots and save_lvalues() skips them;
    the stack is reset with the other per-compilation state after an error. Verification:
    tests2/169_cleanup_assign (plain, compound, a struct member, a global, chained, a `for`
    with the cleanup variable, and the return, condition, operand and argument uses; expected
    output from gcc -O0, the same at -O2); `make test` ALL TESTS PASSED (149 tests2 cases);
    with both fixes the x86_64 system was rebuilt from scratch (every component by the
    131-patch compiler), and inside the guest tests2/124_atomic_counter and the whole suite
    pass again (`./run.sh --selfhost --auto=test`: see the self-hosting notes for the run).
    Two existing tests had to be made deterministic for the guests (the first suite run there
    since 2026-10-23; patch 0131): 164_inline_call printed two label addresses with `%p`, one of
    them null (glibc writes `(nil)`, musl `0`); and 161_gnu_extensions2 checked `(long)&e % 16`
    on an `aligned(16)` local, which the i386 backend does not guarantee (it never realigns the
    stack; locals are placed at word alignment in the frame), so the value depended on the
    caller's frame: 14 under the shipped compiler's `-run`, 13 under the guest-built one's,
    with a byte-identical test object. The aligned variable is a static one now, whose address
    the data section's alignment makes deterministic (the attribute on a non-first declarator,
    fix 108's subject, is still what is tested).

C3. 2026-10-26, configuration, `kernels/linux/drivers.config`: `CONFIG_CFG80211_CERTIFICATION_ONUS=y`
    and `# CONFIG_CFG80211_REQUIRE_SIGNED_REGDB is not set`. The signature check of the
    regulatory database (whose firmware file is not in the image anyway) selects
    SYSTEM_DATA_VERIFICATION -> X.509, RSA, ASN.1 and the OID registry, whose table
    `lib/oid_registry_data.c` is generated by the Perl script `lib/build_OID_registry`: the
    first host check of the self-hosting tree (`scripts/selfhost-test.sh host`) stopped on it
    and on `crypto/rsapubkey.asn1.c` (the guest has no Perl; the .asn1 sources were not in
    the pruned tree). Without the check neither is built. The option has a prompt only under
    CERTIFICATION_ONUS (EXPERT), hence the first line.

C4. 2026-10-27, configuration, `kernels/linux/minimal.config`: `CONFIG_POSIX_TIMERS=y`. tinyconfig
    leaves the POSIX clocks and timers out, so `alarm()`, `setitimer()` and the `timer_*` system
    calls returned ENOSYS on both architectures; a program that arms an alarm and sleeps in
    `pause()` waited forever (seen while checking fix 114 with a SIGALRM handler). Not a tcc
    matter; the shell, udhcpc and ping worked because they wait in select/poll.
C5. 2026-10-28, build recipe (not a patch), `scripts/build.sh` step `musl`: the i386 musl lacked
    `compat/time32`. The step overrides musl's SRC_DIRS to leave `src/complex` out (tcc has no
    `_Complex`) and listed `src/* src/malloc/<dir> crt ldso` only; musl's own list ends with
    `$(COMPAT_SRC_DIRS)`, which `arch/i386/arch.mak` sets to `compat/time32`: the 64 functions
    under their pre-time64 names (`select`, `time`, `gettimeofday`, `stat`, `nanosleep`, ...).
    A program that includes the headers is redirected to the `__*_time64` names (`__REDIR`), so
    busybox, tcc, make, ncurses and nnn linked; links' autoconf test `char select(); select();`
    declares the function without a header, linked against the plain name and failed
    ("unresolved reference to 'select'", "configure: error: select function not present").
    Fix: the step reads COMPAT_SRC_DIRS from `arch/<ARCH>/arch.mak` (none on x86_64) and
    rebuilds libc.a when the installed archive has no `select_time32.o`. Verification: the
    i386 libc.a gains the 64 objects (`nm`: `T select`, `T time`, `T gettimeofday`), the i386
    guest tcc tree is relinked from it, links configures and builds for i386 (1 599 455 bytes)
    and dumps the host's page in the i386 guest; x86_64 unchanged (no arch.mak, step skipped).
C6. 2026-10-28, COMMITTED (patches/tinyx/upstreamable/0001), TinyX `Xext/sync.c`, `mi/miinitext.c`,
    `mi/miscrinit.c`, `dix/main.c`, `os/WaitFor.c`, `Xext/dpms.c`, `Xext/saver.c`: the server
    included four client-library headers, `<X11/extensions/sync.h>`, `XShm.h` and `dpms.h`
    (libXext) and `XTest.h` (libXtst), for server-side macros and extension names that
    xorgproto provides itself (`syncproto.h`, which is all `sync.h` included under
    `_SYNC_SERVER`; `shmproto.h`; `dpmsconst.h`; `xtestconst.h`). Not a tcc matter: the
    build (`userland/tinyx/Makefile`, against xorgproto 2025.1 alone, no libXext or libXtst)
    stopped on the missing headers. Verification: all 184 objects compile, Xfbdev runs.
C7. 2026-10-28, COMMITTED (patches/libXfont/upstreamable/0001), libXfont `src/stubs/stubs.h`:
    the stubs (`serverGeneration`, `ErrorF`, the font client hooks) are weak only under
    `__ELF__ && __GNUC__ >= 3`; tcc defines neither macro but supports
    `__attribute__((weak))`, so the static link of Xfbdev against libXfont.a failed with
    "link symbol 'serverGeneration' defined twice" (tcc's linker pulls the stub member and
    sees two strong definitions). `|| defined(__TINYC__)` on that condition. Verification:
    `nm libXfont.a` shows `W register_fpe_functions` etc., the server links and its own
    `serverGeneration` is used (the display comes up).
    Everything else of the graphical mode (zlib, libpng, xorgproto, xtrans, libXau, libXdmcp,
    xcb-proto, libxcb, libX11: 1356 build steps, libfontenc, TinyX's 184 files, links with
    graphics) compiles with tcc unpatched; no tcc fix was needed.
C8. 2026-10-28, configuration, `kernels/linux/minimal.config`: `CONFIG_MULTIUSER=y`. tinyconfig
    leaves users, groups and capabilities out: every process is UID 0 and `setuid()` fails
    with EPERM, so `login -f user` and `su` could not switch identity. Needed for the
    unprivileged default shell (`user`, UID 1000) and the setuid-root busybox (su, login) and
    Xfbdev. Not a tcc matter. Verification: `id` on the console prints uid=1000(user), `su`
    gives uid=0, the setuid X server starts from the user's startx.
C9. 2026-10-28, COMMITTED (patches/xdm/upstreamable/0001), xdm `xdm/session.c`: xdm loads its
    greeter, libXdmGreet.so, with dlopen when a session starts; a static musl program has no
    dynamic loading, so the login manager could never show its greeter. Under
    GREET_USER_STATIC (a switch older xdm releases had) ManageSession calls GreetUser()
    directly and skips dlopen/dlsym/dlclose; `scripts/build.sh xdm` compiles with it and
    links xdm itself from make's objects plus the greeter's archive, since the Makefile's
    own link line carries --export-dynamic for the dlopen (tcc rejects it; make -k). Not a
    tcc matter. libICE, libSM, libXext, libXt, libXmu, libXpm (gettext off: its catalogs want
    xgettext) and libXaw compile with tcc unpatched. Verification: the greeter appears on the
    TinyX server, a wrong password is refused, ada's password opens the links session, q
    brings the greeter back.
C10. 2026-10-28, build recipe (not a patch), `userland/tinyx/Makefile`: `-DHAVE_CONFIG_H`. On
    x86_64 every key typed into the X server came out as another character (the greeter and
    links alike; the text console was right). The kdrive sources (kdrive/src/kdrive.c,
    kmode.c, kshadow.c, fbdev/fbinit.c) include kdrive-config.h under HAVE_CONFIG_H, the
    macro automake defines for every compile, while the dix and os sources use
    HAVE_DIX_CONFIG_H; the Makefile defined only the latter two, so those kdrive files were
    compiled without _XSERVER64: their KeySym and XID were 8 bytes against the 4 of the rest
    of the server, and the keymap rows were written with twice the stride they were read with
    (XGetKeyboardMapping showed kernel key k at X keycode 8 + 2k: 12 = '1', 40 = 'q', 38 = Tab).
    i386 never noticed (both sizes are 4). Not a tcc matter. Verification: the dumped
    mapping has Escape at 9 and '1' at 10, the greeter takes `ada` and `lovelace`, the links
    session opens on x86_64.
C11. 2026-10-29, COMMITTED (patches/jwm/upstreamable/0001), JWM `src/font.c`: since JWM 2.4
    the Xft fonts are drawn through Pango only; without Pango (glib and HarfBuzz are out of
    reach for tcc: meson, C++) `USE_XFT` allocated Xft colors and nothing else, every
    `<Font>` such as `Sans-11` warned "could not load font" and the tray, menus and titles
    came up in the core `fixed` font. The patch restores the direct Xft text path of JWM 2.3
    as a third variant next to the Pango and the core-font ones: XftFonts opened by XLFD or
    fontconfig name, measured with XftTextExtentsUtf8, drawn with XftDrawStringUtf8 clipped
    to the width. Not a tcc matter. Verification: a diagnostic client (XftFontOpenName) had
    shown Xft itself working on TinyX (RENDER present, 75 dpi, DejaVu Sans matched); with
    the patch the tray, task list, menu and title bars render in antialiased DejaVu Sans
    (QMP screendump), no font warning on the console.
C12. 2026-10-29, COMMITTED (patches/jwm/upstreamable/0002), JWM `src/jwm.h`: JLIKELY/JUNLIKELY
    use `__builtin_expect` under `__GNUC__` only and `#warning` otherwise; tcc defines
    `__TINYC__` and has the builtin. 48 warnings per build gone. Cosmetic.
C13. 2026-10-29, build recipe (not a patch), `userland/fontconfig/gperf.sh`: fontconfig
    generates `src/fcobjshash.h` with gperf during the build (the release tarball ships only
    the `.gperf.h` source) and the host has no gperf; the stand-in emits a table and a linear
    search behind gperf's two static functions (`FcObjectTypeHash`, `FcObjectTypeLookup`),
    passed as `GPERF=` to make. Verification: `fc-match Sans-11` -> `DejaVuSans.ttf "DejaVu
    Sans" "Book"` with the static fc-match on the host (FONTCONFIG_FILE on the staging tree)
    and in the guest; `fc-list` lists the three faces.
C14. 2026-10-29, configuration, `run.sh` and `boot/mkiso.sh`: `rootfstype=ramfs` on every kernel
    command line. With CONFIG_TMPFS the initramfs is unpacked into a tmpfs sized at half of
    the memory present at that early moment, 33 288 kB on a 128 MB machine; the image grew
    from 24 to 33 MB with the window manager and the unpacking stopped short of its last
    entries without a message on the console: `/usr/bin/links` (last in `stage_lists`) was
    missing, `stat -f /` showed 0 free blocks, wget and fontconfig's cache failed with
    ENOSPC. ramfs has no size cap. Not a tcc matter. Verification: `/proc/mounts` shows
    `rootfs / rootfs rw`, links is present and runs, the cache is written; the ISO's
    default entry boots with the parameter (`/proc/cmdline`).
C15. 2026-10-30, build recipe (not a patch), `scripts/build.sh` step `mlterm`: mlterm's
    `main/Makefile.in` links with `-L/usr/local/lib -R/usr/local/lib` (and compiles with
    `-I/usr/local/include`), a host path the guest has no use for; libtool rewrites `-R DIR`
    into `-rpath DIR` on the final link line, an option tcc does not have ("tcc: error:
    invalid option -- '-rpath'"; tcc takes `-Wl,-rpath=`), so the link of `main/mlterm`
    failed after every object had compiled. The step deletes the three flags from the
    generated `main/Makefile` after configure. Everything else in mlterm 3.9.5 (baselib,
    encodefilter with its tables, vtemu, uitoolkit with the xcore and Xft type engines,
    main, mlclient) compiles and links with tcc unpatched, 13 s on x86_64.
C16. 2026-10-30, configuration, `kernels/linux/minimal.config` and `userland/busybox-init.c`:
    `CONFIG_UNIX98_PTYS=y` (the trim had it off: no program needed a pseudo terminal until
    the terminal emulator) and `/init` mounts devpts on `/dev/pts` (`mode=620,ptmxmode=666`)
    after devtmpfs; without them mlterm's `posix_openpt` has no `/dev/ptmx` and the slave
    no `/dev/pts/N`. Not a tcc matter. Verification: `mount` in the guest shows devpts, a
    shell inside mlterm reports `/dev/pts/0`.

The asm opcodes (patch 0101, `x86_64-asm.h`, byte-compared with GNU as): `aesenc`,
`aesenclast`, `aesdec`, `aesdeclast`, `aesimc`, `aeskeygenassist`, `pclmulqdq` and SSE4.1's
`movntdqa`, for `lib/crypto/x86/aes-aesni.S`, `ghash-pclmul.S` and `drivers/gpu/drm/drm_cache.c`.

Kernel-side changes for the drivers build:
K17. 2026-10-26, COMMITTED (upstreamable), `arch/x86/Kconfig.assembler` (CONFIG_AS_AVX),
    `lib/crypto/Makefile`, `lib/crypto/x86/sha1-ssse3-and-avx.S`, `sha1.h`, `gf128hash.h`: the AVX
    half of the SHA-1 file, the AVX2 SHA-1 file and the AVX POLYVAL file (VEX encodings, which
    tcc's assembler does not have: `vmovdqu`, `vpclmulqdq`, `vzeroupper`, ...) are built only
    when the AS_AVX / AS_AVX2 probes pass, as K11 (patch 0010) does for SHA-256 and BLAKE2s;
    the glue dispatches to SSSE3, SHA-NI and PCLMULQDQ code, or the generic POLYVAL.
    DROPPED 2026-11-04 with tcc fix 122, as K11.
K18. 2026-10-26, COMMITTED (workaround), `include/linux/bitfield.h`: under `__TINYC__` the
    `__bad_mask()` canary is an empty static inline (as seqlock.h's canaries, K5). tcc does not
    inline `field_multiplier()`, so the call stayed in every FIELD_PREP/FIELD_GET and
    `u32_encode_bits()` user: 25 undefined references (cfg80211, mac80211, ath9k, HD-audio).
    The compile-time mask check stays with the other compilers.
K19. 2026-10-26, COMMITTED (upstreamable), `include/acpi/acpi_bus.h`: an `acpi_has_method()`
    stub for !CONFIG_ACPI. `btintel_set_dsm_reset_method()` calls it after an early return on
    `ACPI_HANDLE() == NULL`, which it always is without ACPI; gcc removes the dead call, tcc
    keeps the undefined reference.
C2. 2026-10-26, configuration: `CONFIG_SND_OSSEMUL=y` is needed for `SND_PCM_OSS`/`SND_MIXER_OSS`
    (the first merge reported them NOT APPLIED); `CONFIG_WLAN_VENDOR_VIRTUAL` does not exist
    (mac80211_hwsim needs only MAC80211). cfg80211 reports "failed to load regulatory.db" at
    boot (no firmware files in the image) and uses the world regulatory domain.


128. 2026-11-06, COMMITTED (patches/tinycc/features/0134, test 0135), `i386-gen.c` (relax_function(),
    rj_add(), gen_relax_map(), load_imm(), gen_cmp_mem(), gen_reg_args(), push_arg(), gfunc_prolog(),
    gfunc_epilog(), gjmp(), gjmp_cond(), gjmp_append(), gen_opi()), `tccgen.c` (reg_in_use(), gen_opw(),
    gen_op(), label_pop(), func_asm_seen), `tccdbg.c` (line and scope addresses through gen_relax_map()),
    `tcc.h`. The i386 code-size pass for kernel patch 0011 (K12), written on 2026-11-04/05 and left
    uncommitted in src/tinycc until this evening, when the investigation of 0011 found its two bugs.
    What it does: every jump with a target inside the function (gjmp, gjmp_cond, gjmp_addr) and the
    prologue's `sub $frame,%esp` are recorded in rjumps[]; at gfunc_epilog(), relax_function() computes
    the fixed point of "fits rel8 once the jumps before it shrank", moves the code, writes the short
    forms (the sub shortened to imm8 or removed), and patches the text relocations' offsets and the
    symbols inside the function; tccdbg maps its addresses through gen_relax_map(). A zero is loaded
    with `xor r,r` (gen_opw() loads a constant high word first on every target, the xor clears the
    carry), a comparison with 0 is `test r,r`, a byte/short/int/pointer lvalue compared with a constant
    is compared in memory at its own width (gen_cmp_mem(); signed conditions become unsigned for a
    zero-extended operand), and the register arguments of a regparm call are loaded and permuted with
    xchg/mov (gen_reg_args()) instead of pushed and popped. Not done with inline asm or bounds checking.
    Bug 1 (found 2026-11-06): rj_reset() copied func_asm_seen into relax_off at the prologue, before
    the body was parsed, so every function with inline asm was relaxed and the values the assembler
    folds into other sections (`.long 1b - .`, `.long 1b`: jump labels, alternatives, exception tables)
    went stale: the i386 kernel built by that compiler did not boot (PORT-NOTES, 2026-11-06). Fix:
    relax_function() tests func_asm_seen itself, at the epilogue. Bug 2: label_pop() defines the ELF
    symbols of the function's labels after gfunc_epilog() with their pre-relaxation positions, so a
    `static void *tbl[] = { &&l0, ... }` (R_386_32 against the label symbols) jumped into the old
    layout: 171_codesize's computed() gave 28 instead of 21 for x=1 as a static i386 binary (the
    x86_64 run of the test had passed: no relaxation there). Fix: label_pop() and the early
    definition in unary() map the position through gen_relax_map() (identity on other targets, and
    inside a body: rj_reset() clears relax_saved at the prologue). Sizes of the real-mode setup with
    the vanilla video files (build/size-scratch/measure.sh, the kernel's flags, `_end` from
    setup.elf; the limit is setup.ld's `_end <= 0x8000`, .bss included, not setup.bin's size): gcc -Os
    15 100 B / _end 0x4e80; the 133-patch tcc 34 521 / 0x9a70; this pass 28 953 / 0x84b0 -- 1 200 bytes
    over, 352 of them the price of leaving the asm functions alone (28 601 / 0x8350 with bug 1). The
    gap left is tcc's stack-resident locals: 710 loads and 589 stores through %ebp at 5 bytes each in
    26 337 bytes of text, which only a register allocator removes (peepholes left: 135 constant
    stores through a register, 21 frame-less functions keeping push/mov/leave, 31 compound
    assignments on locals, about 1.1 KB together); so K12 stays. Verification: `make test` ALL TESTS
    PASSED (363 steps, 171_codesize included); 171_codesize as a static i386 musl binary (with and
    without -g) matches gcc's output; the i386 kernel built by the fixed compiler from the untouched
    i386 configuration (6 815 744 B, 1832 tcc, 0 gcc) boots to the shell; the full rebuild of both
    architectures with the 135-patch compiler (x86_64 2838 tcc, i386 2788, 0 gcc) pass devices-test's 13
    checks on both, and the i386 guest rebuilt tcc from the tree and passed the suite with 171 (the
    fresh run of 2026-11-06 evening, PORT-NOTES).
129. 2026-11-06, COMMITTED (patches/tinycc/compatibility/0132, test 0133), `tccgen.c`
    (kscan_labels(), klabel_goto(), klabel_def()). The number 128 is left to the i386 jump
    relaxation (short jumps, the code-size work for kernel patch 0011) in progress in
    src/tinycc, uncommitted on 2026-11-06 (committed that evening: entry 128 above). Problem: fix 119's constant propagation made every
    local unknown at a label that a later goto reaches (or that the body does not define):
    "a goto may come from anywhere". The kernel's copy_fpstate_to_sigframe()
    (arch/x86/kernel/fpu/signal.c) clears `ia32_fxstate` with `&= (IS_ENABLED(CONFIG_X86_32)
    || IS_ENABLED(CONFIG_IA32_EMULATION))` -- known false since fix 119 -- and tests it after
    its `retry:` label (the `goto retry` after a faulting copy_fpregs_to_sigframe()), so
    `(ia32_fxstate || !use_fxsr()) && !save_fsave_header(tsk, buf)` kept the call of the
    static inline save_fsave_header(), whose body references convert_from_fxsr() (regset.c,
    built only with X86_32 or IA32_EMULATION) and a 16-bit `__put_user()`
    (`__put_user_nocheck_2`, under the same condition): two undefined symbols at the vmlinux
    link, which kernel patch 0006 (K7) avoided by testing `ia32_fxstate_possible() &&
    ia32_fxstate`. The `__fpu_restore_sig()` half of that patch had already become
    unnecessary with fix 120, which compiles the call with its constant argument in place
    (the vanilla file with the committed tcc before this fix: 9137 bytes of text, those two
    symbols undefined; PORT-NOTES had the patch down as "interprocedural"). Fix: what a path
    back to a label can have changed is what the stores textually after the label assign,
    as loop_tokens() already assumes for a loop body. kscan_labels(), which scans the body's
    tokens for its labels and gotos before it is parsed, now also records for every
    identifier the last position where it is assigned (the loop scan's notion: an assignment
    operator or ++/-- after it, past closing parentheses; ++/-- or & before it; any mention
    inside an asm statement; a member name after . or -> is none), and klabel_def() at a
    label with a later goto joins the earlier gotos' states as for any label and then
    forgets the locals assigned after the label's position (compiler temporaries always); a
    computed goto's target (&&label), a label the body does not define and a name that two
    labels of the body carry (a block's `__label__` next to the function's label of the same
    name: the scan keys labels by name, so the first version gave the inner label the outer
    one's position, took the `i++` between them for a store before the label, kept `i` known
    and turned tcctest.c's `LBL: if (i++ == 0) goto LBL;` into an endless loop -- found by
    `make test`'s test3, which ran 32 minutes before it was noticed) still forget
    everything. Soundness: a value known at the label comes from stores before it that every
    path executes alike (a join had dropped it otherwise); a path that returns to the label
    from later text executes only stores that exist textually, those after the label being
    the forgotten ones, and a store before it re-executed on the way back is the same
    constant store. Verification: tests2/170_label_const (the kernel's shape; a variable
    assigned after the label not folded; an earlier goto's join at a label with a later
    goto; two labels with a store between them; a label inside a for body; a computed-goto
    target forgetting everything; ++, |= and an asm output as stores; a parameter given a
    constant tested after a label its body loops back to; the two labels of one name;
    expected output from gcc -O2, which links, folding the dead_*() calls itself); the
    vanilla fpu/signal.c compiled with the kernel's own command gives 8187 bytes of text, the
    same as the patched file, and no extra undefined symbol; `make test` ALL TESTS PASSED
    (tests2 included; tcctest.c through three generations of tcc in test3). Both kernels rebuilt
    from a clean build directory by the 133-patch compiler from the 2-patch tree (x86_64 2838
    tcc invocations, i386 2788, 0 gcc, bzImages of the previous sizes), `nm vmlinux` without
    `convert_from_fxsr`, and `scripts/devices-test.sh` passes its 13 checks on both (the
    x86_64 config has `CONFIG_IA32_EMULATION` off, so the dropped code really is absent).

130. 2026-11-10, COMMITTED (patches/tinycc/features/0136, test 0137 = tests2/172_reload_relax),
    `i386-gen.c` (relax_function(), gen_relax_asm_fixed(), gen_relax_active(), st_note(),
    st_reuse(), gen_sync(), gsym_addr(), load(), store(), gfunc_prolog(), gen_modrm()),
    `tccasm.c` (asm_instr(), asm_expr_sum(), asm_pass_resolve(), asm_fixup_local_label_relocs(),
    .align, .org), `i386-asm.c`
    (asm_local_sym_here()), `tccgen.c` (gind()), `tcc.h`. Problem: kernel patch 0011 (K12), the
    `X86_BOOT_VIDEO_MODES` option, existed because the real-mode setup with its BIOS video mode
    code did not fit the 32 KB of the boot protocol when built by `i386-tcc -m16`: `_end` 0x84b0
    against setup.ld's 0x8000 with fix 128's code-size pass (0x9a70 before it; gcc -Os 0x4e80).
    Measured on the setup's 181 functions (build/size-scratch/measure.sh: the kernel's own
    command lines, the vanilla video files included): 46 functions were not relaxed at all
    because they contain inline asm (fix 128 switched the relaxation off for them: 294 long
    jumps and 46 seven-byte `sub $frame,%esp` remained), 109 locals were loaded by the
    instruction right after the one that stored them (`x = e; ... x ...`, the regparm
    prologue's saves) and 265 absolute memory operands (the globals) carried a 0x67 prefix with
    a 32-bit address. Fix, four parts. (1) Relaxation in functions with asm: the assembler's
    forward references leave relocations and symbols, patched like the compiler's own; a local
    label's relocation used to be made section-relative at the end of its statement
    (asm_fixup_local_label_relocs(), fix 26: tccasm's "L..text" anchor with the label's
    address folded into the in-place addend, which no symbol remap reaches -- the test showed
    the `jz 1f` of video.c's shape jumping 10 bytes past its label), so while the function may
    still be relaxed (gen_relax_active()) the label keeps its symbol and tccelf_end_file()
    makes the relocation section-relative at the end of the file, after the remap (a first
    version patched the folded addends instead and took every R_386_PC32 for a jump
    displacement, 4 bytes off for the `.long 1b - .` entries of the kernel's exception table:
    the i386 kernel's first expected fault, in copy_to_kernel_nofault() during early boot,
    found no entry and panicked before any console -- QEMU's gdb stub and the pt_regs on the
    init stack told); what cannot be patched is an address of
    the function's section that the assembler folds into the code -- a displacement to a label
    already defined (asm_local_sym_here()), the difference of two labels (asm_expr_sum(),
    asm_pass_resolve()), .org -- or an .align in it, and those report gen_relax_asm_fixed(),
    which keeps the function unrelaxed (func_asm_seen is gone). (2) The fixed-point iteration
    of relax_function() measured every jump against its unmapped target (gen_relax_map() is the
    identity while relax_saved is 0), so a backward jump looked shorter than it would be and the
    final check then abandoned the whole function (vsprintf, display_menu,
    __cmdline_find_option, raw_set_mode); relax_saved is set during the iteration, and a jmp to
    the next instruction is removed. (3) store() notes the stores emitted since the last other
    instruction (st_notes[], 4 entries: register, offset, size; a store overlapping an earlier
    note replaces it), and load() of a noted local emits nothing when the register is the one
    wanted, else a `mov`/`movzx`/`movsx` from it (a wider store serves a narrower load at the
    same offset, and that narrower load into the register itself narrows the note to those
    bytes: `r == (signed char)r` with r just stored is tcc's own gjmp_addr(), and the first
    version, keeping the note whole, took the full-width load of r that follows from the
    sign-extended byte, so every backward jump of a tcc compiled by i386-tcc looked short
    and the guest's test3 crashed with `eb ff` jumps while tests2 and the cross-compiled
    tests all passed; found by bisecting the four parts with environment switches on the
    static i386 tcc the guest-tcc step builds, which runs on the host); the regparm
    prologue's saves are noted too; a label (gind(), gsym_addr() at ind), an asm statement
    and the next prologue forget them (gen_sync()); volatile locals are left alone. (4) gen_modrm() with -m16 encodes an absolute address as modrm 0x06 with a
    16-bit displacement and an R_386_16 relocation (GNU as's .code16gcc form; x86 real-mode code
    is linked below 64 KB, and tld reports an overflow) instead of 0x67 and 32 bits: 3 bytes per
    access. Result: `_end` 0x84b0 -> 0x8120 (parts 1 and 3) -> 0x7b90 (2 and 4), 1 136 bytes
    under the limit; text 27 582 -> 25 233 bytes (gcc -Os 14 859), 119 long jumps left (all
    beyond 127 bytes), 25 reload pairs (all across a label), no 0x67 prefix on an absolute
    operand. Not done: locals in registers (865 loads and 729 stores through %ebp remain) and
    `push $imm8; pop %reg` for small constants (246 of them, 1 byte each with -m16, 2 with
    -m32). Verification: tests2/172_reload_relax (expected output from gcc, -O2 = -O0; passes
    with tcc on x86_64 and as a static i386 musl binary with and without -mregparm=3; the
    narrow-then-wide reload case added after the guest's test3 failure), `make test` ALL
    TESTS PASSED on the host, tcc.c and tcctest.c compiled by the static i386 tcc through
    three generations on the host with outputs equal to the cross-compiled run, `tests/m16-check.sh`: the -m16 and -m32 instruction
    streams of the 16 boot objects identical, the asm snippet lists byte-equal to GNU as, the
    regparm and file checks pass (its link check wants the video objects of a rebuilt kernel
    tree). Kernel patch 0011 dropped the same day (patches/linux/series, the
    `X86_BOOT_VIDEO_MODES` line of kernels/linux/tcc.config, run.sh's note); both kernels
    rebuilt from removed build trees (x86_64 2842 tcc invocations, i386 2792, 0 gcc; the
    setups 26 585 and 26 665 bytes with `_end` 0x7b70 and 0x7bc0), `scripts/devices-test.sh`
    13/13 on both, the i386 kernel booted with `vga=normal`, and the i386 guest's `--auto=test`
    run (tcc rebuilt by the guest's tcc, itself built by the new compiler) ALL TESTS PASSED,
    test3 included; details in PORT-NOTES (the vanilla-kernel section, 2026-11-10).

--- Fixes 131 to 133 (2026-11-11) came from building the real objtool with tcc (tools/libelf, see
PORT-NOTES "The vanilla kernel"): the last kernel patch, 0009 (K10, the `OBJTOOL=` variable for a
stub), left the series that day; patches/linux/ is gone and the tree is vanilla. ---

131. 2026-11-11, COMMITTED (patches/tinycc/compatibility/0138, test 0139 = the -MT case of
    tests2/159_depfile), `libtcc.c` (TCC_OPTION_MT), `tcc.h`, `tcctools.c` (gen_makedeps()).
    Problem: the kernel's tools/build (which builds objtool, fixdep and libsubcmd) compiles with
    `-Wp,-MD,<depfile> -Wp,-MT,<object>`; tcc had -MD/-MMD/-MF/-MP but no -MT, so every file of
    objtool stopped with "invalid option -- '-MT'" once Kbuild built the real objtool instead of
    getting `OBJTOOL=objtool-stub`. Fix: `-MT target` (also `-MTtarget`, and through `-Wp,`,
    whose comma split gives the separate form) names the target of the dependency rule instead
    of the output file; several accumulate separated by spaces, as with gcc. Verification:
    159_depfile's new case (`-Wp,-MD,x.d -Wp,-MT,obj/x.o -MT x.o` writes `obj/x.o x.o: \ x.c`),
    `make test`, the objtool build by tcc-hostcc (132 below).

132. 2026-11-11, COMMITTED (patches/tinycc/compatibility/0140), `include/limits.h` (fix 61's
    file). Problem: the file defined the ISO limits in groups behind one guard each (`#ifndef
    INT_MAX` covering INT_MIN and UINT_MAX too, `#ifndef SHRT_MAX` covering SHRT_MIN and
    USHRT_MAX, the LONG and LLONG groups the same); the kernel's tools/include/linux/kernel.h
    defines UINT_MAX itself before <limits.h> is included (tools/include/linux/bitops.h
    includes it after kernel.h), so objtool's compile with `-Werror` stopped at "UINT_MAX
    redefined". Fix: every limit behind its own `#ifndef`. Verification: the objtool build
    (every objtool source includes that chain; 36 host compiles by tcc-hostcc: objtool, its
    arch/x86 part, libsubcmd, fixdep, linked by `tld -r` and `tld ar` through tools/build),
    `make test`; `tools/libelf/test.sh` then shows the tcc-built objtool giving byte-identical
    files, exit codes and diagnostics to a gcc/elfutils objtool on all 1573 objects Kbuild runs
    it on (164 of them with the same warnings: `missing __noreturn`, `unreachable instruction`,
    UACCESS; none fatal, `OBJTOOL_WERROR` is off), and the kernel's `.static_call_sites` are
    recorded for the first time (99 sites in vmlinux), so static_call_init() patches the
    inline static calls at boot instead of leaving the trampolines.

133. 2026-11-11, COMMITTED (patches/tinycc/compatibility/0141, test 0142 =
    tests2/173_sysheader_redef), `tccpp.c` (in_system_header(), define_push()). Problem: found
    by the guest's build of objtool, after 132 had settled the host's: there the C library is
    musl, whose <limits.h> defines `UINT_MAX` (0xffffffffU) without a guard, after
    tools/include/linux/kernel.h's `(~0U)`; tcc warned "UINT_MAX redefined" and objtool's
    `-Werror` made it fatal ("/usr/include/limits.h:27: error: UINT_MAX redefined"), where gcc
    says nothing because it gives no warnings inside system headers. Fix: the "redefined"
    warning is not given when the redefining `#define` is in a file found through the system
    include paths (-isystem, the compiler's and the C library's directories) or, for
    `"file.h"`, next to such a file -- the test the dependency output already made for
    -MMD. A redefinition in the program's own files (also one reached through -I) warns as
    before. Verification: 173_sysheader_redef (a header under -isystem and one it includes
    by `"..."` redefine two macros of the program, compiled with -Werror; the same headers
    through -I give both warnings), `make test`, and the guest's generation-2 kernel build
    (PORT-NOTES, the vanilla-kernel section, 2026-11-11).

## Real hardware: the Wi-Fi drivers (2026-11-17)

Group 2 of docs/HARDWARE.md put the Wi-Fi drivers of laptops into kernels/linux/drivers.config
(iwlwifi DVM/MVM/MLD, rtw88, rtw89, mt7921e/mt7925e, ath10k/ath11k/ath12k, brcmfmac). Two tcc
fixes came out of it; the rest of the ~500 new objects compiled as they were.

134. 2026-11-17, COMMITTED (patches/tinycc/compatibility/0143, test 0144 =
    tests2/174_paren_string_init), `tccgen.c` (init_unparen_string(), called from
    decl_initializer()). Problem: an array initialized from a parenthesized string literal,
    which gcc accepts: rtw88's regd.c builds its country table with
    `#define COUNTRY_REGD_ENT(_alpha2, ...) {.alpha2 = (_alpha2), ...}` for a `char alpha2[2]`,
    and tcc took `("AD")` for an expression (a `char *`) and stopped with "struct or union
    expected". Fix: at a `(` that starts the initializer of an array, look ahead: when only
    parentheses enclose the string literal(s) and the initializer ends right after them
    (`,` `}` `;` `)` or the end), continue with the literal(s) alone; otherwise the saved
    tokens are given back unchanged, so a brace-elided element in parentheses (`{ (1), (2) }`
    for a `char a[2]` member) and `("ab")[0]` keep their meaning. Verification:
    174_paren_string_init (gcc's output: globals, locals, a struct member, a macro argument,
    nested parentheses, and the four negative cases), `make test` ALL TESTS PASSED, the
    kernel's rtw88.

135. 2026-11-17, COMMITTED (patches/tinycc/compatibility/0145, test 0146 =
    tests2/175_unused_static_data), `tccgen.c` (defer_static_data(), gen_deferred_data(),
    free_deferred_data(), decl(), gen_inline_functions(), the alias-target marking).
    Problem: the kernel link failed with an undefined `iwl_mvm_send_roaming_forbidden_event`:
    without CONFIG_IWLMEI, iwlwifi's ops.c passes `&mei_ops` (a `static const struct
    iwl_mei_ops`) to `iwl_mei_register()`, a stub returning -EOPNOTSUPP, which fix 45's
    folding already drops; but tcc emits every static variable where it is defined, so the
    unused table stayed in .rodata, its pointer to `iwl_mvm_mei_roaming_forbidden()` made
    that deferred static function (fix 46) emitted too, and that one calls into
    vendor-cmd.c, which Kbuild does not build without IWLMEI. gcc -O2 drops unreferenced
    static data. Fix: a file-scope `static const` object with a braced initializer and a
    complete type (no flexible array member), no section/used/alias/cleanup/asm-label
    attribute, not under -g, and not declared before, is declared like a tentative
    definition (`static T x;`, VT_EXTERN, no storage) and its initializer kept as tokens
    (skip_or_save_block); at the end of the unit, in the loop of gen_inline_functions(), the
    objects whose symbol got an ELF symbol (a relocation, an alias, an initializer of another
    emitted object) are allocated and initialized from the saved tokens, alternating with
    the deferred functions until neither adds anything. An alias target that is static data
    gets its ELF symbol at the alias as functions did. Verification: 175_unused_static_data
    (the unused table's function calls a function defined nowhere and the program links;
    referenced tables, a table referenced from a deferred function, a declarator list, an
    alias, a table referenced only by an unused table that is not deferred (an unsized
    array)), gcc's output; `make test` ALL TESTS PASSED; both kernels link, devices-test
    14/14 on i386 (every object's static data goes through the new path).
    Also needed for the link, not a tcc change: CONFIG_HWMON=y (ath12k's thermal.c calls
    hwmon_device_unregister() in a function reached only through a label that dead code
    jumps to; gcc removes it, tcc keeps the code after a label).

## Real hardware: the GPU drivers (2026-11-17)

Group 3 of docs/HARDWARE.md put i915, xe, amdgpu (with the DC display engine), radeon and
nouveau into kernels/linux/drivers.config: about 2 400 more compiler runs on x86_64. Four tcc
fixes came out of them.

136. 2026-11-17, COMMITTED (patches/tinycc/compatibility/0147, test 0148 = tests2/176_va_opt),
    `tccpp.c` (macro_arg_subst(), va_opt_arg()), `tcctok.h` (TOK___VA_OPT__). Problem: tcc had
    no `__VA_OPT__` (C23, C++20); xe's xe_args.h defines
    `IF_ARGS(then, else, ...) FIRST_ARG(__VA_OPT__(then,) else)` for gcc >= 10.1, and tcc
    claims a newer gcc, so `__VA_OPT__` stayed an identifier ("implicit declaration of
    function '__VA_OPT__'"). Fix: in the replacement list of a variadic macro, `__VA_OPT__(...)`
    is the parenthesized content, substituted like the rest (parameters, `#`, `##`), when the
    variable argument has tokens after macro expansion (as gcc and C++20: xe's
    `IF_ARGS(Z, Q, DROP_FIRST_ARG(FIRST_ARG(foo)))` is Q), nothing otherwise, and a placemarker
    when a `##` is next to it (`a ## __VA_OPT__(b)`, `__VA_OPT__(a) ## a`). Not done:
    `#__VA_OPT__(...)`. Verification: 176_va_opt (gcc's output: commas, nested parentheses,
    ## on either side, named variadic parameters, emptiness after expansion), `make test`.

137. 2026-11-17, COMMITTED (patches/tinycc/compatibility/0149, test 0150 =
    tests2/177_gnu_comma_paste), `tccpp.c` (macro_arg_subst()). Problem: GNU's `, ## args`
    substituted the variable argument macro-expanded; gcc pastes it as written (an operand of
    `##` is never expanded) and lets the rescan expand it. nouveau's
    `NVDEF(NVOS04, FLAGS, VPR, FALSE)` passes `X, ##A` on to `NVDEF_N()`, which pastes
    `d##_##r##_##f##_##v`; FALSE is a macro (0), so tcc built `NVOS04_FLAGS_VPR_0`... in the
    end `NVOS04_FLAGS_VPR_`, an undeclared function. Fix: the raw argument tokens; the old
    `goto add_var` (the expanded copy) is gone. Verification: 177_gnu_comma_paste (gcc's
    output; printk-style `fmt, ##args` with macros in the arguments still expands), `make test`.

138. 2026-11-17, COMMITTED (patches/tinycc/compatibility/0151, test 0152 =
    tests2/178_constant_p_const_expr), `tccgen.c` (unary() TOK_builtin_constant_p). Problem:
    nouveau's PUSH_NVIM() does `u32 __d = (0x0110);` and then
    `_Static_assert(__builtin_choose_expr(__builtin_constant_p(!(__d & m)), !(__d & m), 1), ...)`;
    fix 119 knows `__d`'s value, so `__builtin_constant_p` said 1, `__builtin_choose_expr` took
    the arm with `__d`, and the static assertion was "constant expression expected". gcc
    evaluates `__builtin_constant_p` in a constant expression at parsing time, where only a
    constant expression counts. Fix: under CONST_WANTED a value marked VT_NONCONST (constant
    only by tcc's optimization: a known local, `x & 0`) gives 0; in code it stays 1.
    Verification: 178_constant_p_const_expr, `make test`, nouveau.

139. 2026-11-17, COMMITTED (patches/tinycc/compatibility/0153, test 0154 =
    tests2/179_u64_double), `tccgen.c` (gen_cvt_itof1(), gen_cvt_ftoi1(), vpush_pow2d()).
    Problem: the kernel link failed with 616 undefined `__floatundidf` and 66 `__fixunsdfdi`:
    amdgpu's display code (dml2, DCN calculations, compiled with the FPU enabled) converts
    `unsigned long long` to and from `double`, which tcc did through libtcc1 on x86; the
    kernel links no runtime library, and gcc inlines both. Fix: on x86_64 and i386, inline:
    u64 -> double as `(double)(int64)(x >> 32) * 2^32 + (double)(int64)(x & 0xffffffff)`
    (both halves and the product exact, one rounding: correctly rounded), and double or
    float -> u64 as `(int64)(d - c * 2^63) ^ (c << 63)` with `c = d >= 2^63`; u64 -> float
    and long double keep the helpers (double rounding, x87). Verification: 179_u64_double
    (23 integers around 2^31, 2^32, 2^53, 2^63 and 2^64, 17 doubles and floats, constants:
    gcc's output on x86_64; the i386 musl build gives the same), `make test`, no helper
    reference left in either kernel.

## Real hardware: the touchpad drivers (2026-11-18)

Group 4 of docs/HARDWARE.md (I2C HID touchpads with hid-multitouch, the Intel LPSS and AMD
I2C controllers, the Intel and AMD pin controllers, Elan/Synaptics SMBus touchpads, Goodix
touchscreens) needed one tcc fix.

140. 2026-11-18, COMMITTED (patches/tinycc/compatibility/0155, test 0156 =
    tests2/180_constant_p_address), `tccgen.c` (unary() TOK_builtin_constant_p). Problem:
    the Intel pin controller tables use `PIN_GROUP(n, p, m)` with
    `.mode = __builtin_choose_expr(__builtin_constant_p((m)), (m), 0)` and
    `.modes = __builtin_choose_expr(__builtin_constant_p((m)), NULL, (m))`, where `m` is a
    number or an array of mux values; tcc said 1 for an array (and for a function name: only
    `&var`, marked addrtaken, gave 0), so pinctrl-baytrail.c put the array's address into the
    unsigned `mode` field: "initializer element is not computable at load time". gcc folds
    `__builtin_constant_p` of an address to 1 only for a string literal at offset 0 (`"ab"`,
    `&"ab"[0]`; not `"ab" + 1`), to 0 for every object and function. Fix: a value with a
    symbol counts as constant only when the symbol is an anonymous char array (a string
    literal) and the offset is 0. Verification: 180_constant_p_address (gcc's output: arrays,
    functions, `&var`, string literals, null and integer pointers, the pinctrl table form),
    `make test`, both kernels (pinctrl-baytrail, -cherryview and the other Intel tables).

## Real hardware: the sound drivers (2026-11-18)

Group 6 of docs/HARDWARE.md (the HD Audio codecs, HDMI/DisplayPort audio, the laptops' speaker
amplifiers, Intel SOF and AMD ACP for digital microphones) turned on CONFIG_EFI for the
amplifiers' calibration variables, which needed one tcc fix.

141. 2026-11-18, COMMITTED (patches/tinycc/compatibility/0157, test 0158 =
    tests2/181_inline_const_cond), `tcc.h` (InlineFunc.kcond), `tccgen.c` (kscan_labels(),
    inline_call()). Problem: with CONFIG_EFI and without CONFIG_EFI_MIXED the link failed
    with undefined `efi_mixed_mode_stack_pa`, `__efi64_thunk` and `__efi64_thunk_ret_tramp`:
    arch/x86/platform/efi/efi_64.c guards their uses with `if (!efi_is_mixed()) return 0;`,
    and `efi_is_mixed()` is a static inline function
    `{ if (!IS_ENABLED(CONFIG_EFI_MIXED)) return false; return ...; }`, which gcc inlines and
    folds; tcc's inliner (fix 120) took a merely static function only with a constant argument
    that the body tests or with a body of one return statement, so the call stayed and so did
    the code after it. Fix: kscan_labels() notes an `if` whose condition has no identifier
    once macros are expanded (numbers and operators: IS_ENABLED()'s `0 || 0`), and
    inline_call() inlines a static function with such an `if` and at most 192 tokens even
    without a constant argument; the constant propagation then folds its result in the
    caller as for the other inlined bodies. Inside a body inlined that way (or for a constant
    argument) a one-return accessor is still inlined: `scoped_guard()` expands to
    `if (0) ... else for (...)`, so mac80211_hwsim_nan.c's helper became inlined, and its
    `tsf / ieee80211_tu_to_usec(512)` stayed a call and a u64 division by an unknown value,
    `__udivdi3` on i386, until the accessor folded there too. Verification:
    181_inline_const_cond (a constant `if` in a parameterless helper and in one with a
    parameter, an identifier condition that stays a test, the accessor inside a body inlined
    for its `if (0)`; gcc's output; the link fails without the fix), `make test`, both kernels
    with CONFIG_EFI (the whole tree recompiled: 5 748 compiler runs on x86_64), the ISO
    booted on OVMF (EFI runtime services set up), devices-test, selfhost-test.

## Real hardware: power, IOMMU, NTFS and the laptops' keys (2026-11-19)

Group 7 of docs/HARDWARE.md (PM and suspend, intel_idle, MCE, the CPU temperatures, the Intel
and AMD IOMMUs, NTFS3, the ThinkPad/IdeaPad/ASUS/HP/Dell/Acer platform drivers; PAE on i386)
needed two tcc fixes.

142. 2026-11-19, COMMITTED (patches/tinycc/compatibility/0159, test 0160 =
    tests2/182_inline_unused_param), `tcc.h` (InlineFunc.used), `tccgen.c` (kscan_labels(),
    inline_call()). Problem: with the Dell platform drivers the link failed with an undefined
    `debugfs_get_aux`: alienware-wmi-wmax.c passes `&awcc_gpio_pin_fops` to
    `debugfs_create_file_aux_num()`, which without CONFIG_DEBUG_FS is a static inline stub
    `{ return ERR_PTR(-ENODEV); }` that ignores its fops; gcc inlines it, nothing refers to
    the static fops structure any more, and it goes with the show and write functions it
    points to, the only callers of debugfs_get_aux(). tcc inlined the stub too (a body of one
    return statement), but made every parameter a local initialised with its argument, and
    the store of `&awcc_gpio_pin_fops` was a relocation that kept the structure and the
    functions. Fix: kscan_labels() notes which parameters the body names (an identifier
    token, not after `.` or `->`); a parameter it never names, given a constant or an address
    (no side effect to keep), gets no local and no store. Verification:
    182_inline_unused_param (the stub given a static structure whose function calls an
    undefined symbol: the link fails without the fix; a parameter that is named keeps its
    value; an unnamed argument with a side effect still runs it; gcc's output), `make test`,
    both kernels rebuilt from clean, devices-test 18/18, selfhost-test.

143. 2026-11-19, COMMITTED (patches/tinycc/compatibility/0161, test 0162 =
    tests2/183_asm_align_max), `tccasm.c` (asm_parse_directive(): .align/.balign/.p2align).
    Problem: with CONFIG_SUSPEND the i386 kernel assembles arch/x86/kernel/acpi/wakeup_32.S,
    whose `.p2align 4,,7` stopped tcc's assembler ("bad expression syntax [,]"): tcc read
    `n[,fill]` only, while GNU as takes `n[,[fill][,max]]`, an empty fill meaning NOPs in code
    and zeros elsewhere, and leaves the alignment out when it would skip more than max bytes.
    Fix: the fill may be empty, and a third operand is the maximum skip (for .align, .balign
    and .p2align). Verification: 183_asm_align_max (five alignments with and without fill and
    maximum, the label offsets as gcc and GNU as give them), a directive file assembled by
    tcc and by GNU as with the same symbol addresses and data bytes (the code padding differs
    only in the NOP encodings), `make test`, the i386 kernel.

## Virtual machines: the VirtualBox and VMware displays (2026-11-26)

vmwgfx and vboxvideo (docs/HARDWARE.md, "Virtual machines") need `CONFIG_HYPERVISOR_GUEST`,
which brings in VMware's hypercall; its inline assembly needed one tcc fix.

144. 2026-11-26, COMMITTED (patches/tinycc/compatibility/0163, test 0164 =
    tests2/184_asm_dx_port_vmmcall), `i386-asm.c` (asm_parse_reg(), parse_operand()),
    `x86_64-asm.h`. Problem: arch/x86/kernel/cpu/vmware.c and asm/vmware.h (vmwgfx_msg.c)
    stopped tcc's assembler twice: "unknown opcode 'vmmcall'" (AMD's form of vmcall, the
    hypercall on AMD hosts, in an ALTERNATIVE_2 with the I/O port form and vmcall), and
    "register expected" for `inl (%dx), %eax`, the port operand written in parentheses,
    which GNU as takes as `%dx` for in/out (ins/outs too). Fix: `vmmcall` = 0f 01 d9 next to
    vmcall; asm_parse_reg() accepts `%dx` inside parentheses and parse_operand() makes
    `(%dx)` with no displacement or index an operand of type OP_DX alone, not OP_REG16, so
    that only the port operand of in/out matches it (`movl (%dx), %eax` stays an error, as in
    GNU as; with OP_REG16 it had become `mov %edx, %eax`). Verification:
    184_asm_dx_port_vmmcall (the bytes of in/out with `(%dx)` and `%dx`, vmcall and vmmcall,
    as GNU as encodes them), the same instructions through i386-tcc compared with objdump,
    both kernels, vmwgfx and vboxvideo in VirtualBox, `make test`, devices-test 18/18 and
    selfhost-test all on both arches.

145. 2026-11-26, COMMITTED (patches/tinycc/compatibility/0165, test 0166 =
    tests2/185_asm_out_reload_clobber), `i386-asm.c` (asm_compute_constraints(): out_reg).
    Problem: with vmmouse (CONFIG_MOUSE_PS2_VMMOUSE, for mouse integration) the i386 kernel
    stopped at asm/vmware.h's vmware_hypercall4() with "could not find free output register
    for reloading": its outputs `"=a"`, `"=b" (*out1)`, `"=c" (*out2)`, `"=d" (*out3)` are stored
    through pointers after the asm, which needs a register to load each pointer into, and tcc
    only took a register the asm leaves alone; with eax-edx outputs, esi and edi clobbered and
    esp/ebp reserved there was none on i386 (x86_64 has r8-r15). gcc uses a clobbered register,
    whose old value is dead after the asm. Fix: when no untouched register is left, any
    register that no output occupies (clobbered or input-only; not esp/ebp) is the reload
    register. Verification: 185_asm_out_reload_clobber (four outputs through pointers, esi and
    edi clobbered; the stores go through %esi on i386, an error without the fix), the i386
    kernel with vmmouse (vmmouse tracking the host's pointer in QEMU made to look like VMware),
    `make test`, devices-test 18/18 and selfhost-test all on both arches.

## 32-bit UEFI: the EFI runtime services of the i386 kernel (2026-11-27)

The first boot of the i386 ISO on 32-bit UEFI firmware (Debian's ovmf-ia32, docs/HARDWARE.md
group 6) loaded GRUB through BOOTIA32.EFI and the kernel, whose first EFI runtime call
then corrupted memory.

146. 2026-11-27, COMMITTED (patches/tinycc/compatibility/0167, test 0168 =
    tests2/186_i386_regparm0_fnptr), `tccgen.c` (type_decl(): the calling convention named
    on a pointer to a function). Problem: on 32-bit OVMF the i386 kernel oopsed in the
    efi_runtime kworker (efi_call_rts) with a page fault in queued_spin_lock_slowpath, a lock
    word overwritten during the firmware call, and the boot stalled; with `efi=noruntime` it
    booted. include/linux/efi.h declares the runtime services as
    `efi_get_time_t __efiapi *get_time`, `__efiapi` = `regparm(0)` on i386 (the kernel is
    built with -mregparm=3, the firmware takes its arguments on the stack). type_decl() moves
    a convention named on a function pointer to the function type (fix 117), but only copied
    `func_call` when it was nonzero, and regparm(0) is FUNC_CDECL = 0 with func_cdecl set: the
    function type kept the -mregparm default post_type() had given it, so every runtime call
    passed its arguments in eax/edx/ecx and the firmware wrote through whatever was on the
    stack. The same for `fn_t * __attribute__((regparm(0))) p` and
    `int (*p)(int) __attribute__((regparm(0)))`. Besides, the old code changed the pointed-to
    function type in place, which for a typedef'd function type changed the typedef for every
    later declaration. Fix: the convention (regparm(0) included) goes on a copy of the
    function type whenever it differs. Verification: 186_i386_regparm0_fnptr (struct
    members, globals and locals in every placement, through regparm(0) and default typedefs;
    with -mregparm=3, garbage results without the fix), 98/99/157 (with and without -fPIC)/162
    through build/i386/musl-tcc, `make test`; the i386 kernel's efi_call_rts now pushes the
    arguments; the rebuilt i386 ISO on 32-bit OVMF (q35) boots to the xdm greeter with the
    EFI runtime services on (efivarfs lists the firmware's 23 variables); both kernels, guest
    tcc, initramfs and ISOs rebuilt, devices-test 18/18 and selfhost-test all on both arches
    (i386 10 min, x86_64 15 min).

147. 2026-11-27, COMMITTED (patches/tinycc/compatibility/0169, test 0170 =
    tests2/187_x86_64_ms_abi), `x86_64-gen.c` (gfunc_call_ms(), gfunc_prolog_ms(),
    gfunc_epilog_ms(), the ms_abi branch of gfunc_sret(); the dispatch in gfunc_call(),
    gfunc_prolog(), gfunc_epilog()), `tccgen.c` (the ms_abi attribute; func_call_cur and
    func_call_sret, which tell gfunc_sret() the convention of the call or of the function
    returning, saved across the inliner), `tcc.h` (FUNC_MSABI = 7), `tcctok.h`. Problem: a
    trial build of GRUB 2.14 for x86_64-efi with tcc (docs/INSTALLER.md; tcc compiles, tld
    links) went through grub-mkimage, but the image stopped on its first firmware call with a
    #GP inside an OVMF driver. GRUB declares every UEFI interface `__grub_efi_api` =
    `__attribute__((ms_abi))`, which tcc's ELF target ignored: the calls passed their
    arguments in rdi, rsi, rdx, rcx, r8, r9 instead of rcx, rdx, r8, r9, without home space.
    The kernel never met it: its __efiapi (also ms_abi) pointers are only called through the
    efi_call asm thunk. Fix: on the ELF target a function type with ms_abi gets FUNC_MSABI,
    and the backend uses the Win64 rules of its PE code for it beside SysV for the rest. A
    call: the first four arguments in rcx, rdx, r8, r9 (floats in xmm0-3 and, for a variadic
    callee, in the integer register too), 32 bytes of home space, 8-byte slots, arguments
    not of size 1, 2, 4 or 8 by reference to a copy; unlike PE the area is taken for each
    call (sub/add around it), so SysV functions need no scratch area and alloca and VLA
    space stay intact. A definition: the parameters from those registers into the home space,
    and rsi, rdi and xmm6-15 saved in the prolog and restored in the epilog (callee-saved in
    Win64, clobbered by the function's own SysV calls); variadic ms_abi definitions are an
    error. Results of 1, 2, 4 or 8 bytes in rax (xmm0), others through a hidden pointer in
    rcx. On i386 and PE the attribute changes nothing. Verification: 187_x86_64_ms_abi (asm
    callees check the argument registers, the stack arguments, the home space, a variadic
    double in xmm1 and rdx, S16 by reference, S8 in a register, S24 through the hidden
    pointer, calls through a table; an asm caller with live rsi, rdi, xmm6, xmm15 calls a
    tcc-defined ms_abi function that calls a SysV clobberer; a VLA survives; a segfault with
    tcc built without the fix); a gcc-compiled peer (gcc's ms_abi callees and callers,
    __builtin_ms_va_list) agrees in all 14 cases both ways; `make test` ALL TESTS PASSED
    (cross compilers included); 98, 99, 157 (with and without -fPIC), 162 and 186 through
    build/i386/musl-tcc with the rebuilt i386-tcc. The x86_64 kernel's EFI objects (arch/x86/
    platform/efi, drivers/firmware/efi, drivers/acpi/prmt.o, everything that names __efiapi)
    recompiled with their Kbuild commands disassemble the same as before, so the kernels,
    the guest tcc and the ISOs were not rebuilt for it. The tcc-built GRUB (x86_64-efi) now
    runs on OVMF: grub.cfg from a FAT partition, ls of the disks and files, cat, halt. It
    cannot load the linux module yet: tcc's assembler leaves R_X86_64_PC16 relocations for
    16-bit branches to labels of the same section (relocator16.S), which GRUB's loader does
    not implement (GNU as resolves them itself); that and the other gaps of the trial are
    listed in docs/INSTALLER.md ("GRUB built by tcc"), open.

148. 2026-11-27, COMMITTED (patches/tinycc/compatibility/0171, test 0172 =
    tests2/188_asm_small_pcrel), `tccasm.c` (asm_resolve_small_pcrel(), called from
    asm_fixup_local_label_relocs() at the end of each asm statement and file). Problem: the
    tcc-built GRUB of fix 147 stopped loading its `linux` module with "relocation 0xd is not
    implemented yet": relocator16.S's forward branches of 16-bit code (`jnz L_gate_a20_done`
    etc.) kept R_X86_64_PC16 relocations against their local labels, which GRUB's module
    loader does not implement. A backward branch to a local label of the same section is
    folded when it is assembled (asm_local_sym_here()), a forward one could not be: the
    label was not defined yet. GNU as resolves both. Fix: when a statement or file is done,
    an R_X86_64_PC16/PC8 (R_386_PC16/PC8) of it whose symbol is a defined local one of the
    relocated section, and not of the function i386 jump relaxation may still move, gets its
    displacement written in place (S + A - P, A from r_addend or from the field) and its
    relocation removed; out of range it stays for the linker to report. Relocations against
    global symbols, other sections and undefined symbols stay, as with GNU as; 32-bit
    fields are unchanged. Verification: 188_asm_small_pcrel (.code16 jmp/jnz/call/loop and
    .code32 jecxz/loop forward to local labels: no relocation left and each lands on its
    label; the ones to a label of another section and to a global keep theirs; tcc built
    without the fix leaves six) on x86_64 and through build/i386/musl-tcc; `make test` ALL
    TESTS PASSED; 85, 98, 99, 127, 155, 162, 183, 184, 185, 186 through build/i386/musl-tcc.
    The kernels' objects with such relocations (arch/x86/boot and realmode/rm: 8 on x86_64,
    7 on i386) recompiled with their Kbuild commands and relinked give byte-identical
    setup.bin, realmode.bin and realmode.relocs on both arches (originals put back), so the
    kernels, the guest tcc and the ISOs were not rebuilt for it. The tcc-built GRUB
    (x86_64-efi, its relocator rebuilt) now boots the x86_64 kernel and initramfs on OVMF to
    the Autarkeia banner.

149. 2026-11-27, COMMITTED (patches/tinycc/compatibility/0173, test 0174 =
    tests2/189_asm_pass_code_mode), `tccasm.c` (asm_pass_start(), asm_pass_rollback()).
    Problem: GRUB's relocator32.S, assembled by tcc for x86_64-efi, failed with "register
    '%rax' is not available in 32-bit code" on a line of its 64-bit part: the file has a
    forward label difference (`add $(L_cont0 - L_base), %rax`), so it is assembled twice
    (the passes of fixes 12 and 59), and it switches to `.code32` later. The rollback before
    the second pass restored the sections and offsets but not the code mode, so the second
    pass began in the mode the first one ended in. On x86_64 that is an assembler error; on i386 a file
    starting in 32-bit code and ending in `.code16` had its 32-bit part silently assembled
    as 16-bit code. Fix: asm_pass_start() records seg_size and code16gcc with the section
    state, asm_pass_rollback() restores them, for files and inline asm statements alike.
    Verification: 189_asm_pass_code_mode (a top-level and an inline asm statement with a
    forward difference that end in the other mode; without the fix: the assembler error on
    x86_64, f_mode() returning 134479874 instead of 2 on i386) on x86_64 and through
    build/i386/musl-tcc; `make test` ALL TESTS PASSED; 85, 127, 155, 183, 184, 185, 188
    through build/i386/musl-tcc. Every assembler object of both kernels (54 on x86_64, 35 on
    i386) recompiled with its Kbuild command: the same disassembly except the boot/realmode
    objects fix 148 changes, and those relinked give byte-identical setup.bin, realmode.bin
    and realmode.relocs on both arches, so nothing was rebuilt. GRUB's trial build without
    its `.code64` workaround assembles relocator32.S and boots the x86_64 kernel and
    initramfs on OVMF to the Autarkeia banner.

150. 2026-11-27, COMMITTED (patches/tinycc/compatibility/0175, test 0176 =
    tests2/190_asm_base_scale), `i386-asm.c` (parse_operand(): the parenthesized base,
    index, scale). Problem: GRUB's relocator_common.S writes its memory operands as
    `(LOCAL(gdt) - LOCAL(base)) (RSI, 1)`, a base register and a scale with no index
    register, and tcc stopped with "register expected" after the comma; the trial build
    rewrote them to `(RSI)`. GNU as accepts the form, ignores the scale (warning when it
    is not 1) and encodes the base alone. Fix: after the first comma a token that is not a
    register (nor a register alias) is read as the scale, checked to be 1, 2, 4 or 8 and
    ignored, with a warning when it is not 1; the forms with an index register are
    unchanged. The warning repeats once per assembler pass, like `.warning`. Verification:
    190_asm_base_scale (`(%rdi, 1)`, `4(%rdi,1)`, `12(%rdi , 1)`, a later label difference
    as displacement, in inline asm too; `(%rdi,%rsi,4)` and `12(,%rdi,1)` beside them; the
    same results as gcc + GNU as; "register expected" without the fix) on x86_64 and
    through build/i386/musl-tcc; the encodings equal GNU as (`mov %eax,0x4(%rsi)`,
    `lea 0x8(%rsp),%rax`, `mov 0x0(%rbp),%rcx`, `mov (%esp),%eax`); `make test` ALL TESTS
    PASSED; 85, 127, 155, 183, 184, 185, 189 through build/i386/musl-tcc. Only input that
    was an error before is read differently: every assembler object of both kernels
    recompiled is unchanged apart from the objects fix 148 changes, so nothing was rebuilt.
    GRUB's trial build with its original relocator sources boots the x86_64 kernel and
    initramfs on OVMF to the Autarkeia banner (that run needed TMPDIR off /tmp: QEMU's
    read-write vvfat overlay failed under the full /tmp quota, and OVMF reported the
    boot file "Not Found").

151. 2026-11-27, COMMITTED (patches/tinycc/compatibility/0177, test 0178 =
    tests2/191_asm_addr16), `i386-asm.c` (asm_parse_reg(), parse_operand(), asm_modrm(),
    gen_size_prefixes(); Operand.ea16). Problem: tcc's assembler had no 16-bit addressing:
    a 16-bit register inside an address stopped with "register expected", except `(%dx)`,
    the port operand of in/out (fix 144). GRUB's relocator16.S (`movb %es:(%di), %al`, five
    lines the trial replaced by `.byte`) and the i386-pc boot code need it. Fix:
    asm_parse_reg() takes %ax..%di; parse_operand() keeps `(%dx)` alone as the port operand
    and checks everything else as a 16-bit address: %bx, %bp, %si or %di alone, or %bx/%bp
    with %si/%di, scale 1 (other pairs, a scale, mixed 16/32-bit registers and 64-bit code
    are errors, as with GNU as); asm_modrm() emits the 16-bit ModRM byte (rm 0-7 = bx+si,
    bx+di, bp+si, bp+di, si, di, bp, bx; mod 00, or 01 with disp8, or 10 with disp16; `(%bp)`
    as disp8 0, since rm 6 with mod 00 is disp16 alone); gen_size_prefixes() adds 0x67 for a
    16-bit address outside 16-bit code. Both registers of an address are now looked at for
    OP_EA32 (before, only the last one parsed). Verification: 1386 instructions (15 kinds:
    mov/lea/add/inc/jmp*/call*/push and byte ops, `%es:`/`%fs:` overrides; the eight
    address forms and `(%bx,%si,1)`; eleven displacements from none to 0x1234, -0x7fff and a
    symbol) in .code16 and in .code32 assemble byte-identical to GNU as, with the same
    relocation offsets and types; the invalid forms are errors in both; 191_asm_addr16 (16
    of them, compared with GNU as's bytes from its own object; "register expected" without
    the fix) on x86_64 and through build/i386/musl-tcc; `make test` ALL TESTS PASSED; 85, 98,
    127, 155, 183, 184, 185, 188, 189, 190 through build/i386/musl-tcc. Only input that was
    an error before is read differently: every assembler object of both kernels recompiled
    is unchanged apart from the objects fix 148 changes, so nothing was rebuilt. GRUB's
    trial build with relocator16.S and relocator_common.S as GRUB 2.14 ships them boots the
    x86_64 kernel and initramfs on OVMF to the Autarkeia banner. Seen on the way, both older
    than this fix and open (docs/INSTALLER.md): tcc keeps a segment override that is the
    default segment (`%ds:(%si)`, also `%ds:(%eax)`, `%ss:(%ebp)`), which GNU as drops (one
    byte more, the same effect), and `(,%esi,4)` without a displacement is "bad expression
    syntax" (`0(,%esi,4)` works).

152. 2026-11-27, COMMITTED (patches/tinycc/compatibility/0179, test 0180 =
    tests2/192_asm_jump_relax), `tccasm.c` (asm_pass_jump(), asm_pass_next(),
    asm_pass_rollback(), asm_new_label1(), .org, .file, tcc_assemble()), `i386-asm.c`
    (asm_opcode()). Problem: tcc's assembler gave a forward jmp or jcc the 5- or 6-byte form
    even when its label came a few bytes later; only backward jumps got the 2-byte form.
    GNU as relaxes them, and GRUB's i386-pc boot sector depends on it: boot.S has
    `jmp LOCAL(after_BPB); nop` and then `.org GRUB_BOOT_MACHINE_BPB_START` (3), so tcc
    stopped with "attempt to .org backwards" (the sector also has to fit 512 bytes). Fix: a
    forward jump to a label that is not defined yet and not global asks for the replay of
    the file or statement (the multi-pass machinery of the label differences); in the
    second pass every such jump is short, as GNU as starts them, with a displacement taken
    from where pass 1 put the label; each later pass computes it from the previous pass,
    and a jump out of range becomes long for good, which only pushes later labels further,
    so the passes end at the least code, the layout GNU as gets. The passes go on while a
    jump changes form, not only while labels move: in the kernel's sha1-avx2-asm.S
    `.align 32; jmp .L_end; .align 32` keeps every label in place when the jump shrinks,
    and the first try ended there with a short jump to a wrong target (0x7e instead of
    0x197e). Jumps of i386 C functions whose code tcc still relaxes itself (fix 130) are
    left alone, and loop/jcxz keep fix 148. Up to 64 passes. Four older faults of the
    replay came up and are fixed with it: (1) a `.org` that goes backwards is only an error
    once the passes have settled (one more pass reports it at its line); (2) `\@` restarts
    at the same count in each pass, so labels made with it (`.Lskip_rsb_\@` of the kernel's
    FILL_RETURN_BUFFER) have the same names in every pass and can be predicted; (3) the
    rollback gives a name that the pass assigned anew (`X=Y`) the value it had before,
    not "undefined" (tcctest.c's asm_dot_test 4 read 999 instead of 789 once its
    `jmp p0` caused a replay); (4) the replay reopens the file under its real name, not
    the one a `.file` directive gave. And `.file` itself left the tokenizer without
    string parsing, so every `.ascii`/`.asciz` after it was "string constant expected"
    (boot.S has `.file "boot.S"`; also wrong in a single pass). Verification: GRUB's boot.S
    and diskboot.S assemble (i386-tcc) to the same instructions as GNU as and, linked by GNU
    ld at 0x7c00 (tld has no `-Ttext`), to byte-identical 512-byte images (pxeboot.S too,
    1024 bytes); chains of 3 to 200 jumps where the first fits only once the others are
    short give GNU as's sizes; 192_asm_jump_relax (sizes as label differences and running
    code: the chain, the aligned far jump, `.org` after a short jump, `\@` labels, `.file`
    before strings, 16-bit code, long forms out of range and to other sections; the same
    output as gcc + GNU as except the global-label jump, see below; "attempt to .org
    backwards" without the fix) on x86_64 and through build/i386/musl-tcc;
    188_asm_small_pcrel's `jnz L_mid` is now short, so it jumps to the far label to keep
    testing the rel16 field; `make test` ALL TESTS PASSED; `make -C tests asmtest` gives the
    same 6 symbol-name lines as before; the i386 asm tests through build/i386/musl-tcc
    give the same results as without the fix. Every kernel .S file, preprocessed by tcc and
    assembled by tcc and by GNU as, compared by section, offset, length and mnemonic of
    each instruction (nop padding left out): x86_64 48 of 54 the same (25 before), i386 27
    of 35 (17 before); the i386 real-mode files that still differ in that listing (16-bit
    code decoded as 32-bit) link with GNU ld to byte-identical images. What still differs
    is older than this fix: `shr $1` in 3 bytes (GNU as: 2), VEX prefixes in 3 bytes where 2
    do, a disp8 where GNU as keeps a disp32 for a label difference (head_64.S), multi-byte
    nops, and a jump to a global label of the same section, which tcc keeps long with its
    relocation and GNU as resolves (without `-mshared`; the setup header.S, one byte;
    docs/INSTALLER.md). Both kernels built from scratch with the new tcc (x86_64 text 320
    bytes smaller, i386 228; objtool's warnings the same as for the old objects) pass
    scripts/devices-test.sh 18 of 18 on both arches, suspend to RAM included; they are not
    in out/ (the next kernel build makes them). GRUB's x86_64-efi trial build, rebuilt from
    clean with the new tcc (293 modules), boots the x86_64 kernel and initramfs on OVMF to
    the Autarkeia banner (with the FAT drive as `snapshot=on`: the read-write vvfat drive
    gave "Not Found" again).

153. 2026-11-28, COMMITTED (patches/tinycc/compatibility/0181, test 0182 =
    tests2/193_asm_output), `tccelf.c` (tcc_output_asm(), tcc_output_file()), `tccasm.c`,
    `i386-asm.c` (gen_expr32(), asm_modrm()), `tcc.c`, `libtcc.c`, `tcc.h`. Problem: tcc
    has no assembly printer, and `-S` wrote only the text of the asm statements (fix 58:
    all that the kernel's asm-offsets, bounds, rq-offsets and devicetable-offsets read).
    GRUB's i386-pc build makes rs_decoder.h with `-S` from lib/reed_solomon.c and
    #includes it in boot/i386/pc/startup_raw.S, so with tcc that file was empty. Fix: `-S`
    compiles as `-c` does (the asm statements are assembled now) and then writes the
    object as assembler source: each SHF_ALLOC section with its flags, type and alignment,
    a label at its start (`.Ltcc.sec.N`, the target of section-relative relocations), the
    symbols as labels with `.globl`/`.weak`/`.hidden`/`.type` and `.size` after the label
    (tcc's `.size` needs the symbol), a local name used twice (static variables of two
    functions) with `.N` appended, the bytes as `.byte` lines, NOBITS as `.zero`, and each
    relocated field as `.long`/`.quad`/`.word`/`.byte` of its symbol and addend (`-.` for
    the PC-relative ones, `@GOTPCREL`, `@GOTOFF`, `@GOT` for those); absolute and common
    symbols at the end. The addend includes the value in place also for RELA, because
    tcc's own linker adds that and tcc leaves offsets there (each .eh_frame FDE's function:
    the first version pointed every FDE at the first function, and the GNU ld round trip
    did not see it, since GNU ld ignores those bytes). A PC-relative field to a global
    symbol of the same section is written `sym@PLT+addend`: as `sym-.` both assemblers
    resolve it and drop the relocation. After the object, the asm statements' text, as
    before, in a `/* */` comment (a `*/` in it gets a space): the kernel's sed takes the
    `.ascii "->..."` lines wherever they are, and assemblers skip it. tcc.c reaches the
    printer through tcc_output_file(), since dlltest links tcc.c against the shared
    libtcc. With it, tcc's assembler gets `sym@GOTPCREL` (x86_64; `.long` and `%rip`
    operands, R_X86_64_GOTPCREL with the addend GNU as gives; GNU as uses
    REX_GOTPCRELX for a `mov`, a relaxation hint) and `.long sym@PLT`, now a PC-relative
    PLT32 on both arches, as with GNU as (before, the suffix was ignored and the field was
    an absolute address). TLS relocations are not written (an error names the type);
    `-S` without `-o` still writes to stdout. Verification: an object comparator
    (per section the bytes with relocated fields blanked, and each relocation as offset,
    size, PC-relative or not, target and full addend, a local target as section + value)
    finds the `-S` output assembled by GNU as and by tcc equal to the `-c` object for 174
    of the 177 tests2 files that compile on x86_64 and 176 of 179 on i386 (the rest: the
    two TLS tests, and 188's 16-bit jump to a global label, which has no `@PLT` form and
    gets resolved); GRUB's reed_solomon.c (`-Os -mregparm=3 -DSTANDALONE`, i386) the same
    with both assemblers; startup_raw.S with that rs_decoder.h #included assembles with
    tcc and with gcc + GNU as, and the decoder part (grub_reed_solomon_recover up to
    grub_gate_a20) links byte-identical (elsewhere in startup_raw.S: multi-byte nops and
    `shl $1` in 3 bytes, older differences); the kernel's 8 `-S` files (asm-offsets,
    bounds, rq-offsets, devicetable-offsets on both arches) give the same `.ascii` lines in
    the same order, and asm-offsets.s and devicetable-offsets.s assembled by GNU as and by
    tcc link to the bytes of the `-c` object; 193_asm_output (two static locals of one
    name, function pointer table, string, .bss, a 64-bit value, weak and undefined weak,
    hidden, a jump table, extern data through the GOT, a global asm label, `*/` in asm
    text, an asm-offsets line; run from its .s with tcc, assembled by GNU as too on both
    arches; the program output equals gcc's) on x86_64 and through build/i386/musl-tcc;
    160_asm_offsets now prints the asm text from the comment, unchanged; `make test` ALL
    TESTS PASSED (cross compilers included); `make -C tests asmtest` the same 6 lines.

154. 2026-11-28, COMMITTED (patches/tinycc/compatibility/0183, test 0184 =
    tests2/194_i386_mrtd), `tccgen.c` (norm_funcall(), merge_funcattr(),
    is_compatible_func(), parse_attribute(), post_type(), the pointer case after the
    declarator), `libtcc.c`, `tcc.h`. Problem: GRUB's i386-pc code is built with
    `-mrtd -mregparm=3`, and tcc ignored `-mrtd` (an unsupported option): with it the
    callee pops its stack arguments, which only matters for functions with more than three
    word-sized arguments, so tcc's callers of GCC-built code (and the reverse) would leave
    the stack wrong. Looking at it showed a second difference: tcc read `cdecl` like
    `regparm(0)`, arguments on the stack, while for GCC `cdecl` only means that the caller
    pops and the registers of `-mregparm` or `regparm(n)` stay; GRUB declares
    `int grub_setjmp (grub_jmp_buf env) __attribute__ ((cdecl, regparm (3)))` and its
    assembly reads `env` from %eax, while tcc passed it on the stack. Fix: `-mrtd`
    (`-mno-rtd`) sets a default, applied with the `-mregparm` one in post_type(): every
    function that is not variadic and not declared cdecl gets func_stdcall (callee pops,
    registers kept). The function attributes now keep three facts apart: func_cdecl (an
    explicit cdecl: the caller pops, beats stdcall and `-mrtd`), func_noregparm (an
    explicit regparm(0): no registers, beats `-mregparm`; it used to be func_cdecl, for
    the kernel's asmlinkage of fix 113 and the EFI calls of fix 146) and func_stdcall;
    norm_funcall() makes the calling convention from them, as GCC combines them, wherever
    attributes come together (an attribute list, a later declaration, an attribute after
    the declarator, also of a pointer to a function); a cdecl declaration is compatible
    with the `-mrtd` default of another one and wins. The code generator was already
    right for stdcall with regparm(n) (fix 116). Verification: a cross-call matrix (13
    functions: no arguments, 2 and 5 ints, long long, a structure argument and return
    value, variadic, cdecl, cdecl with regparm(3), regparm(0), stdcall, grub_setjmp's
    form, a call through a pointer; callees and callers each compiled by tcc and by gcc,
    linked together with musl) gives the right values in all four combinations for
    `-mrtd -mregparm=3`, `-mrtd`, `-mregparm=3`, `-mregparm=2 -mrtd` and no options, tcc's
    callers see no stack pointer drift, and the tcc callees under gcc's callers give
    exactly the gcc/gcc output (gcc -O1 defers its stack pops, so its callers show drift
    for gcc's own callees too); without the fix: wrong values and segfaults with
    `-mregparm=3`. 194_i386_mrtd through build/i386/musl-tcc (gcc -O0 gives the same
    output; wrong values and a moved stack pointer without the fix); 157 (both runs), 162,
    186, 99, 98 as before; `make test` ALL TESTS PASSED (cross compilers included; 82's
    stdcall declarations needed the merge to keep a later stdcall on non-i386 targets).
    The i386 kernel (`-mregparm=3`, asmlinkage = regparm(0)) built from scratch with it
    has a .text byte-identical to the build of the day before, and its .data differs only
    in the build time and the compiler's version string.

155. 2026-11-28, COMMITTED (patches/tinycc/compatibility/0185, test 0186 =
    tests2/195_x86_64_mcmodel_large), `x86_64-gen.c` (sym_is_far(), gen_movabs_sym(),
    load(), store(), gcall_or_jmp(), gen_opf()), `libtcc.c`, `tcc.h`. Problem: GRUB
    builds its x86_64-efi kernel and modules with `-mcmodel=large`, which tcc accepted and
    ignored: calls went out as PLT32, static data as PC32 and extern data through the GOT
    (GOTPCRELX), and GRUB's module verifier rejects any 32-bit relocation against a symbol
    of another module ("relocation 0x4 is not module-local"; 290 of the 293 modules in
    the trial, which a wrapper let through, and the trial's `#pragma GCC visibility
    push(hidden)` made the extern data PC32 instead of GOTPCRELX). Fix: with
    `-mcmodel=large` a symbol that is not static (it may be defined in another module)
    is reached through its 64-bit address, as GCC does it: `movabs $sym+off, %reg`
    (R_X86_64_64) instead of `lea sym(%rip)` or the GOT load for an address, the address
    into the result register (an integer register for a float) and the offset as
    displacement for a load, into %r11 for a store, `call *%r11` for a call, and %r11 for
    the memory operand of the SSE compare and arithmetic. Static symbols (and tcc's
    anonymous data) stay PC-relative, which the verifier accepts (GCC makes those 64-bit
    too). The SSE arithmetic emitted `f2 0f` before the REX prefix that %r11 (or any
    %r8-%r15 base) needs, an invalid encoding that took the first version's `ext_d * 2.0
    + ext_d` to 5 instead of 7.5: the REX prefix now comes between the f2/f3 prefix and
    0f (the bytes without REX are the same). The other code models are accepted as
    before. Not covered: an inline asm memory operand ("m") of a global prints as
    `sym(%rip)`; GRUB's modules have none. Verification: an extern-heavy sample gives the
    same R_X86_64_64 relocations as gcc -mcmodel=large and the same results as the
    normal model; the tests2 programs with an expect file run with `-mcmodel=large` as
    without it (139 of 151 match, the other 12 do not without it either), tcctest.c with
    `-mcmodel=large` equals test.ref; 195_x86_64_mcmodel_large (reads its own object: only
    R_X86_64_64 against the globals; GOTPCREL and PC32 without the fix); without
    `-mcmodel`, the .text of all 178 tests2 objects and tcctest.c is byte-identical to the
    previous tcc's; `make test` ALL TESTS PASSED; asmtest the same 6 lines. GRUB's
    x86_64-efi trial rebuilt from clean with it, with GRUB's own module verifier (no
    filter wrapper) and without the visibility pragma: all 293 modules verify, and the
    image boots the x86_64 kernel and initramfs on OVMF to the Autarkeia banner. The
    kernel uses `-mcmodel=kernel` (and `small` in the decompressor and EFI stub), so it
    is not affected.

156. 2026-11-28, COMMITTED (patches/tinycc/compatibility/0187, test 0188 =
    tests2/196_pragma_predefs), `tccpp.c` (pragma_next(), pragma_operator(), next()),
    `include/tccdefs.h`; and tld (tools/tld/objcopy.c, a repository change). Problem: GRUB's
    build needed three workarounds in the trial's compiler wrapper. (1) `_Pragma`: tcc -E
    stopped with "'(' expected" at GRUB's config.h `_Pragma ("GCC diagnostic ignored
    \"-Wtype-limits\"")` (in -E mode whitespace is a token, and the space before the
    parenthesis was not skipped), and in a preprocessed assembler file (boot.S includes
    config.h) `_Pragma` was not handled at all and reached the assembler ("bad expression
    syntax"); the wrapper passed `-D_Pragma(x)=` with -E. (2) GCC's integer type macros:
    config.h has `typedef __INT_FAST32_TYPE__ int_fast32_t;` (516 errors without the
    wrapper's `-D__INT_FAST32_TYPE__=int ...`); tcc defined only `__INT32_TYPE__`,
    `__INT64_TYPE__`, `__INTPTR_TYPE__`/`__UINTPTR_TYPE__` of that family. (3) `.stab` from
    `-g`: GRUB compiles with `-g` and strips its modules with `strip --strip-unneeded -K
    grub_mod_init ...`; tld's strip accepted `--strip-unneeded` and ignored it, so tcc's
    `.stab` (and any `.debug_*`) stayed, and a shim removed them by name. Fix: (1)
    pragma_operator() skips whitespace tokens, takes the raw string form of -E (quotes off,
    `\"` and `\\` unescaped) and with -E writes `#pragma <text>` on a line of its own, as
    GCC does; next() handles `_Pragma` in assembler files too. (2) tccdefs.h defines the
    rest of GCC's family for Linux targets: the exact-width, least and fast types, intmax,
    sig_atomic, char16/char32, their `_MAX__`, `_MIN__`, `_WIDTH__` and `_C()` macros and the
    missing `__SIZEOF_*__` (not `__SIZEOF_FLOAT80__`/`__SIZEOF_FLOAT128__`: tcc has no such
    types), with GCC's values for LP64 (fast16/32 = long) and ILP32 (= int); other systems
    differ (FreeBSD's fast types are int on 64-bit too) and are left as they were. (3) tld
    strip `--strip-unneeded` removes the debug sections (`.stab*` included) and the local
    symbols that no remaining relocation uses (section symbols stay), `-K/--keep-symbol`
    keeps a symbol, and a relocation section now goes with the section it relocates
    (`.rela.stab`; before, it stayed with sh_info 0, also after `--strip-debug`). Not
    changed: `__GNUC__`. GRUB stops without it (safemath.h: "gcc 5.1 or newer or clang
    8.0 or newer is required"), but tcc does not claim to be GCC by default: every
    userland build would read its headers differently. GRUB's build passes
    `-D__GNUC__=15 -D__GNUC_MINOR__=3`, as the kernel's tcc-kcc does (docs/INSTALLER.md).
    Verification: tcc -E of the cases gives GCC's `#pragma` lines (except `_Pragma("once")`,
    which GCC executes and drops, and tcc writes); GRUB's boot.S assembles to its 512 bytes
    without `-D_Pragma`; the predefines checked by meaning against gcc on both arches (each
    type's size and signedness, each limit's value and type size, each width and
    `__SIZEOF_*__`, each `_C()`: 118 lines the same on x86_64 and on i386); 196_pragma_predefs
    (x86_64, i386 through build/i386/musl-tcc, and gcc: "0 wrong"; the same `#pragma` lines
    as gcc -E; it does not compile without the fix); `make test` ALL TESTS PASSED; asmtest
    the same 6 lines. tld strip on a tcc `-g` object gives GNU strip's result (debug
    sections and their relocation sections gone, the same symbols except one unused
    section symbol GNU drops, .text identical). Both kernels built from scratch with the
    new tcc and tld: vmlinux sections the same as the builds before, except the build time
    and compiler version strings in .data; vmlinux.lds, compressed/vmlinux.lds and
    realmode.bin identical, setup.bin different only in the version string and the
    payload size fields that follow from it. GRUB's x86_64-efi trial rebuilt from clean
    without the predefine, `_Pragma` and `.stab` workarounds (only `-D__GNUC__` kept): all
    293 modules verify, and the image boots the kernel to the Autarkeia banner. The first
    boot found the trial's strip shim dropping `-K`: with tld's real `--strip-unneeded`
    the static grub_mod_init/grub_mod_fini went and GRUB stopped at "grub rescue>"; the
    shim passes `-K` on now.

157. 2026-11-28, COMMITTED (patches/tinycc/compatibility/0189, test 0190 =
    tests2/197_asm_seg_default), `i386-asm.c` (asm_opcode()). Problem: a segment override
    equal to the segment the memory operand uses anyway was kept, where GNU as leaves it
    out: GRUB's relocator16.S `movb %ds:(%si), %dl` (three such lines) came out one byte
    longer each, with the same effect. Fix: before the prefix is written, the default
    segment of the memory operand is worked out as GNU as does it: %ss for a base of %bp
    (16-bit addresses: `(%bp)`, `(%bp,%si)`, `(%bp,%di)`), %ebp/%rbp or %esp/%rsp, %ds for
    every other base, an index alone, an absolute address and %rip; %r12 and %r13 take %ds
    (GNU as keeps `%ss:(%r12)`). An override equal to it is left out. lea loses its override
    in every case (GNU as drops it with "segment override on `lea' is ineffectual"; tcc
    does not warn, as -Werror would make that an error). A segment register written as a
    prefix of its own (`ds; mov (%eax), %eax`) is kept, as with GNU as.
    Verification: 52 instructions with overrides (16-, 32- and 64-bit code: each base,
    index alone, absolute, %rip, the moffs forms, lea, call/jmp indirect, cs/es/fs kept,
    explicit `ds;`/`ss;` prefixes) assemble byte-identical to GNU as with the x86_64 and the
    i386 tcc; 197_asm_seg_default (x86_64, and i386 through build/i386/musl-tcc) gives the
    same output, and without the fix 25 of its lines differ and the 64-bit check fails;
    `make test` ALL TESTS PASSED; asmtest the same 6 lines. The kernel is not affected:
    its only %ds/%ss overrides (entry_32.S `%ss:-4(%eax)`, head_32.S `%ss:early_recursion_flag`)
    are not the default segment of their operand and stay, and it has no lea with an
    override. GRUB's x86_64-efi trial rebuilt from clean: relocator16.S's three lines lose
    the 0x3e prefix (the alignment after them keeps .text at 0x19f bytes), all 293 modules
    verify, and the image boots the kernel to the Autarkeia banner (first try).
    Found on the way, not fixed (a row of the GRUB table in docs/INSTALLER.md): a plain
    number before `(%rip)` is encoded 4 less (`lea (%rip), %rax` and `lea 0(%rip), %rax`
    give `-4(%rip)`, `8(%rip)` gives 4); symbols and labels are right. Nothing built uses
    it (the kernel's UML stub has `lea 0(%rip)`; UML is not built).

158. 2026-11-28, COMMITTED (patches/tinycc/compatibility/0191, test 0192 =
    tests2/198_asm_index_only), `i386-asm.c` (parse_operand()). Problem: a memory operand
    with an index register and neither base nor displacement, `(,%esi,4)`, stopped with
    "bad expression syntax [,]": after a `(` that is not followed by a register, tcc took
    the parenthesis for the start of a displacement expression ("(\i + 12)*4(%rsi)").
    `0(,%esi,4)` worked. GNU as takes displacement 0 (SIB with no base and a 32-bit zero
    displacement). Found in GRUB's sources: libgcrypt's rijndael-vaes-avx2-i386.S `leal (,
    %ecx, 4), %ecx` and -amd64.S `leal (, %r9d, 4), %eax` (not in GRUB's build today).
    Fix: a `,` after the `(` starts the base/index part too, as a register does.
    Verification: index-only operands in 16-bit (with a 32-bit index), 32- and 64-bit code
    (scale 1, 2, 4, 8 and none, `%fs:`, an immediate store, `sym(,%esi,4)`, `%r12` as
    index, a 32-bit index in 64-bit code) and the two libgcrypt lines assemble
    byte-identical to GNU as with the x86_64 and the i386 tcc; `(,%si)` is rejected by both
    (16-bit addresses have no index-only form). 198_asm_index_only (x86_64, and i386
    through build/i386/musl-tcc) gives the same output, and does not compile without the
    fix; `make test` ALL TESTS PASSED; asmtest the same 6 lines. Only input that was an
    error before is read differently, so the kernel and the GRUB trial (which assembled
    before) are not affected and were not rebuilt.

159. 2026-11-28, COMMITTED (patches/tinycc/compatibility/0193, test 0194 =
    tests2/199_asm_global_jump), `i386-asm.c` (asm_local_sym_here(), gen_disp16(),
    gen_disp32(), asm_opcode()), `tccasm.c` (asm_pass_jump()). Problem: a jmp or jcc to a
    global label of the same section kept the long form with a relocation, where GNU as
    (without `-mshared`) resolves it and uses the 2-byte form when it fits: the kernel's
    setup header.S `die: hlt; jmp die` was `e9 fc ff` with an R_386_PC16 instead of `eb
    fd`. And the long form of a forward jump to a label of the section, local or global,
    kept a relocation for the linker, where GNU as writes the displacement. Fix: for a
    jmp, jcc, loop or jcxz (not a call), a defined global symbol of the section counts as
    one the displacement can be computed against, unless it is weak (sym->a.weak) or an
    ifunc, as with GNU as; asm_pass_jump() takes a global label defined later too (not a
    weak one), and for a jump that is long for good returns the label's offset (2), from
    the pass's predictions, which are exact in the last pass (as asm_pass_resolve() uses
    them), and gen_disp16()/gen_disp32() write that displacement. A call of a global
    symbol and a reference to a weak one keep their relocation.
    Verification: jumps to global labels (backward, forward short and long, jcc, hidden,
    function-typed, with an addend, 16-bit code) and to weak ones, calls of globals, and
    forward long jumps to local labels: bytes and relocations the same as GNU as on both
    arches. Not the same as GNU as: a `.weak` written after the jump (GNU as decides at the
    end of the file and keeps the relocation; tcc has resolved the jump by then), and
    `.type sym, @gnu_indirect_function`, which tcc's assembler ignores (an older gap; the
    symbol is NOTYPE). 199_asm_global_jump (x86_64, i386 through build/i386/musl-tcc, and
    gcc + GNU as: the same output; without the fix three jumps are long and five more
    relocations stay). 188_asm_small_pcrel's "global keeps its relocation" case was a
    `jmp`, which GNU as resolves too: it is a `call` now; 192_asm_jump_relax's jump to a
    global is 2 bytes now. `make test` ALL TESTS PASSED; asmtest the same 6 lines. Both
    kernels built from scratch with it (build/<arch>/linux-gj): the vmlinux .text, .rodata
    and .init.text are byte-identical to the builds before and .data differs only in the
    build time strings (same warnings, same objtool results); setup.bin is the same size,
    with header.S's jump 2 bytes as with GNU as and the code after it one byte earlier.
    devices-test with the new kernels and the existing initramfs: 18 checks, 0 failed, on
    x86_64 and on i386. GRUB's x86_64-efi trial rebuilt from clean: all 293 modules verify,
    and the image boots the kernel to the Autarkeia banner (first try).

160. 2026-11-29, COMMITTED (patches/tinycc/compatibility/0195, test 0196 =
    tests2/200_asm_string_operands), `i386-asm.c` (asm_opcode(), new asm_string_insn()),
    `x86_64-asm.h` (xlatb). Problem: the string instructions were accepted only without
    operands; GRUB's i386-pc cdboot.S and lnxboot.S write `lodsb (%si), %al`, and tcc
    stopped with "bad operand with opcode 'lodsb'". GNU as accepts the operands as
    documentation it checks: `lods`, `stos`, `movs`, `scas`, `cmps`, `ins`, `outs` (with
    and without size suffix) and `xlat`/`xlatb`. Fix: before the table is searched, the
    operands of these instructions are checked and dropped: a memory operand is (%si),
    (%di) or, for xlat, (%bx) without displacement, all of one address size (16, 32 or 64
    bit; 0x67 when it is not that of the code), the accumulator (%al/%ax/%eax/%rax) gives
    the size of a mnemonic without suffix and must agree with a suffix (without either, the
    size of the code, as GNU as takes it after a warning), (%dx) is the port of ins/outs;
    the segment override of the source becomes the segment prefix (none for %ds, as since
    fix 157) and that of the destination must be %es. Each operand may now carry its own
    segment override while it is parsed (movs has two); any other instruction still takes
    one at most. The no-operand path of asm_opcode() writes the segment prefix too
    (`xlat %es:(%ebx)`). `xlatb` was missing.
    Verification: 46 instructions (16-, 32- and 64-bit code, every form above, `rep`, the
    segment and address-size prefixes) assemble byte-identical to GNU as with the x86_64
    and the i386 tcc. Errors where GNU as stops too (wrong segment of the destination,
    accumulator size against the suffix, mixed address sizes, another register); tcc also
    rejects what GNU as only warns about and assembles anyway: the wrong index register
    (`lodsb (%di), %al`) and a displacement (`lodsb 2(%si), %al`). 200_asm_string_operands
    (x86_64, i386 through build/i386/musl-tcc, and gcc + GNU as: the same output; it does
    not compile without the fix); `make test` ALL TESTS PASSED; asmtest the same 6 lines.
    GRUB's cdboot.S and lnxboot.S assemble now, their `lodsb` the same as with GNU as;
    the files as a whole are not byte-identical because of another gap (a row of the GRUB
    table in docs/INSTALLER.md): a displacement or immediate that is a difference of two
    labels with a jump or an alignment between them (`movl %cs: bi_length -
    LOCAL(next)(%bx), %ecx`, `subw $(LOCAL(normalize) - start), %bx`) gets the 8-bit form
    from tcc, while GNU as, which can compute such a difference only after relaxation,
    uses the 16- or 32-bit one. Only input that was an error before is read differently,
    so the kernel and the GRUB x86_64-efi trial are not affected and were not rebuilt.

161. 2026-11-29, COMMITTED (patches/tinycc/compatibility/0197, test 0198 =
    tests2/201_asm_shift_one), `i386-asm.c` (asm_opcode()), `i386-tok.h` (sal),
    `i386-gen.c` and `x86_64-gen.c` (gen_opi()). Problem: a shift or rotate by the constant
    1 took the 3-byte form `c1 /n 01`, where GNU as and GCC use the 2-byte `d1 /n`, in the
    assembler (`shl $1, %eax`) and in both code generators (`x << 1`): GRUB's rs_decoder.h,
    which tcc makes with -S (fix 153) from its code generator's bytes, made i386-pc
    startup_raw.S one byte longer per shift. And `sal`, GNU as's other name of `shl`
    (/4), was missing ("unknown opcode"): gcc's rs_decoder.h writes `sall $9, %eax`. Fix:
    the assembler drops a count operand of constant value 1 (no symbol; `$1`, `$1+0`,
    `$(2-1)`, a `.set` symbol) before the table is searched, so the 1-operand d0/d1 entry
    takes the instruction; the code generators write `d1 /n` for a constant count of 1;
    `sal`/`salb`/`salw`/`sall`/`salq` are tokens after `sar`, which OPC_SHIFT now counts to
    8, with /4. Not the same as GNU as: a count that is a difference of labels (`shl
    $L2-L1, %eax`) is known to GNU as only after relaxation, and it keeps `c1 /n 01`; tcc
    takes `d1` (the label-difference row of the GRUB table). A shift count with a symbol
    (`shl $sym, %eax`, R_386_8) is still rejected, as before.
    Verification: shifts and rotates by 1 of every kind (registers of each size, memory,
    segment override, the 1-operand form, %cl, other counts, expressions) and sal, in 16-,
    32- and 64-bit code, byte-identical to GNU as with both tccs (except the label
    difference above); gcc's rs_decoder.h for i386-pc assembles byte-identical to GNU as;
    the code generators give `d1 e0`/`d1 e8`/`d1 f8` (and REX.W forms) for x << 1, x >> 1.
    201_asm_shift_one (x86_64, and i386 through build/i386/musl-tcc: the same output;
    without the fix it stops at `sal`); `make test` ALL TESTS PASSED (tcc compiling itself
    included); asmtest the same 6 lines; 156_codegen_arith also on i386. Changing the
    token list needs a clean rebuild of tcc (`make clean`): an object built with the old
    list made `sal` fail on x86_64 only, and `make clean` removes i386-libtcc1.a, which
    build/i386/musl-tcc links (`make i386-libtcc1.a`). Both kernels built from scratch
    (build/<arch>/linux-sh1): the same warnings and objtool results as before, vmlinux text
    9632 bytes smaller on x86_64 and 7412 on i386.
    devices-test with them: 18 checks, 0 failed, on x86_64 and on i386. GRUB's x86_64-efi
    trial rebuilt from clean: all 293 modules verify, and the image boots the kernel to the
    Autarkeia banner (first try).

162. 2026-11-30, COMMITTED (patches/tinycc/compatibility/0199, test 0200 =
    tests2/202_x86_64_mcmodel_large_asm), `tccasm.c` (parse_asm_operands()). Problem: with
    `-mcmodel=large` (fix 155) tcc's own code reaches a symbol that may be defined
    elsewhere through its 64-bit address, but an inline asm memory operand ("m", "+m",
    "=m") of such a symbol was still printed as `sym(%rip)`, with an R_X86_64_PC32, which
    GRUB's module verifier rejects for a symbol of another module. GCC loads the address,
    `movabs $sym, %reg`, and the operand is `(%reg)`. Fix: under -mcmodel=large, a
    memory operand that is a non-static, non-TLS symbol (the rule of sym_is_far()) has its
    address loaded into a register as it is parsed (the movabs of fix 155), and the
    operand is the lvalue through that register, as for `"m"(e[i])`; a static symbol stays
    PC-relative, as in tcc's code since fix 155 (GCC's large model takes those by movabs
    too). Verification: "+m", "m" and "=m" of a global int, an array element, a struct
    member and a long: no PC32 left, R_X86_64_64 only, and the results right;
    202_x86_64_mcmodel_large_asm (tcc, and gcc -mcmodel=large: the same output; without
    the fix five R_X86_64_PC32 against the globals); without -mcmodel=large the code and
    relocations are unchanged; `make test` ALL TESTS PASSED; asmtest the same 6 lines. The
    kernel uses -mcmodel=kernel and is not affected. GRUB's x86_64-efi trial rebuilt from
    clean: all 293 modules byte-identical to the build before (none has such an operand),
    all verify, and the image boots the kernel to the Autarkeia banner (first try).

163. 2026-11-30, COMMITTED (patches/tinycc/compatibility/0201, test 0202 =
    tests2/203_x86_64_asm_rip_number), `i386-asm.c` (asm_modrm()). Problem: a plain number
    before (%rip) was written as the number minus 4 (gen_addrpc32() takes its argument as
    an address relative to the field), and minus the size of an immediate after it (the
    adjustment asm_opcode() makes for a symbol): `lea (%rip), %rax` and `lea 0(%rip),
    %rax` gave -4(%rip), `testb $0x80, 4(%rip)` read its own immediate. GNU as writes the
    number as it is: it is relative to the end of the instruction already. Found in the
    kernel: arch/x86/include/asm/linkage.h defines `_THIS_IP_` as `lea 0(%%rip), %0`, used
    by local_bh_disable()/local_bh_enable(), the runtime-PM functions, the DRM and xe
    debug printers and others, which got an address 4 bytes before the instruction after
    the lea, inside the lea (it only feeds lockdep, tracing and debug output, so it named
    a place in the right function). Fix: with no symbol and no PC-relative part, the
    number is the displacement, and asm_modrm() reports no PC-relative field, so no
    immediate adjustment follows. Not the same as GNU as, and not changed (the linked
    result is the same): a label of the section before (%rip) (`1b(%rip)`, `.(%rip)`)
    keeps a relocation where GNU as writes the displacement; and GNU as takes a difference
    of labels defined later (`(.Lb-.La)(%rip)`) as an absolute address (an R_X86_64_PC32
    against *ABS*), tcc as the number.
    Verification: plain numbers (0, none, positive, negative, a .set symbol) before (%rip)
    in lea, mov, test, cmp, movw, jmp and call, with and without an immediate after them:
    byte-identical to GNU as; symbols, sym+N and @GOTPCREL unchanged. 203_x86_64_asm_rip_number
    (tcc, and gcc + GNU as: the same output; without the fix `lea (%rip)` gives -4 and the
    test reads the immediate); `make test` ALL TESTS PASSED; asmtest the same 6 lines. The
    x86_64 kernel built from scratch (build/x86_64/linux-rip): the same warnings, vmlinux
    .text differs from the build before in 752 bytes, the displacements of the 188
    `_THIS_IP_` leas (fc ff ff ff -> 00 00 00 00), .init.text identical. devices-test with it: 18
    checks, 0 failed. The i386 kernel has no %rip. GRUB's x86_64-efi trial rebuilt from
    clean: all 293 modules byte-identical to the build before, all verify, and the image
    boots the kernel to the Autarkeia banner (first try).

164. 2026-11-30, COMMITTED (patches/tinycc/compatibility/0203, test 0204 =
    tests2/204_asm_late_difference), `tcc.h` (ExprValue.late, Section.asm_frags),
    `tccasm.c` (asm_frag_mark(), asm_sym_frag(), the label and .set definitions, the
    expression parser, .align/.org, the pass rollback), `i386-asm.c` (parse_operand(),
    imm_truncated(), asm_modrm(), the jumps). Problem: an immediate or displacement that
    is a difference of two labels got the 8-bit form from tcc whenever the value fitted;
    GNU as computes such a difference while it parses only when both labels are defined
    and no variable-size item (one of its relaxed frags) lies between them, and otherwise
    takes the full immediate or displacement: GRUB's i386-pc lnxboot.S `subw
    $(LOCAL(normalize) - start), %bx` is 81 /5 imm16 with GNU as, 83 /5 imm8 with tcc;
    cdboot.S `movl %cs: bi_length - LOCAL(next)(%bx), %ecx` disp16 against disp8;
    relocator16.S `add $(LOCAL(cont0) - LOCAL(base)), %rax` imm32 against imm8. Fix: a
    count of variable-size items per section (a direct jmp or jcc, also to an absolute
    address; an alignment of more than 1; a .org), saved and restored with the assembler
    passes; each label keeps the count of its section where it is defined. A difference
    is 'late' when it involves a label defined later (asm_pass_resolve(), also the
    deferral of pass 1) or two labels with different counts, and 'late' propagates
    through the operators; a .set symbol whose value is a late difference makes its uses
    late, as GNU as keeps it symbolic. A late value loses the sign-extended imm8 forms
    (83, 6a, 6b), the 8-bit and the omitted displacement, and the shift-by-1 form of fix
    161. Not counted, as with GNU as: a call, loop/jcxz, an indirect jmp, .fill/.space, a
    .balign 1. And `.org new, fill` (GNU as's fill byte) was rejected ("end of line
    expected"): it pads with that byte now.
    Verification: 49 lines (each kind of item between, forward and backward, same label,
    immediates of add/push/imul/shl, displacements, .set, 16-bit code) byte-identical to
    GNU as with both tccs; GRUB's cdboot.S and lnxboot.S assemble byte-identical to gcc +
    GNU as now, boot.S, diskboot.S and pxeboot.S link to the same images, relocator64.S
    and relocator_asm.S assemble identically; relocator16.S and relocator32.S differ only
    in alignment padding (a row of the GRUB table: GNU as pads code with multi-byte NOPs,
    `0f 1f 00`, `66 90`, tcc with 0x90; it also does so for an explicit 0x90 fill).
    204_asm_late_difference (x86_64, i386 through build/i386/musl-tcc, and gcc + GNU as:
    the same output); `make test` ALL TESTS PASSED; asmtest the same 6 lines. Not the same
    as GNU as (the linked result is the same): a forward call to a local label keeps a
    relocation, which GNU as resolves. Both kernels built from scratch
    (build/<arch>/linux-frag): vmlinux .text, .init.text and .rodata byte-identical to
    the builds before, realmode.bin identical, setup.elf the same code (setup.bin only in
    the build time fields); the kernel has no instruction with such a value.
    GRUB's x86_64-efi trial rebuilt from clean: only relocator.mod changed (relocator16.S
    and relocator32.S), the other 292 modules and kernel.img byte-identical; all verify,
    and the image boots the kernel to the Autarkeia banner (first try).

165. 2026-11-30, COMMITTED (patches/tinycc/compatibility/0205, test 0206 =
    tests2/205_asm_nop_padding), `i386-asm.c` (new asm_gen_nops()), `tccasm.c` (the
    alignment directives, asm_parse_directive() as a wrapper that tracks data, the pass
    snapshot), `tcc.h` (Section.asm_data_end). Problem: alignment padding in code was a
    run of 0x90, where GNU as writes the nops of its default tuning: GRUB's relocator16.S
    and relocator32.S were the only GRUB assembler files not byte-identical to GNU as's
    after fix 164. GNU as's padding, measured for 1 to 300 bytes in each code mode (897
    paddings) and in the edge cases: in a 64-bit object the long nops `0f 1f ...` of up to
    11 bytes, also in its .code32 parts; in a 32-bit object lea nops (`8d 76 00`, `8d 74
    26 00`, ... up to 8 bytes); in 16-bit code nops up to 5 bytes (`89 f6`, `8d 74 00`,
    ...); the remainder first, then the longest; from 8 longest nops on with the long
    ones (88 bytes) and from 3 with the others (24 and 15 bytes) a jmp over the rest first,
    `eb rel8` up to 129 bytes, then `e9 rel32` (`66 e9 rel32` in 16-bit code). When the
    last thing put into the section before the alignment was data (.byte, .ascii, .fill,
    .skip ...), not an instruction, GNU as starts with a one-byte nop (labels, other
    sections, other alignments, .org and fills of another byte keep that state). An
    explicit 0x90 fill pads with these nops too; another fill byte is written as it is.
    Fix: asm_gen_nops() writes that padding; the directive wrapper records in each section
    where its last data directive ended (saved and restored with the assembler passes).
    Not changed: the padding of a C function with an aligned attribute (gen_fill_nops()).
    Not the same as GNU as, kept: for a padding of 130 bytes or more in 16-bit code GNU
    as leaves out the 66 of `66 e9 rel32` when the file leaves 16-bit code later (the
    jump then lands 2 bytes short); tcc always writes 66 e9.
    Verification: the 897 paddings and 19 edge cases byte-identical to GNU as with both
    tccs; GRUB's relocator16.S, relocator32.S, relocator64.S and relocator_asm.S assemble
    byte-identical to gcc + GNU as now. 205_asm_nop_padding (x86_64, i386 through
    build/i386/musl-tcc, and gcc + GNU as: the same output; without the fix 29 of the 31
    cases differ); `make test` ALL TESTS PASSED; asmtest the same 6 lines. Both
    kernels built from scratch (build/<arch>/linux-nop): the same sizes, warnings and
    objtool results; vmlinux .text differs from the builds before in 907 bytes on x86_64
    and 144 on i386, .init.text in 11 and 3, all of them 0x90 runs of alignment padding
    that became GNU as's nops (i386 .rodata also in the build-ID note and 3 padding bytes
    of the embedded vDSO); devices-test: 18 checks, 0 failed, on both. GRUB's x86_64-efi
    trial rebuilt from clean: one of its 293 modules and kernel.img changed, all verify,
    and the image boots the kernel to the Autarkeia banner (first try).

166. 2026-11-30, COMMITTED (patches/tinycc/compatibility/0207, test 0208 =
    tests2/206_short_wchar), `libtcc.c` (-f option table), `tcc.h` (short_wchar), `tccpp.c`
    (tcc_predefs()), `tccgen.c` (unary() TOK_LCHAR/TOK_LSTR, the string initializer). Problem:
    `-fshort-wchar` was accepted and ignored, and wchar_t stayed 4 bytes; the Linux kernel passes
    it for every file (Makefile: KBUILD_CFLAGS, and the EFI stub's own flags), because UEFI's
    strings are UCS-2: `static const efi_char16_t apple[] = L"Apple"` gave 4-byte characters
    in a u16 array ("assignment makes integer from pointer"), the stub compared the firmware's
    load options against a UCS-4 L"initrd=", asked the firmware for variables by UCS-4 names
    (L"SecureBoot"), and the kernel's EFI runtime code (CONFIG_EFI) had the same strings. Also a
    narrow literal after a wide one (`L"" CONFIG_CMDLINE` in the stub's file.c, which C joins
    into one wide string) was appended as its raw bytes. Fix: with -fshort-wchar, a wide literal
    has unsigned short elements (2 bytes; the tokens keep their nwchar_t values and are stored at
    the array's element size), an array of 16-bit integers takes such a literal as its
    initializer, L'x' is an unsigned short, and __WCHAR_TYPE__ (unsigned short), __WCHAR_MAX__
    (0xffff), __WCHAR_MIN__ (0), __WCHAR_WIDTH__ (16) and __SIZEOF_WCHAR_T__ (2) are GCC's; the
    concatenation widens a narrow piece that follows a wide one. Without the option nothing
    changes. Verification: 206_short_wchar (x86_64, i386 through build/i386/musl-tcc, and gcc
    -fshort-wchar: the same output; without the fix the arrays have 4-byte characters and tcc
    warns); without the option the default sizes as gcc's; `make test` ALL TESTS PASSED; asmtest
    the same 6 lines. The EFI stub's wide-string warnings (assignment from incompatible pointer type, makes integer from pointer) are gone.
    Both kernels built from scratch with it and the EFI stub (build/<arch>/linux-efistub): 32
    warnings fewer on each, the same objtool results; devices-test 18 checks, 0 failed, on
    x86_64 and i386; the x86_64 kernel boots from OVMF as \EFI\BOOT\BOOTX64.EFI with no boot
    loader (a test build with a built-in command line: the stub loads initrd= from it) through
    its initramfs to the Autarkeia banner, and through the tcc-built GRUB x86_64-efi as well.

167. 2026-11-30, COMMITTED (patches/tinycc/compatibility/0209, test 0210 =
    tests2/207_asm_set_alias), `tccasm.c` (set_symbol(), new asm_alias_record() and
    asm_retarget_aliases()), `tccelf.c` (tccelf_end_file()), `tcc.h`. Problem: `.set a, b` with b
    not defined (yet) left a as an undefined symbol of its own, and a reference to a as a
    relocation against a, which nothing defines; GNU as makes a another name of b, and the
    relocation is against b plus the offset. The kernel's x86 boot header (arch/x86/boot/header.S,
    without CONFIG_EFI_MIXED) has `.set pecompat_fstart, setup_size`, setup_size a symbol of
    setup.ld, after the PE section table that uses it: with the EFI stub the setup link failed
    with "undefined reference to `pecompat_fstart'". And when b had only been named so far (no
    ELF symbol yet), the .set made a an absolute symbol of the offset alone, a wrong value. Fix:
    such a .set gives b an undefined ELF symbol if it has none, leaves a undefined and records
    the alias; at the end of the file (tccelf_end_file(), before the local labels are
    resolved) the relocations against a local alias become relocations against b with the
    offset added (r_addend, or the field itself on i386), whether b is defined later in the file
    or not at all, and a is left as a local absolute symbol. A global alias is left as it was.
    Verification: uses before and after the .set, with an offset, in 32- and 16-bit fields, and
    a target defined later: linked, the same bytes as GNU as's object; 207_asm_set_alias
    (x86_64, and i386 through build/i386/musl-tcc: the same output, values as with gcc + GNU
    as); `make test` ALL TESTS PASSED; asmtest the same 6 lines.
    With it the kernel's setup links (header.S) and the x86_64 kernel with the EFI stub boots
    from UEFI firmware (fix 166's verification).

168. 2026-11-30, COMMITTED (patches/tinycc/bugfixes/0211, test 0212 =
    tests2/208_link_section_flags), `tccelf.c` (tcc_load_object_file()). Found by Michael
    Ackermann's acceptance test of the 162-patch series on tinycc-devel (2026-11-29): linux-tcc
    (the 2.4 kernel of tccboot, built and linked by i386-tcc with Kbuild.sh from
    codeberg.org/aggi/linux-tcc) linked but hung at a blinking cursor after isolinux. His
    sort_sections() debug output showed .setup.init and .initcall.init without SHF_ALLOC and
    without a name in the output (class 0x950), so they were left out of the image and no
    initcall ran. Problem: the tcc linker gave a merged output section the flags of the first
    object that had it and never added those of later inputs; since the kernel .S
    compatibility commit (0056) the assembler gives `.section <unknown name>` without a flags
    string GNU as's default, no flags (upstream tcc made it SHF_ALLOC), so one such object early
    in the link order made the whole section non-allocated, C data included. Fix: like GNU ld,
    each input section ORs its SHF_ALLOC/SHF_WRITE/SHF_EXECINSTR into the output section.
    Verification: an asm object with a flag-less `.section .initcall.init` linked before a C
    object with __initcall/__setup data: .initcall.init was missing from the output, now it is
    there (WA) with the data; 208_link_section_flags (the same with __start_/__stop_ symbols,
    run); `make test` ALL TESTS PASSED. Not verified: the linux-tcc boot itself (Kbuild.sh not
    run here); the Autarkeia kernels are linked by tld, not by this code.

169. 2026-11-30, COMMITTED (patches/tinycc/compatibility/0213, test 0214 =
    tests2/209_asm_x87_u_output), `i386-asm.c` (asm_compute_constraints(), asm_gen_code()).
    Found by the same acceptance test: libcaca 0.99beta20's dither.c failed with "asm constraint
    'u' is only supported for inputs" (its configure now finds fldln2, which old tcc failed).
    Problem: "u" (st(1)) was accepted as an input only; GCC also takes "=u" beside "=t"
    (fxch, fsincos, fyl2x pairs). Fix: the outputs are stored in two passes, the "=u" ones
    after an fstp %st(0) has made st(1) the top; the pops at the end count that fstp. Verification:
    209_asm_x87_u_output (fxch swap three times in a row, so a leftover x87 level would show;
    fsincos) the same output as gcc on x86_64 (long double) and through build/i386/musl-tcc
    with long double and with float; `make test` ALL TESTS PASSED. libcaca itself not built here.

170. 2026-11-30, COMMITTED (patches/tinycc/bugfixes/0215, test 0217 =
    tests2/210_link_nobits_progbits), `tccelf.c` (tcc_load_object_file()). BACKPORT of one line
    of upstream mob 79ba990 (grischka, 2026-11-27, after our base e23dabed). Problem: linux-tcc
    (Kbuild.sh, codeberg.org/aggi/linux-tcc) did not link with our series: "mpparse.c.o: section
    type conflict: .data.init 08 <> 01" (Michael Ackermann saw it at e23dabed too). mpparse.c's
    only __initdata is uninitialized ("static ... translation_table[] __initdata;"), so its
    .data.init is NOBITS, the other objects' PROGBITS. Fix (upstream's): a NOBITS input
    section goes into a PROGBITS output one of the same name as zeroed bytes. Verification:
    210_link_nobits_progbits (initialized data in one object, a zero table in another, same
    section, linked and run); `make test` ALL TESTS PASSED; linux-tcc links (below).

171. 2026-11-30, COMMITTED (patches/tinycc/bugfixes/0216), `tccelf.c` (sort_sections()).
    BACKPORT of upstream mob 79ba990 ".text first (for i386 linux kernel)". Problem: linux-tcc
    is linked with -static -Wl,-Ttext,0xc0100000 -Wl,--oformat,binary and starts at the first
    byte, which must be its startup code in .text. Fix (upstream's): in a static link the code
    sections sort first and tcc's standard sections are not moved after the others. This changes
    the layout of every static link (all of the Autarkeia userland). Verification: `make test`
    ALL TESTS PASSED; static musl hello on x86_64 and i386 (.text .init .fini first, then
    .data.ro); a static musl tcc built by tcc compiles and runs a program. Not rebuilt: the
    guest system and its devices-test.
    With 168 + 170 + 171, src/tinycc alone builds linux-tcc with its Kbuild.sh (paths only
    changed: build/linux-tcc-tools/mkdriver.sh) and the ISO boots in QEMU to the test init
    ("LINUX-TCC-INIT: userspace init is running (pid 1)", ext2 initrd: his DEBUG config has no
    romfs); with 168 reverted it hangs with no serial output, as he reported.

REBASE 2026-12-01: the series moved from tinycc mob e23dabed to mob 79ba990 (2026-11-27, 35
upstream commits: Christopher Bazley's qualifier work and typeof_unqual, grischka's "i386: fix
linux kernel build", Michael Ackermann's commits taking our 0061, the restrict and bcheck
reverts, PT_GNU_STACK). 217 patches became 213 before the new fixes: dropped 0001
(lib/Makefile bcheck_run.o, which 79ba990 removed), 0061 (an initialized definition after a
tentative one in a named section: upstream 857cbeb/49ed952 reuse the tentative address), 0215
and 0216 (the backports of fixes 170-171, empty on top of the upstream code); 0008
(typeof_unqual) reduced to the one spelling mob lacks, __typeof_unqual; conflicts resolved by
hand in 0007 (__auto_type next to typeof_unqual), 0013 (cast to union next to
has_const_member), 0030 (our section-flags OR, upstream's debug comment kept), 0034 (register
variables: "register" keeps ad->a.regvar, auto/restrict skip, restrict support being reverted
upstream) and 0056 (the GNU as section defaults instead of upstream's ".text*" special case,
which they cover). The exported series applies onto 79ba990 and gives the same tree; `make
test` ALL TESTS PASSED. scripts/export-patches.sh now keeps each patch's category by its name
instead of its position (a dropped patch shifted every category after it).

172. 2026-12-01, COMMITTED (patches/tinycc/compatibility/0214), `x86_64-asm.h`, `i386-asm.c`
    (asm_opcode()). Problem: Linux master's lib/crypto/x86/aes-aesni.S uses SSE4.1's pblendvb:
    "unknown opcode 'pblendvb'". Fix: pblendvb, blendvps and blendvpd (66 0F 38 10/14/15), the
    mask in the implicit %xmm0, also written as the first of three operands like sha256rnds2.
    Verification: the same bytes as GNU as for register, memory and %xmm8-15 forms on x86_64
    and i386; forms in tests/asmtest.S; `make test` ALL TESTS PASSED.

173. 2026-12-01, COMMITTED (patches/tinycc/compatibility/0215), `tccasm.c` (asm_expr_unary()).
    Problem: aes-ctr-avx-x86_64.S has ".if !\final": "bad expression syntax [!]". Fix: "!" is
    GNU as's logical not (0 or 1) beside unary - and ~. Verification: .if !0/!1/!7 in a macro,
    !0, !5, !!3, -!0, ~!0, !(2-2)+4: the same bytes as GNU as; a case in tests/asmtest.S.

174. 2026-12-01, COMMITTED (patches/tinycc/bugfixes/0216, test 0217 =
    tests2/211_asm_jump_relax_passes), `tccasm.c` (asm_pass_jump()). Problem: a forward jump's
    distance was the target's address in the previous pass minus the jump's end in this pass;
    when jumps before it had grown in this pass, a jump 9 bytes ahead measured -132 and became
    long for good (aes-ctr-avx-x86_64.S: 7 bytes more than GNU as, found by comparing the whole
    .text). Fix: the distance of the previous pass, the target then minus the jump's own end
    then (recorded per jump); the emitted displacement is the current one. Verification: 60 jcc
    that turn long in the third pass then a jmp 2 bytes ahead: the old tcc makes it long, now
    short as GNU as (test 211); both kernel crypto files byte-identical to GNU as; `make test`.

175. 2026-12-01, COMMITTED (patches/tinycc/compatibility/0218), `i386-asm.c`, `x86_64-asm.h`.
    Problem: Linux master moved the AES CTR/XTS code into lib/crypto, built for every x86_64
    kernel (CRYPTO_LIB_AES_ARCH is forced for x86, Wi-Fi's CCMP selects CRYPTO_LIB_AES_CTR);
    its aes-ctr-avx-x86_64.S and aes-xts-avx-x86_64.S assemble each function for xmm (AVX),
    ymm (VAES + AVX2) and zmm (VAES + AVX-512): "bad operand with opcode 'vaesenc'", then zmm
    and mask registers tcc did not know. Fix: %zmm0-31, %xmm16-31, %ymm16-31, %k0-7 (OP_ZMM,
    OP_KREG); the {%kN} and {z} decorations; a VEX entry is EVEX-encoded when an operand is
    zmm, a register is above 15 or a mask is given (EVEX.L'L, R', V', X for a register r/m,
    aaa, z), with W = 1 for the entries marked OPC_EW1 (vpaddq, vpsllq, vpsrlq); disp8*N by
    tuple type (Full; T4 for vbroadcasti32x4; OVM for vpmovzxbq); VAES and VPCLMULQDQ on ymm
    and zmm; new entries vpxord/q, vmovdqu8/64, vmovdqa64, vbroadcasti32x4, vpbroadcastq from
    a 64-bit register, kmovq; a register move whose source needs VEX.B takes the store opcode
    to fit the 2-byte VEX prefix, as GNU as does; the template operand type field is 7 bits
    (it was masked to 5, the composite types now go past 31). Verification:
    build/avx512/check.py assembles each of the 723 distinct vector/mask lines of GNU as's
    disassembly of both files with tcc and GNU as: all identical; each whole .text identical
    (7000 and 6578 bytes); 33 forms in tests/asmtest.S; `make test` ALL TESTS PASSED.
    With 172-175 and tld's objcopy --dump-section (Kbuild's modules.builtin.modinfo since 7.4)
    Linux master 19cc08c1 (7.4.0-rc5) builds with tcc, with musl, busybox, nnn and linux-firmware at
    their branch heads too: devices-test 18 checks, 0 failed, on x86_64 and on i386.

176. 2026-12-01, COMMITTED (patches/tinycc/bugfixes/0219, test 0220 =
    tests2/212_overflow_bitfield), `include/tccdefs.h` (__builtin_add_overflow,
    __builtin_sub_overflow, __builtin_mul_overflow of fixes 9 and 82). Problem: the macros copy
    each operand into a variable of `__typeof__(a)`; since mob 79ba990 tcc stops at typeof of a
    bit-field ("typeof applied to a bit-field", as gcc does for typeof itself), while GCC's
    builtins take bit-field operands: GRUB 2.14's font.c, `grub_mul (glyph_id->ncomb, 2, &max)`
    with `ncomb` a 26-bit field, stopped the i386-pc GRUB build. Fix: the copies take the
    promoted type, `__typeof__((a) + 0)`, which holds every value of the operand (the builtins
    compute in infinite precision, so only the value matters). Verification: test 212
    (26-bit and signed 5-bit fields, unsigned char, a product that overflows) gives gcc 15.3's
    output on x86_64 and i386 and fails on the old tcc; `make test` ALL TESTS PASSED; GRUB
    i386-pc builds again and boots.

177. 2026-12-01, COMMITTED (patches/tinycc/compatibility/0221, test 0222 =
    tests2/213_link_allow_multidef), `libtcc.c` (tcc_set_linker()), `tccelf.c` (set_elf_sym()),
    `tcc.h` (TCCState.allow_multidef). Problem: git 2.56's `make all` builds the oss-fuzz programs,
    which link with `-Wl,--allow-multiple-definition` (main and cmd_main are defined in an object and
    again in libgit.a): "unsupported linker option '--allow-multiple-definition'". Fix: the option,
    and GNU ld's alias `-z muldefs`; a global definition of a symbol already defined is ignored
    (the first one in link order is used, as with GNU ld) instead of "link symbol 'x' defined
    twice"; the error stays without the option. Verification: test 213 (a function and a variable
    in three objects and an archive member pulled in for another symbol; the first definition in
    each of two link orders; the old tcc: "unsupported linker option", and "defined twice" without
    it); `make test` ALL TESTS PASSED; git 2.56.1 `make all` links.

178. 2026-12-07, COMMITTED (patches/tinycc/bugfixes/0223, test 0224 =
    tests2/214_local_typedef_fnptr), `tccgen.c` (parse_btype(), the typedef name). Found by
    Michael Ackermann's second acceptance test on tinycc-devel: with the series, linux-tcc (the
    2.4 kernel built by Kbuild.sh) oopsed as soon as busybox 1.2.2.1 ran as init ("NULL pointer
    dereference at virtual address 00000008", "Attempted to kill init"). Reproduced here with
    musl 1.1.24 + busybox 1.2.2.1 built by i386-tcc (build/bb24): any musl program crashed the
    kernel built by our tcc on its first printf, a gcc-built one too, and ran on the kernel built
    by mob; the oops was in tty_write()+0x11 from sys_writev() (musl writes stdout with writev;
    the earlier test init used write). sys_writev() has do_readv_writev() inlined (fix 120: a
    constant argument its body tests), whose `typedef ssize_t (*io_fn_t)(...)` of block scope
    declares `io_fn_t fn`: the call through fn passed file, buf and len in %eax/%edx/%ecx, and
    tty_write() read them from the stack. Problem: a typedef name gave the declaration its
    symbol's attributes with sym_to_attr(), the function attributes f included; a typedef keeps
    its function attributes on its function type (decl()), and the f of its own symbol shares the
    storage of sym_scope, so a typedef of block scope gave its scope level as a calling
    convention (265: stdcall; deeper in an inlined body: regparm). Mob ignores ad.f for a pointer
    declarator; type_decl() of fixes 146 and 154 (a convention after a function pointer's declarator goes
    to the pointed function type) moved it there, and the same type gave "assignment from
    incompatible pointer type" and "pointer type mismatch in conditional expression". Fix: a
    typedef name merges only the symbol attributes (merge_symattr()). Verification: test 214 (the
    inlined body with the conditional of two function pointers, and a typedef two blocks deep;
    the old tcc: wrong result and a segfault on i386, the warnings on x86_64); `make test` ALL
    TESTS PASSED; linux-tcc rebuilt: no "pointer type mismatch" warnings left in its build log,
    musl programs (gcc- and tcc-built) and busybox as init run, no oops.

179. 2026-12-07, COMMITTED (patches/tinycc/bugfixes/0225, test 0226 =
    tests2/215_unsigned_char_const), `tccpp.c` (parse_string()). Found while reproducing 178: the
    busybox 1.2.2.1 built by i386-tcc ran, but its ash expanded no variable ("x=5; echo x=$x"
    printed "x=x=", "$((2+3))" garbage), on the host kernel too; the same busybox built by gcc was
    right, and ash.o alone made the difference. A mob bug, not of the series (mob 79ba990 gives the
    same ash). Problem: busybox builds with -funsigned-char, and tcc gave a one-character constant
    the value of the host's signed char: '\201' (ash's CTLVAR) was -127, so a char holding 0x81
    (129) never compared equal to it; GCC gives 129 with -funsigned-char (and on the targets whose
    char is unsigned). Fix: a one-character constant is masked to 0-255 when char is unsigned (in
    #if too; multi-character and wide constants unchanged). Verification: test 215 (the constant,
    '\377', a compare, a marker count, a case label, #if: the same output as gcc
    -funsigned-char; mob: -127, -1, 0, 0, default, negative); `make test` ALL TESTS PASSED; that
    ash prints "x=5" and 5.

180. 2026-12-07, COMMITTED (patches/tinycc/bugfixes/0227, test 0229 =
    tests2/216_asm_x87_pops), `i386-asm.c` (asm_gen_code()). Found checking Michael Ackermann's
    libcaca report (I a) after fix 169: libcaca 0.99.beta20 built by i386-tcc (configure finds
    fldln2, HAVE_FLDLN2) dithered every picture to the same blank canvas, for any gamma; gcc's
    build and tcc's with the x87 asm turned off were right. A bug of the series (fixes 52 and 90;
    mob has no "t"/"u"). Problem: after an asm statement every clobbered x87 register cancelled
    one pop, also one with no input in it: gammapow()'s `"fldln2; fxch; fyl2x" : "=t"(logx) :
    "0"(x) : "st(1)"` (st(1) is the asm's scratch space) left logx on the stack, one level per
    call, so the gamma table (4097 calls) was NaN after 6. Fix: GCC's rule: an x87 input not tied
    to an output is popped unless its own register is clobbered; a clobber pops nothing else.
    Verification: test 216 (that statement 20 times, GCC's manual "fyl2xp1" with a clobbered "u"
    input, fscale with a "u" input kept, musl's fistpl with "st", constant inputs: values and an
    empty x87 stack after each, as with gcc, i386 and x86_64); gammapow() equals powf() over
    libcaca's table loop; libcaca's dithering with gamma 0.45 and 2.2 gives byte-identical
    canvases to gcc's build (gamma 1.0 differs by rounding: tcc, like mob, returns a float result
    unrounded in st(0), C11 6.8.6.4 allows it); musl's 39 x86 math C files compile to identical
    code; `make test` ALL TESTS PASSED.

181. 2026-12-07, COMMITTED (patches/tinycc/bugfixes/0228, test 0229), `tccasm.c`
    (parse_asm_operands()), `tccgen.c` (vfloat_const_to_mem(), from gv()), `tcc.h`. Found with
    180's test. A bug of the series (fixes 52 and 90). Problem: a floating constant as an asm
    input reached the asm's register load as an integer constant: `"0"(-0.5L)` for "=t" gave
    `xor %esp,%esp` on i386 (the code generator number of st(0) is that of %esp), and a known
    local made a constant by kval() did the same. Fix: a floating constant input is put in the
    data segment first, as gv() does it (the code of gv() moved into vfloat_const_to_mem()).
    Verification: test 216 (a literal and a known local, i386 and x86_64); `make test`.

182. 2026-12-07, COMMITTED (patches/tinycc/bugfixes/0230, test 0232 = tests2/217_ldouble_call),
    `tccgen.c` (inline_call()). Found reducing 180's test on x86_64. A bug of the series (fix 120,
    bisected to it). Problem: the result of an inlined function was loaded with RC_FLOAT for any
    floating type; a long double on x86-64 is st(0) (RC_ST0), so gv() moved it to %xmm0: `static
    long double one(long double x) { return x + 1; }` gave garbage (-nan) and left a level on the
    x87 stack per call. Fix: the register class of the type, RC_TYPE(). Verification: test 217
    (the old series: "one(9) 0" and depth errors; now gcc's output); `make test`.

183. 2026-12-07, COMMITTED (patches/tinycc/bugfixes/0231, test 0232), `x86_64-gen.c`
    (gfunc_call()). Found with 182. A mob bug (mob 79ba990 has it). Problem: a long double
    argument passed on the stack was stored with fstpt, which pops st(0), and the vpop() after it
    popped again: an x87 stack underflow per long double argument (the values stayed right, the
    stack wrapped). Fix: the value is marked as no longer in st(0) after the fstpt. Verification:
    test 217 (mob: depth errors 5); `make test` ALL TESTS PASSED.
    Also found, not fixed: the inliner of fix 120 ignores __attribute__((noinline)) (tcc parses
    __noinline__ and drops it; "noinline" is not a known attribute at all).
    Michael's I b (strace 4.5.15) is not a tcc bug: util.c includes <linux/ptrace.h> under `#if
    defined(linux) && __GLIBC__ < 2`, true with musl once the series predefines linux=1 in GNU
    mode as gcc does; the 2.4 kernel's header pulls in linux/sched.h, and gcc -m32 gives the same
    "field 'sem' has incomplete type"; -Ulinux (or -std=c99, as with gcc) avoids it.

184. 2026-12-10, COMMITTED (patches/tinycc/bugfixes/0233, test 0234 = tests2/218_rela_debug),
    `tccdbg.c` (put_stabs_r(), dwarf_reloc() and its callers, dwarf_strp(), the FDE of
    tcc_debug_frame_end()). Found while reworking the asm patches for upstream (batch25; upstream
    form: batch26). A mob bug (mob 79ba990 has it). Problem: on RELA targets (x86_64, arm64,
    riscv64) the relocated values of .eh_frame, the DWARF sections and .stab were written in place
    with addend 0. tcc's own linkers add the field and the addend, so tcc-linked programs and -run
    were right, but GNU ld reads only the addend: every FDE of an x86_64 `tcc -c` object began at
    .text+0, and gcc/ld 2.47 refused to link it (".eh_frame_hdr refers to overlapping FDEs");
    with -g the DWARF and stabs addresses were wrong too. Fix: dwarf_reloc() takes the value and
    puts it in the addend on RELA targets (field 0), in place on REL ones, as dwarf_strp() already
    did on 64-bit targets; the stabs relocation likewise. REL targets (i386, arm) are unchanged.
    Verification: test 218 (fails without the fix); objects from -g, -gdwarf, -gstabs link with
    gcc and run; gdb breaks and prints locals across two units; `make test` ALL TESTS PASSED.
    Also found, not fixed: `tcc -r a.o b.o` writes an .eh_frame GNU ld rejects (also without -g
    and before this fix); the DWARF line table ends at the start of the last function.

185. 2026-12-10, COMMITTED (patches/tinycc/bugfixes/0235, test 0236 = tests2/219_asm_mem_high_reg),
    `i386-asm.c` (subst_asm_operand()). Found while reworking fix 92 for upstream (batch27). A mob
    bug (mob 79ba990 has it). Problem: on x86_64 an "m" operand reached through a pointer whose
    address register was r8-r15 was substituted as "(%mm0)".."(%mm7)": the name came from the
    tokens of the first eight registers, and the asm was refused ("register expected"). Fix:
    "(%rN)" for N >= 8. Verification: test 219 (fails without the fix); `make test` ALL TESTS
    PASSED. Upstream form: batch27 (with %a, which the series prints elsewhere).

186. 2026-12-10, COMMITTED (patches/tinycc/bugfixes/0237, test 0238 = tests2/220_asm_mem_input_copy),
    `i386-asm.c` (asm_compute_constraints()). Correction of fix 92, found in its upstream rework
    (batch27). Problem: the word-by-word copy of an "m" input without a register for its address
    refused float inputs, and for an 8-byte input it added the word offset to the stack slot
    that holds the pointer (VT_LLOCAL), so the second word was read through the wrong pointer:
    a wrong high word on i386 (a long long probe gave 2 instead of 0x1234567). Fix: the value is
    copied with vstore() to a stack temporary of its own type (any scalar size, floats
    included). Verification: test 220 on x86_64 and i386 (fails without the fix: constraint not
    satisfied); `make test` ALL TESTS PASSED; the i386 runs of the x86 asm tests pass. Not
    re-checked: busybox's comba multiply in a full guest build (4-byte inputs, the path fix 92
    was made for, is unchanged).

187. 2026-12-10, COMMITTED (patches/tinycc/bugfixes/0239, test 0240 = tests2/221_int128_const_pow2),
    `tccgen.c` (gen_opic(), gen_cast()). Correction of fix 125 (`__int128`), found in its
    upstream rework (batch31). Problem: an `__int128` constant is held as its sign-extended low
    word, so one whose low word is 0x8000000000000000 stands for -2^63 (signed) or
    2^128 - 2^63 (unsigned), but gen_opic()'s "shifts instead of muls or divs" took it for the
    power of two 2^63: `x * (__int128)INT64_MIN` gave `0000000000000001 8000000000000000` for
    x = 3 (gcc: `fffffffffffffffe 8000000000000000`), and the unsigned / and % by it a shift and
    a mask. Also the constant path of gen_cast() converted an unsigned `__int128` constant at or
    above 2^127 to floating point as its 64-bit word (run-time conversions were already
    refused). Fix: the shortcut is not taken for an `__int128` constant with bit 63 set, and a
    conversion between `__int128` and floating point is refused for constants too, before the
    constant case. Verification: test 221 (4 of its 5 lines wrong without the fix, the
    expected output is gcc's); `make test` ALL TESTS PASSED (167_int128 included). Not
    re-checked: a kernel build (no kernel code multiplies by such a constant that we know of).

## Replacing the series with the reworked one (2026-12-11)

The reworked batches (`upstream/batch1` to `batch44` of `src/tinycc`, `docs/UPSTREAM-REWORK.md`)
became `patches/tinycc/` (269 patches). Running the old series' tests on them and then building
the whole system with them found these; fixes 188-190 are mob bugs, now batch44.

188. 2026-12-11, COMMITTED (batch44 "tccpp: a #pragma pack in a function compiled later", test
    318_pragma_pack_later), `tcc.h`, `tccpp.c` (tok_str_add_tok(), next1(), begin_macro(),
    end_macro()). Problem: the body of an inline function, and since the rework of fix 119
    (batch38) that of every unused static function, is saved as tokens and compiled later; a
    `#pragma pack` inside or around it acted when it was saved, so a struct declared in the
    body got the packing in force at the end of the file (`8 8 8` for 8, 5, 8; old series
    test 163_const_prop "pack"). The old series (0113) kept the directives in the saved tokens
    and fixed only the inside case. Fix: the saved tokens carry the pack value as they carry the
    line number (TOK_PACK next to TOK_LINENUM), and end_macro() restores the value when a saved
    string changed it (not unconditionally: a `_Pragma("pack(push, 1)")` from a macro moves the
    pack stack while the macro's string is read). Verification: test 318 (inline body, unused
    static, always_inline into a function with another pack, `_Pragma` from macros, against
    gcc's values); fails without the fix.
189. 2026-12-11, COMMITTED (batch44 "tcctools: no dependency on stdin", a case in
    245_preprocess_md), `tcctools.c` (gen_makedeps()). Problem: `tcc -c -x c - -MD` wrote
    `x.o: -`, a file named `-` as a prerequisite; gcc leaves stdin out. With the batches' `-E
    -MD` (the old series wrote no dependency file for `-E` to stdout) the kernel's
    checksyscalls.sh (`cc -E -x c - -Wp,-MMD,...`) produced one, and fixdep failed to open `-`.
    Fix: `-` is not written as a prerequisite; it stays in the list, so `-MP` still skips the
    source. Verification: 245 (`stdin.o: 245_preprocess_md.h`, as gcc); fails without the fix.
190. 2026-12-11, COMMITTED (batch44 "x86-asm: a displacement in parentheses keeps its
    PC-relative form", test 319_asm_paren_disp), `i386-asm.c` (parse_operand()). Problem: `(val -
    get)(%rcx)`, get a label of the current section, lost the PC-relative flag of the
    expression because it began with a parenthesis: R_X86_64_32S against val instead of PC32
    with the offset as addend. The kernel's compressed head_64.S (`leal rva(gdt)(%ebp)`) failed
    its `-pie` link. The old series had it in 0065, whose other parts the batch35 rework
    covered. Fix: the whole expression is kept, as without the parenthesis. Verification: 319
    on x86_64 and i386 (a load through the difference); head_64.o has the old series' bytes and
    only PC32/PLT32 relocations.

Two bugs of the rework itself (never in the old series) were fixed in their commits:
batch14's `__builtin_strlen` folding counted `"a" "" "b"` as 1 (cstr_cat() takes a length of 0
as "up to the NUL"; the kernel's MODULE_INFO static_assert in xe_module.c failed), and batch39's
known locals made `__builtin_constant_p(!(k & 2))` 1 inside a constant expression, where the
operand is none (nouveau's PUSH_ASSERT static_assert). Tests: lines in 216_builtin_strlen and
294_known_locals.

With the 269 patches: x86_64 and i386 built from clean trees (kernel, userland, X, browsers,
ISOs), `scripts/devices-test.sh` 18 of 18 on both, and the x86_64 self-hosting loop (the guest
rebuilds tcc and tld, then the kernel with them, 6092 tcc invocations; generation 2 boots), the
i386 loop as well (4851 invocations), the graphical session from both ISOs (xdm login, JWM,
mlterm with tcc, NetSurf and links -g) and `tests/netsurf/run.sh` 30 of 30 pages.
