# Reworking patches/tinycc for upstream

Plan written 2026-12-07 after Michael Matz's reply on tinycc-devel (2026-11-25).
Numbers like 0128 are the current patch numbers in `patches/tinycc/series`
(232 patches on mob 79ba990, the `base..patched` commits of `src/tinycc`; 234 since fix 184, which is batch26; 238 since fixes 185-186 from batch27).

## 1. The rules

Every patch sent upstream must meet all four:

1. **Self-contained.** One commit holds the description, the regression test and
   the fix. It builds and `make test` passes at that commit, on x86_64 and for
   i386-tcc. The test fails without the fix.
2. **One problem per patch.** One bug or one feature. No "and also" in the
   subject. Corrections to earlier patches of this series are squashed into the
   patch they correct; they are never sent as patches of their own.
3. **Upstream style.** Written like the code around it (see section 4).
4. **Correct category.** A bug of mob is a bug fix even if the kernel found it.
   A bug in code this series added is a correction (squash it), not a bug fix.

## 2. Where the series stands now

| Measure | Count |
|---|---|
| Patches | 232 |
| Test-only commits ("tests: ..., the case of the previous commit") | 70 |
| Code patches without a test in the same commit | 148 |
| Code patches with their test in the same commit | 14 |
| Patches that change lines added by an earlier patch of the series | 57 (list in 3.F) |
| Commits with a `Co-Authored-By:` line | 5 (0053, 0054, 0057, 0066, 0067), remove |
| Commits referring to "Fix N of the tinycc-os-kernel project" | many, remove |
| Subjects over 72 characters (one-sentence subjects, 0136 onwards) | most of 0136-0231 |
| Stale files in `patches/tinycc/*/` that `series` does not list | 74, deleted 2026-12-10 |

Comments: 14% of the added C lines are comments (upstream tccgen.c has 11%), so
the problem is less the amount than the kind: comments that tell the story of
the bug ("the kernel's ... failed"), cite kernel files, or restate the code.

Bisect build check (each commit built alone, x86_64 `make tcc`): see section 7.

### Patches that change code from earlier patches (from `git blame`)

These are mostly corrections. Patches marked * also change mob code and may hold
a real mob bug as well; check them on clean mob.

```
0055<-0026,0010   0057<-0054   0059*<-0051,0025,0055,0032   0062<-0059,0009,0053
0065<-0009   0067<-0056   0068*<-0045   0071<-0060,0046   0072*<-0059,0047
0073<-0008   0074<-0038   0076<-0060,0062   0077<-0059,0025   0079<-0057
0080<-0028   0090<-0059,0053   0092<-0047   0093<-0006   0096<-0032   0097<-0060
0107*<-0036,0060   0110*<-0060,0107   0113<-0034,0075   0115*<-0113
0117<-0008,0073,0036,0115   0119*<-0059,0023   0124*<-0113,0117   0125<-0124
0127<-0113   0128<-0113   0130<-0113,0115   0132*<-0071,0060,0124,0106
0134<-0059,0132,0060   0138<-0079,0057   0143<-0094,0041   0155<-0117,0115
0157<-0155,0115   0165<-0111   0167<-0115   0175<-0059,0161   0177<-0059,0055,0009
0179<-0059,0071,0054,0055   0181<-0110,0165,0111,0107   0185<-0020   0189<-0063
0191<-0059,0177,0134   0201<-0175,0195,0119,0065   0203<-0159   0211<-0072,0047
0214<-0051   0216<-0177   0218<-0059,0119   0219<-0008   0227<-0047   0230<-0115
```

## 3. What happens to each patch

The groups are in sending order. A test-only commit always goes with the fix it
tests: 0137->0136, 0140->0139, ... 0232->0230/0231. The bulk test commits
0081-0089, 0098, 0103 and 0114/0116/0118/0121/0123/0126/0129/0131/0133/0135 are
split by case, and each case goes to its fix.

### A. Real bug fixes in mob: send first (question 4 answered here)

Already in `bugfixes/` and really mob bugs:

| Patch | Bug | Notes |
|---|---|---|
| 0001 | tests/Makefile VPATH picks up generated files | |
| 0017 | swapgs table entry | |
| 0019 | plain gotos to a label also reached from cleanup scopes unpatched | |
| 0029 | function in a named section declared earlier lands in a data section | |
| 0044 | constant asm operands printed with %d (truncated) | together with the printing part of 0092 |
| 0045 | `mov $imm,%r64` with imm in 2^31..2^32-1 sign-extended | |
| 0050 | register forms of movaps/movups rejected | |
| ~~0052~~ | `$` glued into identifiers in #define bodies of .S files | already fixed in mob 79ba990: drop |
| 0064a | 64-bit addend on an immediate truncated through int | split from the .eh_frame part |
| 0075a | LABEL_GONE taken as LABEL_FORWARD: crash | split |
| 0075b | cleanup variable registered before its initializer | split |
| 0078 | static musl tcc: -run image gets a second libc | done in batch36 |
| 0091a | REX.W on lar/lsl and segment-register moves | movabs part goes to 0053 |
| 0095 | x86_64 linker: R_X86_64_8/16/PC8/PC16 | |
| 0104 | enumerator type inside its list | |
| 0106 | label symbol not defined when its address is taken after it | |
| 0108 | 64-bit register variable in an asm operand is a register pair | |
| 0109 | scalar braced initializer ending in a comma | |
| 0110 | regparm(n) together with stdcall | rewrite without 0060/0107 code |
| 0111 | calling-convention attribute after a function-pointer declarator | Matz wants this kind |
| 0120 | `##` outside a macro body in a .S file | |
| 0209 | output section flags from all input sections | |
| ~~0223~~ | block-scope typedef gives its scope as calling convention | not a mob bug (2026-12-09): correction of 0111 |
| 0225 | char constants with -funsigned-char | |
| 0228 | floating constant as asm input loaded into a wrong register | |
| 0231 | x86_64 long double stack argument popped twice | |
| 0213 | test only, for upstream's own NOBITS->PROGBITS fix | offer the test alone |

**To move from `compatibility/` or `features/` to bug fixes** (existing features
that give wrong results or reject valid code on clean mob):

| Patch | Now in | Bug |
|---|---|---|
| 0002 | compatibility | `-Wp,-MD,<file>` makes `<file>` an input file |
| 0014 | compatibility | register variable used as two operands of one asm: spurious error |
| 0016 | compatibility | array given to an "m" constraint substituted as `$arr` |
| 0070 | compatibility | `0b1010` in asm parsed by strtoull: right with glibc, wrong with musl |
| 0073a | features | symbol addends outside signed 32 bits refused on 32-bit targets |
| 0100b | compatibility | attribute before the second declarator of a declaration list |
| 0147 | compatibility | `, ## args` pastes the macro-expanded argument |
| 0153 | compatibility | `__builtin_constant_p(&obj)` / of a string literal gives the wrong value |
| 0163 | compatibility | "could not find free output register" where a clobbered register can be used |
| 0165b | compatibility | an attribute on a typedef'd function type changes the shared typedef |
| 0199 | compatibility | `N(%rip)` encoded as N-4-imm (wrong code) |
| 0207 | compatibility | `.set a, b` with b undefined: a becomes an absolute symbol (wrong output); done in batch36 |
| 0005 | compatibility | `packed` on an enum silently ignored (borderline: attribute ignored) |
| 0159 | compatibility | `.p2align 4,,7` rejected (borderline: documented argument form) |

Every item in group A must first be reproduced on clean mob with its test. If the
test passes on clean mob, the item is not a mob bug: it goes back to its group.

**Not mob bugs, although in `bugfixes/`** (corrections of this series, to be
squashed): 0032 (partly), 0065, 0067, 0076, 0077, 0080, 0090, 0096, 0097, 0107,
0216, 0219, 0227, 0230. 0128 is held (see D).

### B. Small features and GCC/GNU as compatibility: second

One patch each, with its test, fixes from later patches squashed in:

- Driver: 0002 (if not a bug), 0049 `--start-group`, 0105 `#!` files, 0136+0137 -MT,
  0221+0222 `--allow-multiple-definition`, 0205+0206 -fshort-wchar.
- Preprocessor: 0020+0185a `_Pragma`, 0101 include depth, 0112 unix/linux/i386,
  0139+0140 system-header redefinition, 0145+0146 `__VA_OPT__`, 0185b GCC
  integer-type predefines.
- C front end: 0004 builtins (bswap/object_size/...), 0006+0093 `__auto_type`,
  0007 `__typeof_unqual`, 0008+0073c+0219+0102 overflow builtins, 0012
  cast-to-union, 0015+0094 forward alias, 0021 strlen fold, 0024+0100a
  transparent_union, 0028+0080 bit-scan builtins, 0037 strcmp fold, 0043
  visibility pragma, 0069 section alignment, 0141+0142 `("str")` initializer.
- Headers: 0057+0079+0138 limits.h (one patch).
- Code generation: 0003 REX_GOTPCRELX, 0039 inline va_arg, 0038+0074b inline
  bit scans, 0064b no .eh_frame for asm-only files.
- Assembler directives: 0010 section flags M/S, 0011 .2byte/.4byte/.8byte, 0215 `!`.
- Assembler syntax: 0013 `%a`, 0022 segment prefix on a line, 0046 `@PLT`, 0161a
  `(%dx)`, 0173 `(%base,scale)`, 0187 default segment dropped, 0193 string
  instruction operands, 0195a shift by 1 = d1 and `sal`.
- Asm constraints: 0047+0211+0227 x/t/u/X and x87 rules, 0048 `=@cc`.
- New instructions, one patch per ISA group, with asmtest.S lines: 0018 (0F 01
  group, rdrand...), 0023 (three-byte maps; infrastructure, separate from the
  instructions), 0027 xsave, 0030 fsgsbase, 0051 (split: %xmm8-15 / .octa / SSSE3+
  SSE4.1 / SHA-NI), 0053+0090a+0091b lretq/movabs/ud1/sysretl, 0099 AES-NI, 0161b
  vmmcall, 0214 pblendv*.

### C. Larger features Matz said he likes: third, as small series

- **Merge of i386-asm.h and x86_64-asm.h.** Taken out of 0059 as a refactoring
  with no change in output. Ask Matz for his branch first: reuse it rather than
  compete with it.
- **-m16 and runtime .code16/32/64.** 0058, rest of 0059, 0060, 0062 (squashed),
  0175 16-bit addressing, 0076/0097 squashed in, 0171 if the passes stay.
- **Calling conventions on i386.** -mregparm (0058 part), 0107, 0110, 0165a, 0181
  -mrtd: one consistent rewrite; today four patches rework the same lines.
- **Attributes in the right place**: 0111, 0100b, 0165b (already in A).
- **VEX/EVEX.** Split 0119+0218: (1) encoding infrastructure and %ymm/%zmm/%k
  registers, (2) instruction tables. For (2), propose fewer strings (for example
  mnemonics built from the SSE name plus a `v` prefix) before sending the tables.
- **asm goto.** It is already in mob (tests2/127_asm_goto.c). Matz may mean
  something else (flag outputs 0048?): ask in the reply.

Matz did not comment on these; ask before sending: 0026+0055 GNU as macros
(0055 must be split: macro text, arguments, .irpc/.rept, register aliases...),
0071 i386 -fPIC, 0124+0125 `__int128`, 0167 ms_abi, 0183+0197 -mcmodel=large,
0054+0179 -S output. (ms_abi and -mcmodel=large are batch28; its cover mail asks.)

### D. Redesign or hold: not sent as they are

**Reworked too** (user, 2026-12-09): Matz's objections are about taking these
into mob, which this rework does not do. Every patch of group D is rewritten
like groups B and C, one fix or feature per patch with its test; the "Plan"
column below says what to look at while doing it, not that it stays local.

| Patches | Why | Plan |
|---|---|---|
| 0009, 0032 (pass part), 0062a, 0065, 0169, 0171, 0177, 0191, 0201, 0203, 0216 | multi-pass assembler: Matz rejects it | done as batch35 (2026-12-10): no one-pass form gives GNU as's bytes, so passes run only for code with labels defined later; see "batch35 findings" |
| 0132, 0134, 0195b (codegen part) | code-size relaxation: Matz doubtful | done as batch37 (2026-12-10), split in ten; 0195b went with batch9; tcc.c's i386 code 15% smaller, compile 4% slower; see "batch37 findings" |
| 0113, 0115, 0127, 0130, 0155, 0157, 0230, 0149 | constant propagation and inliner: Matz "meeh" | constant propagation (0113, 0127, 0130, 0149) done as batch39 (2026-12-11), three commits, see "batch39 findings"; the inliner (0115, 0155, 0157, 0230) done as batch40 (2026-12-11), eleven commits, see "batch40 findings" |
| 0031, 0034, 0035, 0036, 0040, 0041, 0042, 0143 | gcc -O2 dead-code behaviour the kernel relies on | done as batch38 (2026-12-11), eight commits; 0042 not needed on mob (gen_opic folds `x & 0`, `x * 0`); see "batch38 findings" |
| 0056, 0117, 0151, 0073b, 0074a, 0122 | inline memcpy/division/u64-double/shifts, string index fold | done as batch41 (2026-12-11), nine commits; see "batch41 findings" |
| 0128 | Matz: work-around; save_regs must not need to save lvalues | done as batch42 (2026-12-11): the root cause is save_lvalues() copying every lvalue on the value stack; now only the value leaving the scope, see "batch42 findings" |
| 0061, 0066 | m16-check.sh needs a kernel build tree and GCC | done as batch43 (2026-12-11): its failing cases became four fixes with tests (237, pp/27); the script stays local; see "batch43 findings" |

### E. Dropped

All test-only commits (folded into their fix), the corrections listed in 3.A
("Not mob bugs"), and 0062 (rebase fixups) once squashed.

## 4. Style rules for the rewritten patches

From mob's own code and commits:

- **Subject:** `area: short imperative`, at most about 60 characters
  (`tccgen: fix label symbol when address is taken late`). Today's subjects from
  0136 on are full sentences of 300+ characters: shorten all of them.
- **Body:** what failed (a minimal C or asm reproducer, not the kernel file), the
  cause, the fix, in a few lines. The kernel is at most one line of motivation.
  No "Fix N of the tinycc-os-kernel project", no docs/FIX-LOG.md, no
  Co-Authored-By.
- **Comments:** only what the code cannot say. No bug history, no kernel file
  names, no "as GCC does" paragraphs, no comment on every branch. Target: the
  comment density of the function you edit.
- **Code:** change the existing function instead of adding a near-copy (Matz's
  example). No new global when a field or parameter does it. Short local names,
  tcc's brace and 4-space style, no new helper used once.
- **Tests:** `tests/tests2/NNN_name.c` + `.expect` with the next free number of
  current mob (renumber when sending), expected output from gcc; assembler
  encodings as lines in `tests/asmtest.S` (compared with GNU as by `make test`).
  The test is minimal: the cases that failed, not hundreds of variations
  (0133 has 1081 lines: too big).

## 5. Work method

1. **Prepare.** Fetch current mob. Create `upstream/<topic>` branches in
   `src/tinycc` from mob, separate from `patched`. Delete the 74 stale patch
   files. Write `scripts/upstream-check.sh`: for each commit of a branch, build
   tcc and i386-tcc, run `make test`, and check that the commit's new test fails
   with the code change reverted.
2. **Rewrite one patch at a time** from group A: start from the old diff, write the
   fix again in upstream style, cut the test down, write the message. Run
   upstream-check.sh.
3. **Send in batches of 3-5 patches**, hand-written mails, smallest and clearest
   first. Suggested first batch: 0017, 0050, 0045, 0109, 0120 (small, obvious,
   assembler and parser). Second: 0019, 0075a/b, 0106, 0223 (gotos, labels,
   typedefs). Answer the discussion before sending the next batch.
4. **Bring the local series along.** When a patch is accepted in mob, update
   `sources.lock` to the new mob, drop the patch from `patched`, rebase. Squash
   test commits and corrections in `patched` too, so that the series has the
   same form as what is sent (removes about 100 commits).
5. **Track status** in a table here (patch, upstream branch, sent date, mail
   thread, result).
6. **Replace the series after the last batch** (user, 2026-12-10). Until then
   `patches/tinycc/` stays as it is, with only ports of the bugs the rework
   finds. When every patch of the series has been reworked: the stacked
   batch commits (upstream/batch1..N) become the `patched` branch of
   `src/tinycc` and are exported as the new `patches/tinycc/series` (one
   commit per fix or feature, its test inside, no test-only commits or
   corrections), the stale files go, and the whole system is verified again
   before the commit: kernel build and boot on x86_64 and i386, self-hosting,
   devices-test, the userland steps. The reworked patches do not always
   behave as the old ones (redesigns, GNU as errors such as a macro
   redefinition), so the userland may need fixes then.

## 6. Questions for the reply to Matz

- His branch merging i386-asm.h and x86_64-asm.h: can we build on it?
- "asm-gotos": asm goto is in mob already; which patch did he mean?
- The project's rule is a vanilla kernel. Say so openly: the features he does not
  want (multi-pass assembler, inliner, constant propagation) stay in the
  project's own series and are not proposed.
- Are __int128, GNU as macros, i386 -fPIC, ms_abi, -mcmodel=large, -S wanted?

## 7. Status

Rewritten patches live on branches `upstream/<batch>` of `src/tinycc`, in the
worktree `build/tinycc-upstream`; `out/upstream/<batch>/` holds the exported
patches and the mail draft. `scripts/upstream-check.sh build/tinycc-upstream`
checks every commit (build, no new warnings, i386-tcc, `make test`, test fails
without the fix).

| Batch | Old patch | Upstream commit | Test | Checked | Sent |
|---|---|---|---|---|---|
| batch1 | 0017 | x86_64-asm: fix swapgs | new 159_x86_64_asm | 2026-12-09 ok | no |
| batch1 | 0050 | x86-asm: register forms of movaps and movups | 159 + asmtest.S | 2026-12-09 ok | no |
| batch1 | 0045 | x86_64-asm: mov $imm, %r64 with imm in 2^31..2^32-1 | 159 | 2026-12-09 ok | no |
| batch1 | 0109 | tccgen: allow a trailing comma in a scalar's braced initializer | new 160_scalar_init_comma | 2026-12-09 ok | no |
| batch1 | 0120 | tccpp: "##" outside a macro body is a comment in an assembler file | new 161_asm_hash_comment (+ .S) | 2026-12-09 ok | no |
| batch1 | 0199 | x86_64-asm: a number before (%rip) is the displacement | 159 | 2026-12-09 ok | no |

| batch2 | 0019 | tccgen: patch plain gotos to a label also reached from a cleanup scope | new 162_goto_cleanup_label | 2026-12-09 ok | no |
| batch2 | 0075a | tccgen: fix crash on a goto out of a cleanup scope to a gone label | new 163_goto_gone_label | 2026-12-09 ok | no |
| batch2 | 0075b | tccgen: register a cleanup variable after its initializer | new 164_cleanup_init_goto | 2026-12-09 ok | no |
| batch2 | 0106 | tccgen: define a label's symbol when its address is taken | new 165_label_addr_gone | 2026-12-09 ok | no |

| batch3 | 0147 | tccpp: don't macro-expand the variable argument of ", ## args" | new pp/24 | 2026-12-09 ok | no |
| batch3 | 0225 | tccpp: a character constant has the value of a char holding it | new 166_unsigned_char_const | 2026-12-09 ok | no |
| batch3 | 0029 | tccgen: make a named section executable when a function is defined in it | new 167_section_func_decl | 2026-12-09 ok | no |
| batch3 | 0231 | x86_64-gen: pop a long double stack argument only once | new 168_ldouble_stack_arg | 2026-12-09 ok | no |

| batch4 | 0044 (+ printing part of 0092) | i386-asm: print constant asm operands as gcc does | new 169_asm_const_operand | 2026-12-09 ok | no |
| batch4 | 0014 | i386-asm: allow a register variable as several operands of one asm | new 170_asm_regvar_twice | 2026-12-09 ok | no |
| batch4 | 0016 | tccasm: an array given to an "m" constraint is the array object | new 171_asm_array_mem | 2026-12-09 ok | no |
| batch4 | 0153 | tccgen: __builtin_constant_p of an address is 1 only for a string literal | new 172_constant_p_address | 2026-12-09 ok | no |
| batch4 | 0002 | libtcc: accept -Wp,-MD,<file> and -Wp,-MMD,<file> | new 173_wp_md | 2026-12-09 ok | no |

| batch5 | 0104 | tccgen: an enumerator keeps the type of its expression inside the list | new 174_enum_list_type | 2026-12-09 ok | no |
| batch5 | 0100b | tccgen: allow an attribute before a declarator of a list | new 175_attr_declarator | 2026-12-09 ok | no |
| batch5 | 0091a | x86_64-asm: no REX.W on lar, lsl and segment register moves | 159 | 2026-12-09 ok | no |
| batch5 | 0095 | x86_64-link: support the 8- and 16-bit relocations | new 176_x86_64_reloc8 (+ .s) | 2026-12-09 ok | no |
| batch5 | 0209 | tccelf: an output section has the flags of all its input sections | new 177_section_flags (+ .s) | 2026-12-09 ok | no |

| batch6 | 0163 | i386-asm: reload an output pointer into a clobbered register | new 178_asm_out_reload | 2026-12-09 ok | no |
| batch6 | 0111 | tccgen: a calling convention after a function pointer declarator | new 179_fnptr_callconv | 2026-12-09 ok | no |
| batch6 | 0064a | x86_64-asm: keep the 64-bit addend of an immediate | new 180_asm_imm_addend | 2026-12-09 ok | no |
| batch6 | 0005 | tccgen: honour __attribute__((packed)) on an enum | new 181_packed_enum | 2026-12-09 ok | no |
| batch6 | 0159 | tccasm: the maximum skip of .p2align and .balign | new 182_asm_align_max | 2026-12-09 ok | no |
| batch6 | 0001 | tests: look up only sources in the source tree | none (in-tree then out-of-tree make test) | 2026-12-09 ok | no |

| batch7 | 0073a | tccgen: a symbol's addend wraps on a 32-bit target | new 183_i386_addend_wrap | 2026-12-09 ok | no |
| batch7 | 0070 | tccasm: parse binary constants without strtoull() | new 184_asm_binary_const | 2026-12-09 ok | no |
| batch7 | 0108 | i386-asm: a 64-bit register variable is a register pair | new 185_i386_asm_regvar_pair | 2026-12-09 ok | no |
| batch7 | 0110 | i386: regparm(n) together with stdcall | new 186_i386_regparm_stdcall | 2026-12-09 ok | no |
| batch7 | (new) | i386-gen: calls through a pointer to a regparm function | new 187_i386_regparm_ptr_call | 2026-12-09 ok | no |
| batch7 | 0213 | tests2: link uninitialized data into an initialized section | new 188_link_nobits_progbits (test only) | 2026-12-09 ok | no |

| batch8 | 0011 | tccasm: .2byte, .4byte and .8byte | new 189_asm_data | 2026-12-09 ok | no |
| batch8 | 0215 | tccasm: "!" in expressions | 189 | 2026-12-09 ok | no |
| batch8 | 0010 | tccasm: section flags M and S, and the entry size | 189 | 2026-12-09 ok | no |
| batch8 | 0046 | tccasm: accept "sym@PLT" | new 190_asm_plt | 2026-12-09 ok | no |
| batch8 | 0022 | i386-asm: a segment register name as a prefix | 189 | 2026-12-09 ok | no |
| batch9 | 0013 | i386-asm: operand modifier %a | new 191_asm_modifier_a | 2026-12-09 ok | no |
| batch9 | 0161 | i386-asm: "(%dx)" as the port operand of in and out | 189 | 2026-12-09 ok | no |
| batch9 | 0173 | x86-asm: a scale without an index register | 159 | 2026-12-09 ok | no |
| batch9 | 0187 | x86-asm: leave out an override of the default segment | 159 | 2026-12-09 ok | no |
| batch9 | 0195 | x86-asm: a shift or rotate by 1 is d0/d1 | 189, 159 | 2026-12-09 ok | no |
| batch9 | new | Makefile: x86_64 objects depend on i386-tok.h | none (by hand) | 2026-12-09 ok | no |
| batch9 | 0195 | x86-asm: sal | 189 | 2026-12-09 ok | no |
| batch9 | 0195 | i386-gen, x86_64-gen: a shift by 1 is d1 /n | new 192_shift_by_one | 2026-12-09 ok | no |
| batch9 | 0161 | x86_64-asm: vmmcall | 159 | 2026-12-09 ok | no |
| batch10 | 0049 | libtcc: -Wl,--start-group and --end-group | new 193_link_group | 2026-12-09 ok | no |
| batch10 | 0105 | libtcc: a file that starts with "#!" is C | new 194_run_script | 2026-12-09 ok | no |
| batch10 | 0136+0137 | libtcc: -MT | 173 | 2026-12-09 ok | no |
| batch10 | 0221+0222 | tccelf: -Wl,--allow-multiple-definition and -z muldefs | new 195_link_muldefs | 2026-12-09 ok | no |
| batch10 | 0205 (part) | tccgen: a narrow string literal after a wide one | new 196_wide_narrow_concat | 2026-12-09 ok | no |
| batch10 | 0205+0206 | tccgen: -fshort-wchar | new 197_short_wchar | 2026-12-09 ok | no |
| batch11 | 0020+0185a | tccpp: the _Pragma operator | new 198_pragma_operator, pp/25 | 2026-12-09 ok | no |
| batch11 | 0101 | tccpp: allow 200 nested #includes, as gcc | new 199_include_depth | 2026-12-09 ok | no |
| batch11 | 0112 | tccpp: unix, linux and i386, as gcc without -std=cNN | new 200_gnu_macros | 2026-12-09 ok | no |
| batch11 | 0139+0140 | tccpp: no "redefined" warning in a system header | new 201_sysheader_redef | 2026-12-09 ok | no |
| batch11 | 0145+0146 | tccpp: __VA_OPT__ | new 202_va_opt | 2026-12-09 ok | no |
| batch11 | 0185b | tccdefs.h: gcc's integer type macros on Linux | new 203_int_type_macros | 2026-12-09 ok | no |
| batch12 | 0006+0093 | tccgen: __auto_type | new 204_auto_type | 2026-12-09 ok | no |
| batch12 | 0012 | tccgen: a cast to a union type | new 205_cast_to_union | 2026-12-09 ok | no |
| batch12 | 0024+0100a | tccgen: __attribute__((transparent_union)) | new 206_transparent_union | 2026-12-09 ok | no |
| batch12 | 0141+0142 | tccgen: an array initialized from a parenthesized string literal | new 207_paren_string_init | 2026-12-09 ok | no |
| batch12 | 0015 | tccgen: an alias to a target defined later in the unit | new 208_forward_alias | 2026-12-09 ok | no |
| batch13 | 0004a | tccdefs: __builtin_object_size | new 209_builtin_object_size | 2026-12-09 ok | no |
| batch13 | 0004b | tccdefs: __builtin_prefetch and __builtin_expect_with_probability | new 210_builtin_hints | 2026-12-09 ok | no |
| batch13 | 0004c | tccgen: __builtin_bswap16, __builtin_bswap32 and __builtin_bswap64 | new 211_builtin_bswap | 2026-12-09 ok | no |
| batch13 | 0004d | tccdefs: __builtin_trap on x86 | new 212_builtin_trap | 2026-12-09 ok | no |
| batch13 | 0008+0073c+0219 | tccdefs: __builtin_add_overflow, __builtin_sub_overflow, __builtin_mul_overflow | new 213_builtin_overflow | 2026-12-09 ok | no |
| batch13 | 0102 | tccdefs: the typed overflow builtins | new 214_builtin_overflow_typed | 2026-12-09 ok | no |
| batch13 | 0007 | tccgen: __typeof_unqual | added to 156_typeof_unqual | 2026-12-09 ok | no |
| batch13 | 0069 | tccgen: a new section from a section attribute is aligned like its contents | new 215_section_align | 2026-12-09 ok | no |
| batch14 | 0021 | tccgen: __builtin_strlen of a string literal is a constant | new 216_builtin_strlen | 2026-12-09 ok | no |
| batch14 | 0037 | tccgen: __builtin_strcmp of two string literals is a constant | new 217_builtin_strcmp | 2026-12-09 ok | no |
| batch14 | 0028+0080 | tccgen: fold __builtin_clz, ctz, popcount and ffs of a constant | new 218_builtin_bitscan | 2026-12-09 ok | no |
| batch14 | 0043a | x86_64-gen: address hidden and internal symbols directly | new 219_hidden_direct | 2026-12-09 ok | no |
| batch14 | 0043b | tccpp: #pragma GCC visibility push(...) and pop | new 220_pragma_visibility | 2026-12-09 ok | no |
| batch15 | 0057+0079+0138 | include: a limits.h | new 221_limits_h | 2026-12-09 ok | no |
| batch15 | 0003 | x86_64-gen: R_X86_64_REX_GOTPCRELX for the GOT loads | 219/220 expects | 2026-12-09 ok | no |
| batch15 | 0039 | tccdefs: fetch integer va_arg arguments inline on x86_64 | new 222_va_arg_inline | 2026-12-09 ok | no |
| batch15 | 0038 | x86_64-gen: inline __builtin_clz, ctz and ffs | new 223_bitscan_inline | 2026-12-09 ok | no |
| batch15 | 0074b | i386-gen: inline __builtin_clz, ctz and ffs | 223 on i386 | 2026-12-09 ok | no |
| batch15 | 0064b | tccdbg: no .eh_frame in a unit without functions | new 224_eh_frame_asm | 2026-12-09 ok | no |
| batch16 | 0048 | i386-asm: flag output constraints "=@cc<cond>" | new 225_asm_flag_output | 2026-12-09 ok | no |
| batch16 | 0047 part, 0228 | x86_64-asm: the constraint "x" and xmm clobbers | new 226_asm_xmm | 2026-12-09 ok | no |
| batch16 | 0047 part+0211+0227 | i386-asm: the x87 constraints "t" and "u" | new 227_asm_x87 | 2026-12-09 ok | no |
| batch16 | 0047 part | i386-asm: the constraint "X" | new 228_asm_constraint_X | 2026-12-09 ok | no |
| batch17 | 0018 part, 0023 part | x86_64-asm: monitor, mwait, clac, stac, xgetbv, xsetbv, rdtscp, monitorx, mwaitx | 159 | 2026-12-09 ok | no |
| batch17 | 0018 part | x86_64-asm: rdrand, rdseed and rdpid | 159 | 2026-12-09 ok | no |
| batch17 | 0023 part | i386-asm: the three-byte opcode maps 0F 38 and 0F 3A; invpcid | 159 | 2026-12-09 ok | no |
| batch17 | 0023 part | x86_64-asm: clflushopt and clwb | 159 | 2026-12-09 ok | no |
| batch17 | 0027 | x86_64-asm: xsave, xrstor, xsaveopt, xsavec, xsaves, xrstors | 159 | 2026-12-09 ok | no |
| batch17 | 0030 | x86_64-asm: rdfsbase, rdgsbase, wrfsbase and wrgsbase | 159 | 2026-12-09 ok | no |
| batch17 | 0053 part | x86_64-asm: lretq and sysretl | 159 | 2026-12-09 ok | no |
| batch17 | 0053 part+0091b | x86_64-asm: movabs and movabsq | 159 | 2026-12-09 ok | no |
| batch17 | 0053 part+0090a | x86_64-asm: ud1 | 159 | 2026-12-09 ok | no |
| batch18 | 0051 part | x86_64-asm: %xmm8 to %xmm15 | 159 | 2026-12-09 ok | no |
| batch18 | 0051 part | tccasm: .octa | 189 | 2026-12-09 ok | no |
| batch18 | 0051 part | x86_64-asm: xorps, movhlps and shufps | 159 | 2026-12-09 ok | no |
| batch18 | 0051 part | x86_64-asm: pshufb and palignr | 159 | 2026-12-09 ok | no |
| batch18 | 0051 part, 0099 part, 0214 | x86_64-asm: pinsrd, pextrd, movntdqa, pblendvb, blendvps, blendvpd | 159 | 2026-12-09 ok | no |
| batch18 | 0051 part | x86_64-asm: the SHA instructions | 159 | 2026-12-09 ok | no |
| batch18 | 0099 | x86_64-asm: AES-NI and pclmulqdq | 159 | 2026-12-09 ok | no |
| batch19 | 0060 part, 0097 part | i386-gen: regparm(n) passes the arguments as gcc | 229 | 2026-12-09 ok | no |
| batch19 | 0097 part | i386-gen: no regparm for a variadic function | 229 | 2026-12-09 ok | no |
| batch19 | 0058 part, 0107 | i386: -mregparm=N | 230 | 2026-12-09 ok | no |
| batch19 | 0165, 0166 | tccgen: a calling convention for a typedef'd function type | 230 | 2026-12-09 ok | no |
| batch19 | 0181 part | tccgen: cdecl keeps the registers of regparm(n) | 229 | 2026-12-09 ok | no |
| batch19 | 0181, 0182 | i386: -mrtd | 231 | 2026-12-09 ok | no |
| batch20 | new (0059 part) | x86-asm: an 8-bit immediate before the %eax form | 232, 159 | 2026-12-09 ok | no |
| batch20 | new | i386-asm: the immediate of pushw | 232 | 2026-12-09 ok | no |
| batch20 | new | x86-asm: jmp *%ax and call *%ax | 232, 159 | 2026-12-09 ok | no |
| batch20 | 0059 part | x86-asm: no operand size prefix for moves to segment registers | 232, 159 | 2026-12-09 ok | no |
| batch20 | 0058 part, 0059 part | i386-asm: 16-bit code | 233 | 2026-12-09 ok | no |
| batch20 | 0175 | i386-asm: 16-bit addressing | 232, 233 | 2026-12-09 ok | no |
| batch20 | 0059 part | i386-asm: the w and l forms of call, jmp, ret, lgdt and the like | 232, 233 | 2026-12-09 ok | no |
| batch20 | 0059 part, 0062 part | tccasm: .word and .byte of a symbol on x86 | 234 | 2026-12-09 ok | no |
| batch20 | 0059 part | x86-asm: lock and rep after the other prefixes | 232, 233, 159 | 2026-12-09 ok | no |
| batch20 | 0059 part | i386-asm: .code16gcc | 235 | 2026-12-09 ok | no |
| batch21 | 0060 part | i386-gen: inline structure copies | 236 | 2026-12-10 ok | no |
| batch21 | 0058 part, 0060 part | i386: -m16 | tests/Makefile m16test (i386) | 2026-12-10 ok | no |
| batch22 | 0059 part, 0062 part | x86-asm: one instruction table for i386 and x86_64 | 159, 232, 233 (no change) | 2026-12-10 ok | no |
| batch22 | 0059 part, 0062 part | x86-asm: .code16, .code32 and .code64 in both compilers | 237 | 2026-12-10 ok | no |
| batch22 | new | x86-asm: the 64-bit table forms that 32-bit code has too | 237 | 2026-12-10 ok | no |
| batch23 | 0119 part (mob bug) | x86-asm: pavgb, pavgw and rcpss | 159, 232 | 2026-12-10 ok | no |
| batch23 | new | x86-asm: movq between xmm registers as GNU as | 159, 232 | 2026-12-10 ok | no |
| batch23 | 0119 part | x86-asm: more SSE2, SSSE3 and SSE4 instructions | 238 | 2026-12-10 ok | no |
| batch23 | new (mob bug) | x86-asm: "bad operand" for all the mnemonics of the table | 240 | 2026-12-10 ok | no |
| batch23 | 0119 part, redesigned | x86-asm: the VEX forms of the SSE instructions | 239, 240 | 2026-12-10 ok | no |
| batch23 | 0119 part | x86-asm: the AVX and AVX2 instructions without an SSE form | 239, 240 | 2026-12-10 ok | no |
| batch23 | 0119 part | x86-asm: BMI1 and BMI2 | 239, 240 | 2026-12-10 ok | no |
| batch23 | 0218 part | x86-asm: the EVEX prefix, for some of AVX-512VL | 239, 240 | 2026-12-10 ok | no |
| batch24 | new (mob bug) | x86_64-asm: an immediate a 64-bit operation would not sign-extend | 240 | 2026-12-10 ok | no |
| batch24 | new | x86-asm: $0xffffff80 as an 8-bit immediate of a 32-bit operation | 159, 232 | 2026-12-10 ok | no |
| batch24 | new (mob bug) | x86_64-asm: bswap of a 64-bit register | 159 | 2026-12-10 ok | no |
| batch24 | new | x86-asm: GFNI | 238, 239 | 2026-12-10 ok | no |
| batch24 | 0218 part, redesigned | x86-asm: the EVEX forms of the VEX instructions | 239, 240 | 2026-12-10 ok | no |
| batch24 | 0218 part | x86-asm: the AVX-512 mask registers and their instructions | 239, 240 | 2026-12-10 ok | no |
| batch24 | 0218 part | x86-asm: EVEX masking, {%kN} and {z} | 239, 240 | 2026-12-10 ok | no |
| batch24 | 0218 part | x86-asm: the AVX-512 instructions without a VEX form | 239, 240 | 2026-12-10 ok | no |
| batch25 | 0072 part (mob bug) | x86-asm: call *%gs:16 is an indirect call | 159, 232 | 2026-12-10 ok | no |
| batch25 | 0189 | x86-asm: (,%ecx,4), an index without base or displacement | 159, 232 | 2026-12-10 ok | no |
| batch25 | 0063 part | x86-asm: a displacement that starts with a parenthesis | 159, 232 | 2026-12-10 ok | no |
| batch25 | 0063 part | tccasm: && and || in expressions | 189 | 2026-12-10 ok | no |
| batch25 | 0068, redesigned | x86_64-asm: a constant wider than 32 bits in a byte, word or long operation | 159 | 2026-12-10 ok | no |
| batch25 | new (mob bug) | x86-asm: no operands for an instruction without operands | 240 | 2026-12-10 ok | no |
| batch25 | 0072 part | x86-asm: mov between memory and a segment register without suffix | 159, 232 | 2026-12-10 ok | no |
| batch25 | 0072 part | tccasm: .previous after .text, .data or .bss | 189 | 2026-12-10 ok | no |
| batch25 | 0072 part | x86-asm: ud2a, sysenter, sysexit, rdpid and invpcid with a 32-bit register | 159, 232, 233 | 2026-12-10 ok | no |
| batch25 | 0072 part | i386-asm: GCC's other names of clobbered registers | 178 | 2026-12-10 ok | no |
| batch25 | 0072 part (fix 93's case) | x86-asm: loop and jecxz to a forward label | 241 | 2026-12-10 ok | no |
| batch25 | new (mob bug) | x86-asm: jcxz and jrcxz, and jecxz in 16-bit code | 159, 232, 233 | 2026-12-10 ok | no |
| batch25 | 0193, redesigned | x86-asm: the string instructions with their operands written out | 159, 232, 233 | 2026-12-10 ok | no |
| batch26 | new (mob bug) | tccdbg: the addend of the debug and .eh_frame relocations on RELA targets | 242 | 2026-12-10 ok | no |
| batch27 | new (mob bug) | x86_64-asm: a memory operand at an address in r8-r15 | 243 | 2026-12-10 ok | no |
| batch27 | fix 92 (0072 part) | x86-asm: "m" inputs without a register for their address | 244 | 2026-12-10 ok | no |
| batch27 | 0063 part | tcc: -E with -MD writes the dependency file | 245 | 2026-12-10 ok | no |
| batch27 | 0063 part | x86-asm: register aliases | 159, 232 | 2026-12-10 ok | no |
| batch27 | 0033 | tccgen: global register variables on x86 | 246 | 2026-12-10 ok | no |
| batch27 | 0025+0077+0096 | tccelf: relocations against local labels use the section symbol | 247 | 2026-12-10 ok | no |
| batch28 | 0167 | x86_64: __attribute__((ms_abi)) on ELF | 248 | 2026-12-10 ok | no |
| batch28 | 0183+0197 | x86_64: -mcmodel=large | 249 | 2026-12-10 ok | no |
| batch29 | 0071 part | i386: -fPIC and -fPIE | 250 | 2026-12-10 ok | no |
| batch29 | new | i386-gen: -fPIC reaches hidden and internal symbols directly | 250 | 2026-12-10 ok | no |
| batch29 | new | i386-gen: -fPIC objects define the pc thunks they call | 250 | 2026-12-10 ok | no |
| batch29 | 0071 part | i386-asm: sym@GOTOFF, sym@GOT and _GLOBAL_OFFSET_TABLE_ | 251 | 2026-12-10 ok | no |
| batch30 | 0055 part | tccasm: .internal and .protected | 252 | 2026-12-10 ok | no |
| batch30 | 0115 part (mob bug) | x86_64-asm: a %rip operand before an immediate, the addend | 253 | 2026-12-10 ok | no |
| batch30 | 0179 part | x86-asm: sym@PLT with its relocation, sym@GOTPCREL | 254 | 2026-12-10 ok | no |
| batch30 | 0054+0179 | tcc -S: the object as assembler source | 255 | 2026-12-10 ok | no |
| batch30 | 0054+0179 | tcc -S: the text of the asm statements in a comment | 256 | 2026-12-10 ok | no |
| batch31 | 0124 part | tccgen: the long long code of 32-bit targets for any two-word integer | - | 2026-12-10 no-test (no output change) | no |
| batch31 | 0124 | x86_64: __int128 and unsigned __int128 | 257 | 2026-12-10 ok | no |
| batch31 | 0125 | x86_64: one mul or imul for a 64x64->128 product | 257 | 2026-12-10 passes-without-fix (optimisation) | no |
| batch32 | 0026 part, 0055 part | tccasm: .if, .elseif, .else and .endif | new 258_asm_macros, new 259_asm_macro_errors | 2026-12-10 ok | no |
| batch32 | 0055 part | tccasm: .ifdef and .ifndef | 258 | 2026-12-10 ok | no |
| batch32 | 0026 part, 0055 part | tccasm: .error, .err, .warning and .print | 259 | 2026-12-10 ok | no |
| batch32 | 0026 part, 0055 part | tccasm: .macro, .endm and .purgem | 258, 259 | 2026-12-10 ok | no |
| batch32 | 0055 part | tccasm: macro parameters with a default, :req and :vararg | 258, 259 | 2026-12-10 ok | no |
| batch32 | 0055 part | tccasm: .exitm | 258, 259 | 2026-12-10 ok | no |
| batch32 | 0026 part, 0055 part | tccasm: .ifb, .ifnb, .ifc, .ifnc, .ifeqs and .ifnes | 258 | 2026-12-10 ok | no |
| batch32 | 0026 part, 0055 part | tccasm: .irp and .irpc | 258, 259 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: .zero | new 260_asm_directives | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: .uleb128 and .sleb128 | 260 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: .equ and .equiv | 260, new 261_asm_directive_errors | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: .comm, .lcomm and .local | new 262_asm_symbols | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: .incbin | 260, 261 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: .type without the comma, and STT_NOTYPE | 262 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: .type before the label | 262 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: the section type of .section | 262, 261 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: section type and flags by the name | 262 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: accept and ignore .cfi_ directives | 260 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: registers in == and != comparisons | 189, 240 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccasm: C integer suffixes on numbers | 260 | 2026-12-10 ok | no |
| batch33 | 0055 part | tccpp: in a .S file, a ## paste that is no one token stays as pasted | new tests/pp/26.S | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 1) | tccgen: the section attribute of a declaration | new 263_section_decl | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 2) | tccgen: data in a section an object file has made without flags | 177 | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 3) | tccdbg: .eh_frame that GNU ld takes after tcc -r | new 264_eh_frame_r | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 4) | tccdbg: the DWARF line table ends at the end of the code | new 265_dwarf_line_end | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 5) | x86 asm: memory-only operands take no register | 240 | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 6) | x86_64 asm: R_X86_64_32 for .long and 32-bit immediates | new 266_x86_64_reloc32 | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 7) | tccasm: data directives without operands | 260 | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 8) | tccgen: a declaration with __asm__("name") and an asm label of that name | new 267_asm_label_decl | 2026-12-10 ok | no |
| batch34 | new (mob bug, item 9) | x86 asm: sldt, smsw, str, lldt, ltr, lmsw, verr, verw and arpl as GNU as | 237, 240 | 2026-12-10 ok | no |
| batch34 | new (mob bug, found with item 10) | tccgen: the i386 calling conventions are ignored on other targets | new 268_func_conv_ignored | 2026-12-10 ok | no |
| batch35 | 0203 | x86 asm: alignment padding in code with GNU as's nops | new 269_asm_nops, new 270_i386_asm_nops | 2026-12-10 ok | no |
| batch35 | 0009, 0062a, 0065, 0171, 0032 (pass part) | tccasm: differences of labels defined later in an asm statement | new 271_asm_later_labels | 2026-12-10 ok | no |
| batch35 | 0009, 0177 part | tccasm: differences of labels defined later in an assembler file | new 272_asm_file_later_labels | 2026-12-10 ok | no |
| batch35 | 0177, 0216, 0169 | x86 asm: jumps to labels defined later as GNU as relaxes them | new 273_asm_jump_relax | 2026-12-10 ok | no |
| batch35 | 0201 | x86 asm: full-size immediates of differences GNU as knows late | new 274_asm_late_diff | 2026-12-10 ok | no |
| batch35 | 0177 part | tccasm: the fill byte of .org | new 275_asm_org_fill | 2026-12-10 ok | no |
| batch35 | 0191 (+ mob bug) | x86 asm: the relocations of calls and jumps as GNU as | new 276_asm_branch_reloc | 2026-12-10 ok | no |
| batch35 | 0177 part (mob bug) | tccasm: strings after .file | new 277_asm_file_strings | 2026-12-10 ok | no |
| batch35 | new (mob bug) | x86_64 asm: .quad sym - . is PC-relative | new 278_x86_64_quad_pcrel | 2026-12-10 ok | no |
| batch36 | 0207 (mob bug) | tccasm: .set of a symbol not defined yet makes another name of it | new 279_asm_set_alias | 2026-12-10 ok | no |
| batch36 | 0078 | tccrun: a -run program of a static musl tcc uses tcc's libc | new 280_run_libc_state | 2026-12-10 passes-without-fix (fails only with a static musl tcc; checked by hand) | no |
| batch36 | new | i386 asm: .quad of a constant expression | new 281_i386_asm_quad | 2026-12-10 ok | no |
| batch37 | 0132 | i386-gen: a zero with xor | new 282_i386_codesize | 2026-12-10 ok | no |
| batch37 | 0132 | i386-gen: test r, r for a comparison with 0 | 282 | 2026-12-10 ok | no |
| batch37 | 0132 | i386-gen: compare an lvalue with a constant in memory | 282 | 2026-12-10 ok | no |
| batch37 | 0132 | i386-gen: regparm arguments moved to their registers without the stack | 282 | 2026-12-10 ok | no |
| batch37 | 0132 | i386-gen: jumps relaxed to rel8 when the function is complete | new 283_i386_relax | 2026-12-10 ok | no |
| batch37 | 0132 | i386-gen: the prologue's sub $frame, %esp shortened or removed | 283 | 2026-12-10 ok | no |
| batch37 | 0134 | i386-gen: a jump to the next instruction removed | 283 | 2026-12-10 ok | no |
| batch37 | 0134 | i386-gen: jump relaxation in functions with asm statements | new 284_i386_relax_asm | 2026-12-10 ok | no |
| batch37 | 0134 | i386-gen: a local loaded right after its store taken from the register | 282 | 2026-12-10 ok | no |
| batch37 | 0134 | i386-gen: -m16 absolute memory operands in the 16-bit form | new 285_i386_m16_abs | 2026-12-10 ok | no |
| batch38 | 0031 | tccasm: no asm statement in unreachable code | new 286_asm_dead_code | 2026-12-11 ok | no |
| batch38 | 0034 | tccgen: a loop in unreachable code stays without code | new 287_dead_loop | 2026-12-11 ok | no |
| batch38 | 0035 | tccgen: a switch on a constant has code only for the case taken | new 288_switch_const | 2026-12-11 ok | no |
| batch38 | new (mob bug, from 0041) | tccgen: the section attribute of a static inline function | new 289_inline_section | 2026-12-11 ok | no |
| batch38 | 0041 | tccgen: a static function is emitted only when it is used | new 290_static_unused | 2026-12-11 ok | no |
| batch38 | 0036 | tccgen: fold calls of static functions that return a constant | new 291_fold_static_call | 2026-12-11 ok | no |
| batch38 | 0040 | tccgen: fold calls of an empty void function | new 292_empty_function | 2026-12-11 ok | no |
| batch38 | 0143 | tccgen: static const data is emitted only when it is used | new 293_unused_static_data | 2026-12-11 ok | no |
| batch39 | 0113, 0149 | tccgen: a local that holds a constant is the constant where it is read | new 294_known_locals | 2026-12-11 ok | no |
| batch39 | 0113 | tccgen: a loop or a switch forgets only the locals it assigns | new 295_known_loops | 2026-12-11 ok | no |
| batch39 | 0127, 0130 | tccgen: a label joins the states of the gotos that reach it | new 296_known_labels | 2026-12-11 ok | no |
| batch40 | 0115 | i386-asm: the constraints I, N, M and e take only constants in their range | new 297_asm_constraint_range | 2026-12-11 ok | no |
| batch40 | 0115 | i386-asm: a memory operand without register gives the default size | new 298_asm_default_size | 2026-12-11 ok | no |
| batch40 | 0115 | x86_64-asm: %a of a symbol is relative to %rip | new 299_asm_modifier_a_sym | 2026-12-11 ok | no |
| batch40 | 0115 | tccasm: an asm output forgets its known value after the inputs | new 300_asm_known_output | 2026-12-11 ok | no |
| batch40 | 0115 | tccgen: the address of a symbol that is not weak is not null | new 301_sym_not_null | 2026-12-11 ok | no |
| batch40 | 0115 | tccgen: a local may be known to hold the address of a global | new 302_known_address | 2026-12-11 ok | no |
| batch40 | 0115, 0230 | tccgen: inline the calls of always_inline functions | new 303_always_inline | 2026-12-11 ok | no |
| batch40 | 0115 | tccgen: inline a static function given a constant that it tests | new 304_inline_static_const | 2026-12-11 ok | no |
| batch40 | 0155 | tccgen: inline a small static function with an if of constant condition | new 305_inline_const_if | 2026-12-11 ok | no |
| batch40 | 0157 | tccgen: an inlined parameter that the body never names gets no store | new 306_inline_unnamed_param | 2026-12-11 ok | no |
| batch40 | 0115 | tccgen: a loop keeps a local that it assigns only the constant it holds | new 307_known_loop_same | 2026-12-11 ok | no |
| batch41 | 0056 | x86: memcpy and memset with a constant length are inline | new 308_inline_memcpy | 2026-12-11 ok | no |
| batch41 | 0074a | i386-gen: inline long long shifts by a variable count | new 309_i386_shift64 | 2026-12-11 ok | no |
| batch41 | 0073b | tccgen: a signed long long divided by a power of two is a shift on 32-bit targets | new 310_i386_div64_pow2 | 2026-12-11 ok | no |
| batch41 | 0117 | i386: long long division by a constant without the libgcc helpers | new 311_i386_div64_const | 2026-12-11 ok | no |
| batch41 | 0151 | x86: unsigned long long to floating point is inline | new 312_u64_to_float | 2026-12-11 ok | no |
| batch41 | 0151 | x86_64: float and double to unsigned long long are inline | new 313_x86_64_float_to_u64 | 2026-12-11 ok | no |
| batch41 | 0122 | tccgen: a char of a string literal at a constant index is a constant | new 314_string_index | 2026-12-11 ok | no |
| batch41 | 0117 | tccgen: inline a static function of one return statement given a constant | new 315_inline_one_return | 2026-12-11 ok | no |
| batch41 | 0117 | tccgen: drop a statement expression without an effect | new 316_dead_stmt_expr | 2026-12-11 ok | no |
| batch42 | 0128 | tccgen: a cleanup saves only the value that leaves its scope | new 317_cleanup_value | 2026-12-11 ok | no |
| batch43 | new (mob bug) | x86_64-asm: callq of a register has no REX.W prefix | 237 | 2026-12-11 ok | no |
| batch43 | 0059 part (lost in batch20/22) | x86_64-asm: cltq, cdqe, cqo and jmpq | 237 | 2026-12-11 ok | no |
| batch43 | 0059 part (lost in batch20/22) | x86-asm: addr32 and data32, and the size prefixes of an instruction | 237 | 2026-12-11 ok | no |
| batch43 | 0055 part, 0088 (lost) | tccpp: the type macros of tccdefs.h in assembler files too | new pp/27 | 2026-12-11 ok | no |
| batch44 | new (mob bug; 0113 part) | tccpp: a #pragma pack in a function compiled later | new 318_pragma_pack_later | 2026-12-11 ok | no |
| batch44 | new (mob bug) | tcctools: no dependency on stdin | 245 | 2026-12-11 ok | no |
| batch44 | 0065 part (lost) | x86-asm: a displacement in parentheses keeps its PC-relative form | new 319_asm_paren_disp | 2026-12-11 ok | no |

batch2 is on `upstream/batch2`, based on mob, not on batch1; the two merge
cleanly. Findings while doing it:

- **0223 is not a mob bug.** Its test (214_local_typedef_fnptr) passes on clean
  mob on x86_64, and on i386 the calls are plain cdecl. The wrong calling
  convention only appears together with 0111, which copies the calling-convention
  bits of trailing attributes onto the pointed function type. 0223 is a
  correction of 0111: squash it there (group C, attributes).
- **0128 shows up in ordinary tests.** `r = ({ ... a cleanup variable ... })`
  inside a cleanup scope gives r = 0 on mob. The 0075a test passes the value as
  an argument to avoid it. 0128 stays held until the cause in save_regs is found.

batch3 findings:

- **0052 is already fixed in mob.** Current mob takes `$` out of the identifier
  characters for every assembler file (`set_idnum('$', !is_asm && ...)` in
  tccpp.c); the case of 0052 (`#define IMM $0x50`, also the function-like form)
  assembles right on clean mob. Drop 0052 from the local series at the next
  rebase.
- **0199 went into batch1** (it extends the encoding test 159 from there).
- **0029 has a sister bug, not fixed:** when only the declaration has the section
  attribute and the definition has none, mob puts the function in .text (gcc
  uses the declared section) and leaves an empty section behind.
- tests/pp failures do not stop `make test` (the rule is `-@...`); the check
  script now looks for the `N.output` file that a failing pp test leaves.
- All three batches merged together pass `make test` (2026-12-09).

batch4 findings:

- **batch4 is based on batch1**, not on mob: both add lines to the x86 SKIP lists
  of tests2/Makefile, and the two conflicted. It merges cleanly with batch2 and
  batch3; all four together pass `make test` (2026-12-09).
- **0044 now includes the printing rule of 0092** (the width of the operand's
  type, sign-extended, as gcc), checked against gcc on x86_64 and -m32. The rest
  of 0092 (the "X" constraint on i386) stays for later.
- **0014's first rewrite was wrong code**: jumping over the constraint switch with
  `continue` left `is_llong` unset, and the second operand was loaded as a
  register pair. The committed version goes through `reg_found`. The local
  series (built tcc of `patched`) gives the right result.
- **i386-only fixes need an i386 test setup.** 0228 (a floating constant as an
  asm input) fails only on i386, since mob has no "t" constraint on x86_64; 0108
  and 0110 are i386 too. tests2 runs on the host only, so they wait for a batch
  that can run i386 binaries (e.g. statically linked against the project's i386
  musl).
- **0070 cannot fail on this host**: glibc 2.38+ strtoull() accepts `0b1010`,
  musl's does not. It waits for the same musl or i386 setup.

batch5 findings:

- **batch5 is based on batch4** (so on batch1): 0091a adds its cases to test 159.
  It merges cleanly with batch2 and batch3; all five together pass `make test`
  (2026-12-09).
- **0095 and 0209 need an object from GNU as.** mob's own assembler never emits
  the 8- and 16-bit relocations on x86_64, and it gives every `.section` the
  SHF_ALLOC flag whatever its flag string. Tests 176 and 177 assemble a second
  file `N+_name.s` with `$(CC) -c`, as 146_tls_extern links with `$(CC)`; both
  are skipped on Windows and macOS, 176 also off x86_64.
- **0209 has a sister bug, not fixed:** `tcc gas.o file.c` in one invocation
  still loses the data. The compiler reuses the flagless section the loader
  created for gas.o (`find_section()` returns it as it is). Only separate
  objects (`tcc -c file.c; tcc gas.o file.o`) are fixed.
- **0091a's encodings are not wrong code**, only longer than GNU as's (REX.W is
  ignored there). The cases with r9/r11 check that REX.B stays.
- **0104**: the implicit value after an enumerator that does not fit int
  (`A = -1U, B`) gets long long inside the list, the simplest choice that keeps
  the value; the final member types are unchanged.
- Also seen, not fixed: `mov %fs,(%rax)` is "cannot infer opcode suffix" on mob
  (GNU as takes it, a segment register has no size ambiguity).

batch6 findings:

- **batch6 is based on batch5.** All its tests are new (178-182); the SKIP lines
  go into the x86 and x86_64 blocks. It merges cleanly with batch2 and batch3;
  all six together pass `make test` (2026-12-09).
- **0001 has no test case**: checked by hand. After an in-tree `make test`, an
  out-of-tree `make test` of the same checkout fails on mob (`./libtcc_test: No
  such file or directory`) and passes with the fix; in-tree still passes.
- **0163 also fails on x86_64**, when every register but the outputs is
  clobbered; the test uses that form on x86_64 and esi/edi on i386. The new
  search skips sp/bp and every output register (edx too for an "A" pair).
- **0111 is narrower than the old patch**: only a declarator that is a pointer
  to a function (gcc gives `int (*a[2])(int) __attribute__((stdcall))` the
  warning "only applies to function types", and so does the rewrite). On x86_64
  the bug shows as a type mismatch, so the test runs with -Werror.
- **0165b (regparm(0) on a typedef'd function type) and 0207 (`.set a, b` with b
  undefined) are not in this batch.** 0165b is i386-only (-mregparm), for the
  i386 batch. 0207's simple case (`.set a, b+4` then `.long a`) already gives
  `b + 4` on mob; the bug needs a use of a before the .set, and the old fix is
  a relocation-retargeting pass at the end of the file: a design question to
  ask first.
- **0005**: a signed packed enum that fits a byte gets `signed char`
  (VT_DEFSIGN), otherwise -funsigned-char made it unsigned.
- **0159**: the test uses data, since tcc's NOP padding (single-byte NOPs) is
  not GNU as's (fix 165 of the local series, not sent).

batch7 findings:

- **i386 test runs**: `scripts/i386-musl-cc.sh` (uncommitted) runs the i386-tcc of
  a tree against the project's i386 musl (build/i386/musl/install), static, so
  i386 binaries run on this x86_64 host. tests2 runs with
  `make -C tests/tests2 TCC=scripts/i386-musl-cc.sh ARCH=i386 'T2=$1 -o $*.exe && ./$*.exe'`
  (TCCDIR=<tree>); upstream-check.sh does it for tests named `*i386*` when
  I386CC is set. Baseline on batch6: 24 of 152 cases fail with this setup
  (bound checking, -dt, -run, host gcc), none of them from the batches.
- **batch7 is based on batch6.** It merges cleanly with batch2 and batch3; all
  seven together pass `make test`, and the i386 tests pass in the merged tree
  (2026-12-09).
- **0228 is not a mob bug**: mob has no "t" constraint at all, on i386 either. It
  goes with the x87 constraint feature (group B/C).
- **0165b is not a mob bug**: mob has no -mregparm, so a typedef'd function type
  never gets a default register convention to override.
- **0073a**: only the addend part of 0073; the 64-bit division and mul_overflow
  parts stay features. On x86_64 tcc refuses the same initializer for another
  reason (its 64-bit addend limit), so the test is i386-only.
- **0070 cannot fail here** with the host tcc (glibc's strtoull takes 0b); the
  failure was checked with an i386 tcc built by i386-musl-cc.sh
  (`-DONE_SOURCE -DTCC_TARGET_I386`) from both trees. upstream-check.sh reports
  184 as "passes-without-fix" for that reason.
- **0108**: the operand now records its second register (`reg2`), also for "A",
  instead of the hard-coded edx; `is_llong` is initialised with the other fields
  (it was left unset for memory operands).
- **New mob bug found: calls through a pointer to a regparm function** passed a
  wrong first argument on i386: the arguments were popped into eax, edx, ecx and
  the pointer was then loaded into eax for `call *%eax` (crash or wrong result,
  no warning). Fixed with `call *c(%ebp)`, the pointer saved to a temporary if
  needed. The local series (src/tinycc i386-tcc) gets this case right already,
  through a patch not identified yet, so no new entry in FIX-LOG.
- **0213** is a test only: mob already links NOBITS input into a PROGBITS
  section. The mob checkout here is one squashed commit, so the message cannot
  name the upstream commit that fixed it.
- **0078 (static musl tcc -run with a second libc) and 0207 (.set aliases)** stay
  out: both are designs to discuss first.

batch8 findings (first batch from group B):

- **batch8 is based on batch7**; it merges cleanly with batch2 and batch3, all
  eight pass `make test` together (2026-12-09). 189_asm_data prints the bytes of assembler
  items, like 159, but for x86_64 and i386 both; 0215, 0010 and 0022 add cases.
- **0215**: mob has no `.if` (it comes with the GNU as macros, 0026+0055), so the
  test has only expressions; the kernel's `.if !\final` needs both.
- **0010**: section flags and entry size as GNU as (readelf -S compared);
  tcc's own linker ignores SHF_MERGE. The test can only check that the
  directive is accepted.
- **0022 is wider than the old patch**: on mob a segment register name was not a
  prefix at all, alone on a line either; the old patch only added the same-line
  form on top of something else in the series. Bytes compared with GNU as on
  i386 (GNU as rejects a bare `es` in 64-bit mode).

batch31 findings (0124+0125+0126 `__int128`):

- **batch31 is based on batch30.** upstream-check.sh: commit 2 ok,
  commit 1 "no-test" (refactor: objects of i386, i386-win32,
  x86_64-win32, arm, arm64, riscv64 identical to batch30), commit 3
  "257 passes without fix" (an optimisation; its cases in 257 check the
  products). Merge with batch2+3: `make test`, the i386 runs of 99, 178,
  189, 229-239, 241, 244, 246, 247, 250-252, 254-256 and m16test pass
  (2026-12-10).
- Commit 1 splits out the generalisation: VT_DWORD/VT_WORD/WORD_BITS and
  TOK___divw.. in tccgen.c, gen_opl() -> gen_opw() (the 64-bit backends
  have their own gen_opl). The series' gen_opl_divc (0117) and kprop
  parts are not in mob and not needed.
- Commit 2 written against mob by hand (tccgen hunks did not apply):
  same design as 0124 (64-bit sign-extended constants, gen_opic128()
  folds only exact results; unsigned 64-bit constants >= 2^63 at run
  time, refused in initializers). Changes from the series: the
  power-of-two mul/div shortcut is kept off a constant with bit 63
  set (it stands for 2^128 - 2^63); constant float conversions refused
  like run-time ones (an unsigned constant >= 2^127 would be wrong);
  in_range() no longer computes 1ULL << 127; "Q" dropped from the asm
  memory constraints (it is a register class); __SIZEOF_INT128__ next to
  __SIZEOF_LONG__ (the series' patch put it inside the ARM #if when
  applied to mob). Verified: the series' 313-line test 167 passes
  (also with tcc built by itself), ABI interop with gcc objects both
  ways (register and stack arguments, varargs, struct with __int128),
  -b, x86_64 objects without __int128 identical to batch30.
- Commit 3: VT_EXT128 (r bits 0xc0) cleared at the start of every gv()
  instead of only on reload (the series), so only gen_opw('*') sees it;
  TOK_SMULL 0x8c. One mul/imul per (u128)a * b (was mul + 2 imul).
- No mob bug. Series change: the pow2 shortcut and the constant float
  conversion are fixed there as fix 187 (bugfixes/0239, test 0240 =
  221_int128_const_pow2); in_range() was already right in the series.
- Next: 0026+0055 GNU as macros (split, batch32), then the rest of
  0055 (batch33), the bug batch (batch34 below), 0207, 0078, group D.

batch32 findings (0026 + the macro part of 0055):

- **batch32 is based on batch31.** upstream-check.sh: all 8 commits ok
  (twice: again after the \@ counter was made per file). Merged with
  batch2 and batch3: `make test` ALL TESTS PASSED, the i386 runs (258
  compiled and run, 259 case by case with -c since -dt needs -run),
  246, 247, m16test.
- Mob had only .rept (tokens up to the first .endr, so no nesting; its
  EOF check compared tok with CH_EOF). Everything else is new; the
  expected bytes of 258 are gcc's (GNU as), checked as well in a .S file
  through cpp (#define expansions keep no blanks: one is put back
  between two identifiers or numbers).
- Differences from the series' code: a redefinition is an error as in
  GNU as (the series replaced the macro silently; the two-pass assembly
  of the rest of 0055 will have to clear the macros between passes);
  false branches and block ends are matched at the start of a line only;
  .else/.endif without .if, a missing .endif, deep recursion (100) are
  errors; .exitm closes the conditionals of its expansion; \@ counts per
  file; :vararg gets the rest of the line without the blanks around
  commas, as GNU as (the series joined the arguments with ", ");
  arguments are split in place (no strdup per argument).
- GNU as differences seen, not changed: a missing operand in .byte is
  "zero assumed" there and an error in tcc; a data directive with no
  operands is batch34 item 7. Single-quoted .ifc strings are not read
  (tcc's lexer); unused.
- No mob bug fixed here, no series change.

batch33 findings (the rest of 0055 but the two-pass assembly):

- **batch33 is based on batch32.** upstream-check.sh: all 13 ok after
  one fixup (commit 12 first had a 261 case, `.byte 5UU` refused, that
  held without the fix: mob refuses every suffix; removed, 260 checks
  the suffixes). Merged with batch2 and batch3: `make test` ALL TESTS
  PASSED; i386: 189, 260 (compiled and run), 262, 255, 256, 240 and 261
  case by case with -c (240 differs only in its old x86_64-register
  cases), 246, 247, m16test. Exported to out/upstream/batch33 with
  mail.txt.
- Every result compared with GNU as (gcc -c): the bytes of 260 and 189
  are gcc's, 262 reads the symbols and sections of the object (gcc's
  output is the expect; ELF only, skipped on Windows and macOS).
- Mob bugs fixed on the way (patches of their own): ".type x, @object"
  before "x:" was lost (only a function type was kept, in the C type);
  the type of .section ("@nobits", "@note") was ignored.
- Differences from the series' code: .comm is SHN_COMMON with the
  alignment as value, as GNU as (the series put it in .bss); .lcomm and
  .local + .comm go to .bss; the default .comm alignment is GNU as's
  (size rounded up to a power of two, at most 16). The section flags by
  name follow GNU as's table, and a name not known gets no flags (mob
  and the series gave "a"); the T flag is read. .cfi_ directives warn
  under -Wunsupported (the series dropped them silently) and are skipped
  token by token to ';', so a C macro "x; push r" keeps its instruction
  (skip_to_eol() would have dropped it). Registers in expressions are
  only == / != operands, equal to the same register only, also unequal
  to a number as in GNU as (the series gave them the value
  (1<<40)+token, so ".byte %rsp" passed); other uses are errors. Integer
  suffixes: u, l, ll in either order and case (GNU as takes "5Ll").
- Left out: .altmacro (the kernel does not use it), .loc, the two-pass
  assembly (its own batch later), the "##" comment in .S files (0120,
  its own entry).
- No series change.

batch34 (planned, user 2026-12-10; numbered batch33 when planned): the
bugs found during the rework and left open, one patch each with its
test, right after batch33. Each was
reproduced on the top of batch32 (2026-12-10, reproducers in the
scratchpad r/); gcc and GNU as are the reference.

| # | Bug | Reproducer | Found in |
|---|---|---|---|
| 1 | section attribute only on the declaration: the function goes to .text, an empty section is left (gcc: the declared section) | `void f(void) __attribute__((section(".text.x"))); void f(void) {}` | batch3 (0029) |
| 2 | `tcc gas.o file.c` in one invocation: a variable in a section gas.o has without flags is lost (run: "undefined symbol: v1") | 177_section_flags with its .s from `gcc -c` | batch5 (0209) |
| 3 | `tcc -r a.o b.o`: GNU ld rejects the .eh_frame ("error in rr.o(.eh_frame)") | two `tcc -c` units, `tcc -r`, link with gcc | batch26 |
| 4 | the DWARF line table ends before the end of the last function (end_sequence 0x2b, code up to 0x33) | two functions, `tcc -g -c`, `readelf -wL` | batch26 |
| 5 | memory-only operands take a register, wrong code: `fldcw %al` is d9 e8 (fld1), also clflush, invlpg, lgdt, prefetcht0 (an OPT_EA-only template matches OPT_REG8 == 0) | `fldcw %al` (GNU as: operand type mismatch) | batch23 |
| 6 | `.long sym` on x86_64 gives R_X86_64_32S (GNU as: R_X86_64_32) | `.data; .long sym` | batch27 |
| 7 | a data directive without operands is refused (`.byte`, `.long`, `.quad`, `.ascii`); GNU as emits nothing (macros with an empty :vararg) | `.byte` alone | batch32 |
| 8 | an asm label of a top-level asm block, then a declaration naming it with `__asm__("mylab")`: "unresolved reference" unless the asm has .globl | `__asm__("mylab: ret"); void g(void) __asm__("mylab");` | batch19 |
| 9 | encodings unlike GNU as: `smsw %ax` in 32-bit code lacks 0x66; `ltr %eax` refused on x86_64; `str %rax` gets REX.W | the three lines | batch22 |
| 10 | under -mrtd a plain declaration and a stdcall one conflict (gcc accepts) | `void f(int); void __attribute__((stdcall)) f(int);` with `-mrtd` | batch19 |

10 is in batch19's own -mrtd code, not in mob: by rule 2 it is squashed
into that commit, not sent as a patch of its own. Already fixed by later
batches, so not in the list: `mov %fs,(%rax)` (batch20-22), movhps with
a register (batch23). Not bugs, so not in the list: the series' inliner
ignoring noinline (group D), code after a label reached only from dead
code (tcc keeps it).

batch34 findings (the bug batch):

- **batch34 is based on batch33**, ten commits: items 1-9, and one for a
  bug found with item 10. Each fixes a mob bug: every reproducer was
  run on mob 79ba990 too (item 2's one-invocation case fails there as
  well as the two-step case that batch5 fixes). upstream-check.sh: all
  ten ok, and batch19's rewritten -mrtd commit. Merged with batch2 and
  batch3: `make test` ALL TESTS PASSED; i386: 99, 178, 189, 229-239,
  241, 244, 258, 260, 263, 265, 267 (compiled and run), 250-252,
  254-256, 262, 240 and 261 case by case (240 differs only in its old
  x86_64-register cases), 246, 247, m16test. The i386 run of 260 found
  that item 7 missed the 32-bit .quad loop ("64 bit constant"); fixed
  in that commit and rechecked. Exported to out/upstream/batch34 with
  mail.txt; batch19-33 re-exported (only batch19's -mrtd patch
  changed beyond hashes; its mail.txt got the stdcall sentence).
- Merge test lesson: resolve the batch3 tccpp.c conflict by hunk; `git
  checkout --ours tccpp.c` drops batch3's other tccpp.c changes (166
  failed).
- **Item 10 is squashed into batch19's "i386: -mrtd"** (new
  func_call_conv(): under -mrtd a plain non-variadic function compares
  as stdcall, also with regparm(n); a variadic one does not, as gcc).
  batch19..batch34 were rebased with --update-refs; the trees of the
  later batches changed only by that hunk, and every batch kept its
  commit count. With it came a mob bug of its own (the last commit):
  stdcall, fastcall, thiscall and cdecl were compared on every target,
  so `int f(int); int __attribute__((stdcall)) f(int x) {...}` was an
  error on x86_64; gcc ignores them there. Only ms_abi counts outside
  i386 now (C67 keeps the comparison: its backend uses stdcall).
- Item 8: a C reference takes the asm label's ELF symbol, whose binding
  the label keeps (local without .globl, as gcc); a C definition and
  two C declarations still join by name. The label's binding is
  applied when it is defined (update_storage in asm_new_label1), so a
  reference first is right too. One difference left: tcc's symbol of a
  label first referenced from C is STT_FUNC, gcc's STT_NOTYPE.
- Item 9 grew beyond its three lines: all 540 forms of sldt, smsw, str,
  lldt, ltr, lmsw, verr, verw and arpl (each suffix, 8/16/32/64-bit
  register, memory; .code16/32/64) now match GNU as, 188 encoded and
  352 refused by both. Two were wrong code: arpl in 64-bit code (63 /r
  is movsxd there) and lmsw %eax (GNU as: a word only). asmtest.S
  assembles to the same bytes.
- No series change; nothing ported: the reworked batches replace
  patches/tinycc after the last batch (user, 2026-12-10: from now on
  the mob bugs fixed in the batches are not ported to the series).

batch44 findings, and patches/tinycc replaced (2026-12-11):

- **The reworked batches are patches/tinycc now**: 269 patches (53+1
  bugfixes, 150 compatibility, 65 features; each commit takes the
  category of the old patch it came from, the new mob fixes are
  bugfixes). The linear series is upstream/batch44 followed by the
  commits of batch2 and batch3, cherry-picked with the merge test's
  resolutions (branch `reworked` of src/tinycc; same tree as the merge
  test). The old series stays as branch `patched-series` and in git
  history.
- **The old series' own tests** (217 in tests2, its pp and asm tests)
  run with the batches: 9 failures, none lost work except one: 163's
  `#pragma pack` in a static function, broken by batch38 (all unused
  statics are now saved as tokens; inline ones were already wrong in
  mob) -> batch44 commit 1. The others: 159 (the batches give gcc's
  `.o` target for `-E -MD`, the old expect was wrong), 160 (the batches
  write the `.ascii` lines in the `-S` output itself, which Kbuild reads),
  165/170 (dead references that only the old, larger const-prop and
  dead-code passes removed; gcc -O0 keeps them too), 166 (string index in
  an enumerator/array size/_Static_assert, which gcc rejects as well),
  196/206 (the `_MAX__`/`_WIDTH__`/`__WCHAR_MAX__` macros, cut on
  purpose in batch10/11; the kernel's only user, lib/math/div64.c's
  `__LONG_WIDTH__`, then takes its 16-bit-per-step path, correct but
  slower), 197 (`lea %ss:4(%eax)` keeps its prefix, as GNU as does).
- **The system build found five more**, in this order: the kernel's
  checksyscalls (`-E -x c - -Wp,-MMD`) listed stdin as a dependency
  (mob bug, batch44 commit 2); xe_module.c's MODULE_INFO static_assert
  (batch14's `__builtin_strlen` counted `"a" "" "b"` as 1:
  `cstr_cat()` takes length 0 as "up to the NUL"); nouveau's
  PUSH_ASSERT (batch39: `__builtin_constant_p(!(k & 2))` of a known k
  was 1 in a constant expression); the decompressor's `-pie` link
  (`(sym - label)(%reg)` lost its PC-relative flag: a mob bug the old
  series fixed in 0065, whose other parts batch35 covered; batch44
  commit 3). The two rework bugs are fixed in their own commits (a
  rebase with `--update-refs` from base; batch40's ref had to be moved
  by hand, the rebase left it on the old chain); 216 and 294 got a case
  each (294's in its own function with an enumerator: glibc's
  sys/cdefs.h redefines `_Static_assert`, which hid the bug).
- **Checks**: upstream-check.sh with I386CC ok for batch44 and for the
  rebased batch14 and batch39; each batch44 commit builds with
  `--config-bcheck=no`; 216, 294, 318, 319 pass with i386; the linear
  series passes `make test`. With the 269 patches, from clean trees
  (BUILD=build/rework, OUT=out/rework): x86_64 and i386 built
  completely (kernel, userland, X, browsers, ISOs);
  `scripts/devices-test.sh` 18 of 18 on both; the x86_64 self-hosting
  loop (AUTO=all: the guest rebuilt tcc and tld, then the kernel with
  them, 6092 tcc invocations in 13 min 54 s; generation 2 boots);
  the i386 loop the same (4851 tcc invocations in 7 min 51 s,
  generation 2 boots). Graphical session from each ISO's default
  entry, headless over QMP: xdm login as ada, JWM desktop, mlterm
  (tcc compiles and runs there), NetSurf on the test pages from the
  host (es.html 24/24 on x86_64, dom-api.html 42/42 on i386), links
  -g; `tests/netsurf/run.sh` with the reworked build's browser: 30 of
  30 pages pass.
- Exported: out/upstream/batch44 with mail.txt; batch14-43 re-exported
  (new hashes; content changed only in batch14 and batch39). Next free
  tests2 number: 320; pp: 28.

batch43 findings (group D, 0061/0066):

- **batch43 is based on batch42**, four commits. upstream-check.sh
  with I386CC: all ok; each builds with `--config-bcheck=no`. Merged
  with batch2 and batch3: `make test` ALL TESTS PASSED, 167, 237 and
  294-317 pass with i386 (313 x86_64 only). `i386self.sh`: test3
  passes; 148 and 240 fail as before. i386 kernel probe: **196 of 196**
  compile (irqflags.S now too); extra undefined symbols as batch41.
  Exported to out/upstream/batch43 with mail.txt.
- m16-check.sh's parts: `asm` (450 snippets vs GNU as, in .code16gcc,
  .code16, .code32 and .code64, both compilers) found the failures:
  addr32 unknown, cltq/jmpq unknown; after batch43 all 450 identical.
  `regparm` (gcc <-> tcc -mregparm=3 calls) passes in all three
  combinations, test 230 covers it. `codegen`, `files` and `link` need
  a gcc-built kernel tree, which no longer exists here; not run. The
  script and the snippet lists stay local (not for upstream).
- **The rework had lost parts of the series**: 0059's cltq, cdqe,
  jmpq, addr32 and data32 (batch20/22 merged the tables without them)
  and 0055's/0088's `.S` predefines (0088 was in no plan row). Found
  only by these checks; before patches/tinycc is replaced, the
  series' features should be compared with the batches (the kernel,
  GRUB and userland builds), as more may be missing.
- Commit 1 is a mob bug (callq *%reg got REX.W). Commit 3 goes beyond
  the series (whose pending_addr toggled the size): GNU as's rules
  for each mode were measured, including the errors ("redundant
  prefix"), the moffs form and R_X86_64_32 with addr32 in 64-bit code,
  rel16 for data16 jumps, and the default size of push/jmp/call/lret.
  Inputs GNU as refuses and tcc accepts: a lone data32/addr16 in
  .code64 (emitted as bytes), `data32 addr32` in that order.
- Commit 4 reads tccdefs.h for assembler files too and skips its C
  part (the existing `#ifndef __TCC_PP__` block) there, rather than
  the series' separate list of macros. gcc also defines __STDC__ for
  assembler files; tcc still does not (unchanged).
- Next in group D: none left. Then the reworked batches replace
  patches/tinycc and the kernel build is verified. Next free tests2
  number: 318; pp: 28.

batch42 findings (group D, 0128):

- **batch42 is based on batch41**, one commit. upstream-check.sh with
  I386CC: ok; builds with `--config-bcheck=no`. Merged with batch2 and
  batch3: `make test` ALL TESTS PASSED, 167 and 294-317 pass with i386
  (313 x86_64 only); the conflicts are batch40's. `i386self.sh`: test3
  passes; 148 and 240 fail as before. i386 kernel probe as for
  batch41. Exported to out/upstream/batch42 with mail.txt.
- Root cause: save_lvalues() (grischka, 9670d102, "save any lvalues
  from return expressions") copied every symbol lvalue on the value
  stack before each cleanup call, so an assignment's destination
  below a statement expression became a temporary (r and `+=` left
  unchanged). A second bug of the same code, not in 0128: with a
  forward goto out of the scope, block_cleanup() emits the goto
  path's cleanups first, the copy was made there only, and the
  normal path read an unwritten temporary (mob prints garbage).
- Fix: save_lvalue() copies vtop only, called by prev_scope() for a
  statement expression before block_cleanup() and by return when
  cleanups run; try_call_scope_cleanup() no longer calls it. 0128's
  asg_dst list is not needed, and neither is batch40's cur_inl->vbase
  (removed). 0128's kprop hunk (`if (0) { efault: ... }` reached by
  an asm goto) is not needed: batch39 forgets at labels in statements;
  a get_user_inline()-shaped probe prints what gcc -O2 prints.
- Next in group D: 0061/0066 (batch43). Next free tests2 number: 318.

batch41 findings (group D, the inline helpers: 0056, 0117, 0151, 0073b, 0074a, 0122):

- **batch41 is based on batch40**, nine commits. upstream-check.sh
  with I386CC: all nine ok; each also builds with
  `--config-bcheck=no` (the first draft of commit 1 used
  do_bounds_check unguarded; i386self.sh, which configures without
  bounds checking, found it). Merged with batch2 and batch3: `make
  test` ALL TESTS PASSED, 167 and 294-316 pass with i386 (313 is
  x86_64 only); the conflicts are batch40's. `i386self.sh`: test3
  passes; 148 and 240 fail as before. Exported to out/upstream/batch41
  with mail.txt; out/upstream/batch40 re-exported (302's test gained
  an `#else` for targets without the asm).
- The series' helpers are split by operation: memcpy/memset
  (gen_struct_fill() next to gen_struct_copy(), also for initializer
  zeroing), i386 shifts (gen_shift64()), signed division by a power
  of two (all 32-bit targets), i386 division by a 32-bit constant
  (TOK_UDIVL: two `div`), u64 to floating point (x87, both x86),
  float/double to u64 (x86_64). Left as calls: long double to u64
  (__fixunsxfdi), a divisor above 32 bits, and on i386 every float to
  integer conversion (mob's own helpers).
- 0117's other parts became commits 8 and 9: a static function of
  one return statement given a constant is inlined (the kernel's
  `x / ieee80211_tu_to_usec(SLOT_TU)`), and a statement expression
  without an effect is dropped (`rounddown(s, 1 << bb->shift);` in
  block/badblocks.c). Commit 8 also lets static functions be inlined
  inside small inlined bodies (only bodies over 192 token words count
  for inl_static); test 304 needed that.
- Commit 9 probes with fold_function()'s nocode_wanted == 1 and
  fold_pure; stores to locals below the probe's loc are allowed (c.i
  is unsigned: compare as int, test 316's drop() has no local before
  it). Found on the way and folded in: atomic builtins and cleanup
  calls did not clear fold_pure (stdatomic tests), a volatile read
  must (checked in gen_cast(), which every read goes through), and
  mem_inline() must not inline under nocode_wanted.
- Kernel probe (196 i386 objects, as for batch40): 195 compile
  (irqflags.S as before); the extra undefined symbols went from
  memset/memcpy/__*di3 to 3 memcpy calls and one defined kernel
  function. The memcpy calls are native_write_gdt_entry()'s `size`
  set in a switch on a constant: batch39's known state forgets at
  every switch, even a constant one. The i386 kernel defines memcpy,
  so they link.
- Next in group D: 0128 (save_regs root cause), 0061/0066; then the
  reworked batches replace patches/tinycc and the kernel build is
  verified. Next free tests2 number: 317.

batch40 findings (group D, the inliner: 0115, 0155, 0157, 0230):

- **batch40 is based on batch39**, eleven commits. upstream-check.sh
  with I386CC (from batch39's third commit on): all ok. Merged with
  batch2 and batch3: `make test` ALL TESTS PASSED, 167 and 294-307 pass
  with i386; the conflicts are batch39's (in tccpp.c keep HEAD's
  `st = arg_expanded(nested_list, s);` without the `add_var:` label that
  batch3 drops). `i386self.sh`: test3 passes; 148 and 240 fail as
  before. Exported to out/upstream/batch40 with mail.txt.
- 0115's 2000+ lines split: commits 1-6 are what an inlined body meets
  (asm constraint ranges, default suffix, %a rip-relative, asm outputs
  after inputs, &sym != 0, known addresses), 7 the inliner, 8-10 the
  static-function rules (0115's tested constant, 0155, 0157), 11 0115's
  "struct kkill cond" loop rule. 0230 (RC_TYPE for a long double
  result) is folded into 7.
- inline_call() replays the kept token string (bodies are no longer
  freed after gen_inline_functions); the parameters are a scope of
  their own, so constants become batch39 known locals; the caller's
  locals and labels are unlinked around the body and relinked; returns
  join into the result variable's state. Locals' space is given back
  (inl_loc_min keeps the frame), except with -b. Works with -g (the
  anonymous result variable is no debug symbol: tccdbg skips
  v >= SYM_FIRST_ANOM).
- The static-function heuristics are token scans of the body cached in
  InlineFunc (cond: parameters tested; named: parameters mentioned;
  kcond: an if of a constant condition), with limits 1024 (tested
  constant) and 192 token words (constant if, ignored argument); no
  inlining of static functions from inside such an inlined body.
- 0157's case needs commit 10 to inline the stub too: its stub is not
  always_inline and tests nothing; a stub given an address it never
  names is inlined, and that argument gets no store.
- Bug found in batch39, fixed in its third commit (re-exported):
  known_label() applied the kill bitmask by index after known_and() had
  compacted the list, so a pending goto past the label could keep the
  wrong local (a loop that did not end); kills now come before the
  joins, 296 has the case.
- Kernel probe: 195 of 196 sampled i386 kernel objects compile with the
  batch40 tcc (irqflags.S needs a later batch); the only extra
  undefined symbols are memset/memcpy/__*di3 (the inline helpers, next)
  and three defined kernel functions.
- Next in group D: the inline helpers (0056, 0117, 0151, 0073b, 0074a,
  0122), 0128, and 0061/0066; then the reworked batches replace
  patches/tinycc and the kernel build is verified. Next free tests2
  number: 308.

batch39 findings (group D, constant propagation: 0113, 0127, 0130, 0149):

- **batch39 is based on batch38**, three commits. upstream-check.sh
  with I386CC: all three ok. Merged with batch2 and batch3: `make test`
  ALL TESTS PASSED, 167 and 294-296 pass with i386. batch2 conflicts
  now too: in unary() keep both batch2's put_extern_sym() of a defined
  label and commit 3's `kaddr = 1`; in decl_initializer_alloc() take
  batch2's cleanup code after commit 1's `p.sym = sym;`. batch3's
  conflicts are batch38's. `i386self.sh`: test3 passes; 148 and 240
  fail as before. Exported to out/upstream/batch39 with mail.txt.
- Rewritten from scratch, not from 0113's 1270 lines: no Sym fields,
  no snapshots in the series' KSnap/kacc form, no kscan_labels pass over
  every body, no pragma deferral. The state is `struct known`, up to 16
  {Sym *, value} entries, copied on the C stack at joins; kval() hooks
  gv, gen_op, gen_cast, vstore, condition_3way, __builtin_constant_p
  (not in a constant expression: that is 0149), asm inputs (not
  m/o/V/Q) and the switch value. Entries go when their scope pops
  (prev_scope and prev_scope_s), at the function start and end.
- Works with bounds checking (`-b`): the series turned kprop off there,
  the tests and btest/test1b pass with it on.
- Commit 2 reuses batch38's dead_loop reader (dl_read()); it watches
  only the names of the known locals, so it cannot overflow. A loop or
  switch with a label in it forgets everything.
- Commit 3 handles only labels directly in the function body (the rest
  of the body is read ahead for later mentions and assignments); labels
  in statements forget everything when they have state. Pending
  accumulators of forward gotos (and asm gotos) are joined at such a
  label, which closes the gap of 0130 (a forward goto past the label).
  A function with a computed goto forgets everything at such labels.
- Bugs found on the way, fixed in the commits: an `int` value went to
  the list as unsigned (`(cond ? (uint32_t)v : (int32_t)v)` is unsigned
  in C; test1 longlong_test caught it); a `continue` in a do-while
  reached the condition with the body's end state.
- The kernel cannot be compiled with this branch alone (cpufeature.h
  `"i"(bit)` needs the inliner, batch40), so the kernel cases
  (copy_fpstate_to_sigframe's `retry:`, get_user_inline's `efault:`)
  are only covered by the tests until the series is replaced.


- **batch38 is based on batch37**, eight commits. upstream-check.sh
  with I386CC: all eight ok. Merged with batch2 and batch3: `make test`
  ALL TESTS PASSED, 167 and 287-293 pass with i386. The batch3 merge
  has a new conflict in decl(): batch3's "also when a declaration has
  created it" (`sh_flags |=`) goes into the section block that commit 4
  moved above the inline/static split. `i386self.sh`: batch37's
  results (test3 passes; 148 and 240 as before). Exported to
  out/upstream/batch38 with mail.txt.
- Order changed from the plan: the inliner and constant propagation
  (0113 ...) depend on 0034/0036, so the dead-code group came first;
  batch39 is constant propagation (0113, 0127, 0130, 0149), batch40 the
  inliner (0115, 0155, 0157, 0230).
- 0042 dropped: mob's gen_opic already folds `x & 0` and `x * 0`, its
  probe passes on mob.
- 0034 reworked without the series' replay helpers: dead_loop() reads
  the loop ahead (statement-level label, goto and &&label scan, up to 8
  each) and gives the tokens back; nocode_loop keeps gind() from
  turning code on. Labels of such a loop get jind -1, and a later goto
  or && to one is an error ("label 'x' is in a loop without code").
  case/default make the loop live unless they belong to a switch of
  the loop.
- 0035 reworked without the pre-scan: with a constant switch value
  only the first matching case (or the default when none matched
  before it) calls gind(); the dispatch is one jump.
- Commit 4 is a mob bug found while doing 0041: a static inline
  function with a section attribute went to .text (and a section it
  created kept data flags, so a later non-inline function there
  crashed when called).
- 0041 reuses InlineFunc (sec, is_static); `used` is now a FuncAttr
  bit; alias targets are referenced from the pending-alias list.
- 0036 reworked: the value goes in the function type's c (unused for
  function types), one FuncAttr bit func_fold, and the fold applies to
  calls of a symbol without VT_EXTERN and not weak, which excludes
  __typeof aliases without the series' token tie. The probe rejects
  bodies with braces or brackets (VLA lengths would generate code at
  file scope) and runs at nocode_wanted == 1; side effects (a call not
  folded, vstore) clear fold_pure. No -g exclusion; 291 passes with
  -g, -gdwarf and -b. Bug found by test3/test1b: after a string
  literal decl_initializer_alloc leaves an unget string on the macro
  stack, so the probe reads to its TOK_EOF before end_macro().
- 0040 is a few lines in decl() using the same bit; not for weak
  definitions or TCC_OUTPUT_DLL (interposition).
- 0143 reuses InlineFunc too (data entries have a non-function sym);
  scalar initializers are deferred as well, flexible array members are
  not excluded (type_size >= 0 suffices).

batch37 findings (group D, the i386 code size: 0132, 0134):

- **batch37 is based on batch36**, ten commits, one per trick.
  upstream-check.sh with I386CC: all ten ok. Merged with batch2 and
  batch3: `make test` ALL TESTS PASSED; i386 as for batch36 plus
  282-285, m16test. A static i386 musl tcc built by the new i386-tcc
  (`i386self.sh`) has batch36's results (test3 passes). Exported to
  out/upstream/batch37 with mail.txt.
- Sizes (C code of the kernel's real-mode setup / i386 code of tcc.c):
  batch36 32437 / 362556; xor 31974 / 356049; test 31780 / 352918; cmp
  in memory 31041 / 345567; regparm args 29049; relaxation 26787 /
  312749; prologue sub 26338 / 309965; jump to next 26310 / 309767; asm
  functions 25942; load after store 25505 / 308576; -m16 abs 24690.
  Compile of tcc.c 41 -> 43 ms. The setup built by batch36 does not
  link (over 64 sectors); with batch37 setup.bin is 27033 bytes, _end
  0x7d30, and it boots in QEMU (setupboot.sh: setup relinked from the
  build's objects, bzImage with the build's vmlinux.bin).
- The tests compare results with gcc -m32 and count the instruction
  forms in small functions (reading the function's bytes, as 192), so
  each fails without its change; that made 282 and 283 i386 only (the
  forms are i386 code). Their expect files are tcc's; every result line
  equals gcc -m32's, the form lines differ as gcc -O0 emits other code.
  The form checks were added to every commit by rebuilding the ten
  commits from their own trees (no rebase conflicts in the shared
  tests).
- Design changes from the series: relaxation is in gfunc_epilog with
  the jumps recorded by gjmp/gjmp_cond/gjmp_addr; the iteration maps
  targets through the jumps before them (the series' first version
  mapped nothing, see 0134); the line rows are recorded as events and
  replayed after the move (DWARF and stabs, checked with dbgcmp.py and
  stabcmp.py: tccgen/tccelf/tccpp rows and blocks on the same
  instructions). A function with asm is relaxed unless the assembler
  folded an address of its section into the code
  (gen_relax_asm_fixed(): resolved branches, label differences, ".",
  alignments, .org); the series' "local labels keep their symbols"
  workaround is not needed, since the local-label relocations are made
  section-relative at the end of the file ("tccelf: relocations against
  local labels use the section symbol"), after relaxation.
- load after store: the notes are narrowed when a narrower load into the
  same register takes the low bytes (the series' test3 crash).
- -m16 absolute operands: modrm 6 + R_386_16 when the address fits 16
  bits, as GNU as .code16gcc; the linker already range-checks R_386_16.
- Next in group D: the inliner/constant propagation (0113, 0115, 0127,
  0130, 0155, 0157, 0230, 0149), dead code (0031, 0034-0036, 0040-0042,
  0143), the inline helpers (0056, 0117, 0151, 0073b, 0074a, 0122),
  0128, and 0061/0066.

batch36 findings (0207, 0078, and gaps found by batch35):

- **batch36 is based on batch35**, three commits. upstream-check.sh: 1
  and 3 ok, 2 "passes-without-fix" as expected (its test only fails
  with a static musl tcc). Merged with batch2 and batch3: `make test`
  ALL TESTS PASSED; i386 as for batch35 plus 279-281 (compiled and
  run), 240 (only its old x86_64-register cases differ), 261, m16test.
  Exported to out/upstream/batch36 with mail.txt.
- Commit 1 (0207): wider than the plan's note. Mob also gave `.set a,
  b+4` then `.long a` an absolute 4 with no relocation, and chains
  (`.set c, a+8`) and a target defined later were wrong. Not 0207's
  retargeting alone: a is an alias (table by ELF symbol index, last
  entry counts, a redefinition ends it; per-pass snapshot for the
  batch35 passes); a reference after the .set reads b + off, the
  relocations made before it move to b at the end of the file
  (asm_end_aliases() from tccelf_end_file(), before the local-label
  pass), with the first .set as GNU as. An alias of a still undefined
  symbol is not written (GNU as drops it too). Compared with GNU as on
  both arches: the same except relocations against a named local target
  (GNU as: section symbol), the known named-local difference.
- Commit 2 (0078): kept the series' design (musl's state symbols given
  tcc's addresses before libc.a is searched, MAP_32BIT run memory on
  x86_64), shorter, and the MAP_32BIT memory only when the state is
  shared (the series used it in every musl x86_64 tcc). Reproduced and
  checked with static musl tcc builds made in the scratchpad (i386 from
  build/i386/musl, x86_64 from a scratch musl build): without the fix a
  pipe loses all but the first line and malloc-heavy programs crash;
  with it, the test, `tcc -run tcc.c -run`, and tests2 (231 tests, 4
  fail for the static setup only: 148 needs a DSO, 176/266 need gcc as
  $(CC)). The mail asks whether upstream prefers reading the running
  tcc's own symbol table instead (needs an unstripped tcc).
- Commit 3: the 32-bit .quad took one number only ("64 bit constant";
  the kernel's boot header.S and reboot.S); now a constant expression,
  as GNU as (which also refuses symbols there).
- **Two corrections squashed into earlier batches** (rule 2), with
  batch11..batch36 rebased with --update-refs (every batch kept its
  commit count; batch11..35 re-exported, only these patches changed
  beyond hashes and hunk offsets, and batch25's 0009 by its context;
  the batch11 and batch22 mails got a sentence/count):
  batch11 "tccdefs.h: gcc's integer type macros" gave glibc's
  int_fast16/32 types (long on x86_64) also in a tcc configured for
  musl, where they are int (found by 203 under the static musl tcc):
  now `#if CONFIG_TCC_MUSL` (a column-0 line, decided when tcc is
  built). batch22 "the 64-bit table forms that 32-bit code has too"
  missed ud1 (the kernel's entry_32.S has `ud1 (%edx), %eax`): case in
  237. The rewritten commits were checked one by one.
- Kernel i386 .S comparison (kcmp.py) after batch36: 18 same, 14
  differ, 3 fail, and those only because the .incbin files are not in
  the comparison setup: no file fails in tcc any more. entry_32.S is
  now the same (ud1); header.S and reboot.S assemble and differ in the
  known ways (named locals, R_386_16 against L.. labels).
- Not done: ud0 (no entry at all in tcc).

batch35 findings (group D, the multi-pass assembler):

- **batch35 is based on batch34**, nine commits (old 0169 needs none,
  see below). upstream-check.sh: all nine ok. Merged with batch2 and
  batch3: `make test` ALL TESTS PASSED; i386: 99, 178, 189, 229-239,
  241, 244, 258, 260, 263, 267, 270, 271, 273-275, 277 (compiled and
  run), 230/231 with their flags, 265, 272, 276, 246, 247 by hand,
  250-252, 254-256, 262 through make, 240 and 261 case by case (240
  differs only in its old x86_64-register cases), m16test (i386-tcc
  with the musl headers). Exported to out/upstream/batch35 with
  mail.txt.
- Not one pass, as the D row planned: GNU as's results for labels
  defined later (the size of a jump, an alignment after it, .skip of a
  difference) need relaxation, so the passes stay but only start when
  a statement or file uses such a label; everything else is assembled
  once as before. A pass rolls back section data, asm_data_end and the
  frags (not symtab/strtab: entries are referenced by index), the
  labels defined in place, the pushed asm symbols (reused in order by
  the next pass, so no duplicate ELF symbols), macros, \@, ind, the
  sections, the code mode and the DWARF line state. A file is read
  again: preprocess_restart() seeks the bottom file back (a pipe is an
  error), a string input is copied before the first pass because
  handle_eob() writes into its buffer.
- Jumps (commit 4) follow GNU as's relax_segment(): a forward jump is
  short first and long for good once it does not reach; its distance
  uses the previous pass's values unless an alignment of the section
  lies between (GNU as's "region": labels behind an alignment do not
  move with the jump). A backward jump out of reach in a pass with long
  forward jumps is deferred (asm_pass_defer(); a last strict pass
  reports it), as is a .org going backwards. Random files of jumps,
  alignments, .org and labels in 64, 32 and 16-bit code (gen.py in
  the scratchpad): about 1300 files as x86_64 and 1000 as i386 (1840
  assembled, the rest rejected by GNU as), the same bytes and
  relocation count as GNU as, every file GNU as rejects rejected too.
- 0169 (16-bit forward branches, jecxz) needs no commit: the passes
  resolve them without relocations, byte-equal to GNU as (GRUB's
  L_done). The 0201 "late" differences are commit 5; the .org fill
  (0177 part) commit 6.
- Commit 7 (0191): no relocation for a call to a local label, forward
  too (asm_pass_call()); a relocation for a call to a global and for
  any branch to a weak symbol. The weak case is a mob bug: a jump to a
  weak symbol defined before it was resolved in place.
- Two mob bugs found while checking the old patches (commits 8, 9):
  .file left PARSE_FLAG_TOK_STR off, so every later string was "string
  constant expected" (0177 had it hidden in its message); .quad sym - .
  on x86_64 was an R_X86_64_64 with the offset subtracted (now
  R_X86_64_PC64).
- The i386 kernel .S files (build/i386/linux, gcc -m32 -E, then GNU as
  and i386-tcc, PROGBITS sections compared; kcmp.py in the
  scratchpad): batch34 6 same, 11 failed; batch35 17 same, 12 differ,
  6 fail. Left, none about the passes: named local symbols are not
  turned into section symbols (getuser/putuser __ex_table, wakeup_32,
  head_32 GOTOFF gdt), R_386_16 against L.. labels (16-bit code), the
  vdso .eh_frame (tcc writes none from .cfi_), the 32-bit .quad takes
  only a number ("64 bit constant", header.S, reboot.S), ud1 with
  operands.
- Other GNU as differences seen, not changed: x86_64 jmp/call to a
  local label of another section is PLT32 (GNU as: PC32); .type
  @gnu_indirect_function is ignored; .byte overflow is not diagnosed;
  the DWARF line table of an asm file lacks its first line (also in one
  pass).
- No series change (the series has these as 0009...0216 already).

batch30 findings (0054+0179 -S, the assembler parts it needs):

- **batch30 is based on batch29.** upstream-check.sh: all five ok (the
  first run failed test1b from commit 2 on: the addend loop stepped a
  pointer below the relocation array, which -b reports; now an index).
  Merge with batch2+3: `make test`, the i386 runs of 99, 178, 189,
  229-239, 241, 244, 246, 247, 250-252, 254-256 and m16test pass
  (2026-12-10).
- **Mob bug (commit 2):** for a %rip operand followed by an immediate
  (`movl $1, var(%rip)`) asm_opcode1() adds the correction (-size of the
  immediate) in place only; GNU ld ignores in-place bytes for RELA, so
  the object linked by gcc stored to the wrong address (test printed
  "0 262145 0 2", now "1 4 2 0" as with GNU as). Already in the series
  as fix 120 item (8), inside the inliner patch 0115 (test case in 164);
  nothing to port.
- Commit 3: `call sym@PLT` (i386) and `.long sym@PLT` give PLT32
  (before: suffix ignored, absolute in data), x86_64 sym@GOTPCREL in
  %rip operands and data; gas picks (REX_)GOTPCRELX for instructions.
- Commit 4 reworks 0179 (no ppfp: -S sets output_asm with output type
  OBJ, tcc_output_file() writes asm_output_obj(), default name file.s;
  .skip for NOBITS since tcc has no .zero; sorted name pass for
  duplicate locals; local names that are no assembler names, the i386
  -fPIC GOT labels, become .Ltcc.sym.N; R_386_GOTPC written as
  _GLOBAL_OFFSET_TABLE_; PLT32 as sym@PLT). TLS relocations are an
  error; a global name with `$` (03_struct's fred$) assembles with GNU
  as only.
- Verified: tcc built from its -S output through tcc and through GNU as
  gives the same tcctest output (x86_64) and compiles the same objects
  (i386, with and without -fPIC); the tests2 programs built from their
  -S output print the same as built directly, 222/228 x86_64 and
  222/226 i386 (the rest: TLS 144/146, 03_struct's `$`, tests without
  main or that GNU ld refuses as -c objects too, 230/185 needing
  -mregparm=3, which agree with it).
- Commit 5: the asm statements' text (operands substituted) collected
  in tcc_assemble_inline() and written in a comment, `*/` broken.
- Next: 0124+0125 `__int128` (batch31).

batch29 findings (0071 i386 -fPIC; -S left for batch30):

- **batch29 is based on batch28.** upstream-check.sh: all four ok (the
  first run failed cross-test: a scripted edit had dropped the TLS
  #endif in gen_modrm, which only i386-win32 noticed; fixed in commit 1).
  Merge with batch2+3: `make test`, the i386 runs of 99, 178, 189,
  229-239, 241, 244, 246, 247, 250, 251 and m16test pass (2026-12-10).
- Not 0071's model (every symbol sym@GOTOFF(%ebx), prologue loads %ebx):
  that breaks extern data in shared objects. Mob already has i386 PIC
  code behind CONFIG_TCC_PIC (thunk per access, GOT, PLT, %ebx saved);
  commit 1 makes it run-time (`PIC` = pic && !M16, 0 on PE; SAVE_EBX in
  the prologue size), -fpic/-fPIC/-fpie/-fPIE/-fno-* only on x86 ELF,
  __PIC__/__PIE__ values as gcc. Without the options and for i386-win32
  the objects are byte-identical to batch28.
- Commit 2: sym_is_local() (static/hidden/internal) as on x86_64, so the
  kernel's all-hidden -fPIE/-fpic code has no GOT/PLT relocations.
- Commit 3: __x86.get_pc_thunk.* defined weak hidden in
  .text.__x86.get_pc_thunk.* per object (before: GNU ld -shared made
  DT_TEXTREL from a tcc -fPIC object).
- Commit 4: ExprValue.reloc for @GOTOFF/@GOT; _GLOBAL_OFFSET_TABLE_ ->
  R_386_GOTPC plus the field offset in the instruction (asm_opcode()
  wrapper records the start; 0 in data), as GNU as. tcc gives R_386_GOT32
  where gas gives GOT32X.
- Not run: -fPIC with -b / -ftest-coverage on i386 (the musl wrapper
  does not link their runtimes; the code is mob's, only made run-time);
  the real decompressor and vDSO were not rebuilt with this batch.
- No mob bug and no series change (the series keeps 0071's model).

batch28 findings (0167, 0183+0197; "ask Matz" items, the cover mail asks):

- **batch28 is based on batch27.** upstream-check.sh: both ok. Merge with
  batch2+3 (same two conflicts): `make test`, the i386 runs of 99, 178,
  189, 229-239, 241, 244, 246, 247 and m16test pass (2026-12-10).
- ms_abi: no second copy of the Win64 code as in 0167. The PE functions
  of x86_64-gen.c become w64_sret/w64_call/w64_params, built on ELF too;
  the SysV gfunc_* hand ms_abi functions to them. On ELF w64_call takes
  the argument area per call (sub/add %rsp), an ms_abi function saves
  %rsi, %rdi, %xmm6-15 below %rbp; variadic ms_abi definitions are
  refused. PE objects (212) and ELF objects without ms_abi (223) are
  byte-identical to batch27. Test 248 is the series' 187 (cltq replaced:
  mob's assembler lacks it); old tcc segfaults on it.
- -mcmodel=large: sym_is_far() = the symbols otherwise reached through
  the GOT (hidden ones stay PC-relative, unlike 0183); one helper
  gen_sym_addr() (movabs or GOTPCREL) for load/store; gen_opf() loads a
  far operand into a register first, so 0183's REX/prefix reordering is
  not needed; inline asm "m" operands at a far address reuse the
  VT_LLOCAL register path (0197 did it in tccasm.c). Test 249 (reader of
  the relocation types + run). A tcc built with -mcmodel=large gives the
  same tcctest output; all tests2 programs run the same with the flag.
- No mob bug and no series change.
- Next: the other "ask Matz" items (0071 i386 -fPIC, 0054+0179 -S,
  0124+0125 `__int128`, 0026+0055 GNU as macros split), 0207, 0078, then
  group D.

batch27 findings (fix 92, 0063 rest, 0033, 0025+0077+0096):

- **batch27 is based on batch26.** upstream-check.sh: all six ok. Merge
  with batch2+3 (same two conflicts): `make test`, the i386 runs of 99,
  178, 189, 229-239, 241, 244, 246, 247 and m16test pass (2026-12-10).
- **Mob bug found with fix 92**: on x86_64 an "m" operand reached through
  a pointer whose address register is r8-r15 was substituted as
  "(%mm0)".."(%mm7)" (the names came from the first eight register
  tokens; %a too). Test 243. The series has it too.
- Fix 92 reworked: the value of an "m" input without a register for its
  address is copied with vstore() (any scalar size, floats included)
  instead of word loads. The series' version refuses float inputs and
  reads the second word of an 8-byte input from the wrong stack slot
  (i386: wrong high word; checked with a long long probe).
- -E -MD: target file.o (or -MT), file named after -o or the source, as
  gcc. Test 245.
- Register aliases: a table of { name, register } in tccasm.c, freed in
  tccgen_finish(); set_symbol() takes "X = %reg" and "X = alias" on x86
  only (riscv uses % for %hi()), a plain value clears the alias. Cases in
  159 and 232 match GNU as.
- Global register variables: x86 only (store() needs the hardware
  register number), integer and pointer types; SymAttr's last spare bit
  becomes regvar, set only on such globals. Test 246 (two units, -run).
- 0025+0077+0096 as one commit in tccelf_end_file(): relocations against
  ".L*" and "L..*" labels go to the section symbol (an existing one is
  reused) with the offset in the addend (in place on i386), the labels
  are dropped; on i386 a label with an 8/16-bit relocation keeps its
  symbol. No per-statement fixup is needed upstream (no multi-pass inline
  asm there). Test 247 (reader on both arches + the i386 jecxz run).
- **Found, not fixed**: `.long sym` on x86_64 gives R_X86_64_32S where GNU
  as gives R_X86_64_32.
- Next: the "ask Matz" items and group D. The r8-r15 fix and the reworked
  fix 92 are in the series as fixes 185 and 186 (2026-12-10).

batch26 findings (mob bug found in batch25):

- **batch26 is based on batch25**, one commit; the tccdbg.c part applies to
  mob unchanged. upstream-check.sh ok; merge with batch2+3: `make test`,
  the i386 runs and m16test pass (2026-12-10).
- dwarf_reloc() takes the value: in the addend on RELA targets (field 0),
  in place on REL ones; the stabs relocation likewise. All tcc linkers add
  the field and the addend (add32le/add64le), so tcc linking is unchanged.
  The DW_LNE_set_address relocation keeps addend 0 (its field is 0).
- Checked: tcc -c objects with -g, -gdwarf(-4), -gstabs link with gcc and
  run; gdb breaks and prints locals in two units; 112 backtraces with
  -gdwarf/-gstabs the same as before; arm64/riscv64/arm/win32/osx cross
  compilers build (arm64 warnings pre-existing).
- **Found, not fixed (mob bug)**: `tcc -r a.o b.o` writes a .eh_frame GNU
  ld rejects ("error in x.o(.eh_frame); no .eh_frame_hdr table will be
  created"), also without -g and before this fix: the second unit's FDE
  is relocated against a section symbol with value 0x28. Also seen: the
  DWARF line table ends at the start of the last function, not its end
  (before and after the fix).

batch25 findings (groups B and C leftovers, 0193):

- **batch25 is based on batch24.** upstream-check.sh: all thirteen ok (the
  string commit's error cases in 240 were dropped: old tcc refuses those
  lines with the same message). Merge with batch2+3 (same two conflicts):
  `make test`, the i386 runs of 99, 178, 189, 229-239, 241 and m16test pass
  (2026-12-10).
- **Mob bugs**: `call *%gs:16` assembled as a direct call; an instruction
  that also has a form without operands fell back to it when no form fitted
  (`ret $0x10000` -> `ret`, `nop %eax` -> one-byte nop); `jecxz` in .code16
  was `jcxz` (no 0x67); `jrcxz` and `jcxz` were missing; forward `loop` and
  `jecxz` were "invalid displacement" (now an R_*_PC8 relocation).
- 0068 redesigned: only a constant wider than 32 bits is cut to the size of
  a b/w/l operation (arith and OPC_B/OPC_WLX entries), next to batch24's
  imm8 rule; 64-bit operations keep the batch24 range error.
- 0072 split by item; already done elsewhere: segment register statements
  (batch8/9), x87 "t"/"u" (batch16), R_386_8/16 in the linker (batch20).
  Still open: fix 92 (an "m" input with no register left for its address,
  busybox MULADD: "asm constraint 7 ('m') could not be satisfied").
- invpcid: its 0x66 is part of the opcode (p66 not for 0F38/0F3A entries);
  rdpid and invpcid get no operand size prefix in 16-bit code.
- 0193 redesigned as GNU as works: a table of operand patterns (s source,
  d destination with %es only, a accumulator that may be left out, x
  (%dx)); the memory operands give only the address size and the source
  segment (%ds dropped), as GNU as, which also takes `lodsb (%edi)` or
  `4(%esi)`. Segment overrides are now kept per operand.
- **Found, not in this batch (mob bug)**: on x86_64 (all RELA targets) the
  relocations tccdbg.c makes for .eh_frame, DWARF and stabs keep the value
  in place with addend 0. tcc's own linker adds both, GNU ld uses only the
  addend: every FDE of a `tcc -c` object starts at .text+0, and gcc/ld 2.47
  refuse to link it (".eh_frame_hdr refers to overlapping FDEs"); with -g
  the debug addresses are wrong too. Reproduced on mob 79ba990 and on the
  series' tcc.

batch24 findings (group C, AVX-512):

- **batch24 is based on batch23.** upstream-check.sh: all eight ok. Merge
  with batch2+3 (same two conflicts): `make test`, the i386 runs of 99 and
  229-239 and m16test pass (2026-12-10).
- **Target**: the AVX-512 files of Linux (lib/crypto/x86 aes-ctr, aes-xts,
  chacha-avx512vl; arch/x86/crypto aes-gcm-vaes-avx512, aria-gfni-avx512).
  Upstream tcc has no .macro, so the check takes the 2248 distinct
  instructions of GNU as' disassembly (scratchpad k512/, pp.sh preprocesses
  with the i386 kernel build's generated headers): all the same as GNU as.
  chacha-avx512vl (no macros) assembles whole: every non-jump instruction
  the same; forward jumps to local labels stay relocations and `.balign
  4,0x90` pads with nops (other groups), `.type sym STT_FUNC` without a
  comma is refused (other group).
- **Mob bugs**: `add $0xffffff80,%rax` and `push $0xffffff80` in 64-bit code
  were assembled as -128 (wrong code; now "operand out of range" as GNU as
  refuses them); `bswap %r10` refused. Also `$0xffffff80`/`$0xff80` now take
  the 8-bit form of 32/16-bit operations as GNU as.
- **EVEX flags** from GNU as (scratchpad evprobe.py): OPC_EN1..16 (constant
  disp8 scale), OPC_ENV/ENV2/ENV4/ENV8 (vector length / 1,2,4,8), the U
  variants (no masking), OPC_EVEXW1; OPC_EVEX on an SSE entry is a form only
  EVEX has, tried for EVEX operands or when nothing else fits (vpsllw
  $1,(%rax),%xmm1; vmovq from memory 66 0f 6e as GNU as). The half-vector
  OPC_XMMRM source is ymm for zmm (vpmovzxbw), else xmm. instr_type is full:
  bits 26-29 scale, 30 EVEX.W, 31 OPC_VEXL1.
- **Comparisons**: 5454 (64-bit) and 1611 (32-bit) EVEX forms, 185+178 mask
  and AVX-512-only forms, masks, all the same; 3073 invalid forms refused
  by both.
- Not done: embedded broadcast {1toN}, rounding {rn-sae}, vpcmp aliases
  (vpcmpltuq), vpclmul aliases (vpclmulhqlqdq), the rest of AVX-512.
- Next in group C: 0193 (batch25), then group D.

batch23 findings (group C, VEX and EVEX):

- **batch23 is based on batch22.** upstream-check.sh: all eight ok. Merge
  with batch2+3 (the same two conflicts): `make test`, the i386 runs of 99
  and 229-239 and m16test pass (2026-12-10). 240 (-dt) runs on x86_64 only:
  a cross compiler has no -run.
- **Mob bugs**: pavgb/pavgw had no 0x66 on xmm and refused mm (now
  OPT_MMXSSE); rcpss was encoded as rcpps; TOK_ASM_alllast was still
  subps, so a bad operand of a later mnemonic said "unknown opcode".
- **Derived VEX forms** (the plan's "fewer strings" for Matz): no entry per
  v-mnemonic. Flags on the SSE entries: OPC_AVX (has a VEX form), OPC_NDS
  (extra vvvv operand), OPC_AVX128 (no ymm), OPC_XMMRM (source stays xmm);
  181 entries flagged from a probe of GNU as (scratchpad vprobe.py). An
  unknown mnemonic with a v is retried without it. Explicit entries only
  for AVX-only instructions (OPC_VEX, OPC_VEXW, OPT_VEC/OPT_YMM), BMI
  (OPC_NDS1: vvvv is the first operand) and EVEX (OPC_EVEX).
- **GNU as comparisons** (cmpm.sh, one line at a time, .code16/32/64, both
  compilers): 466 VEX lines in 32-bit code and 341 high-register lines,
  37+10 AVX-only, 16+16 BMI, 22+7+3 EVEX (disp8*N and 16-bit addresses):
  only lines both assemblers refuse differ. Register-to-register moves take
  the form whose r/m register is below 8 (2-byte VEX), as GNU as.
- **movq %xmm,%xmm** now takes f3 0f 7e as GNU as (was 66 0f d6).
- Not fixed: an OPT_EA-only template also matches 8-bit registers
  (OPT_REG8 == 0), older than batch23; movhps with a register becomes
  movlhps. vpblendvb, masks, broadcasts, %zmm and %k are not done.
- Next in group C: see batch24 findings.

batch22 findings (group C, the merged assembler table):

- **batch22 is based on batch21.** upstream-check.sh: "no-test" for the
  table merge (a refactor; its check is the unchanged output), ok for the
  other two. Merge with batch2+3 (the same two conflicts): `make test`, the
  i386 runs of 99 and 229-237 and m16test pass (2026-12-10).
- **One table** (i386-asm.h; x86_64-asm.h deleted): forms of one target
  only carry OPC_NO64 or OPC_ONLY64 (OPC_48 and the 64-bit operands imply
  ONLY64); one-sided OP0s became DEF_ASM_OP0L with the flag. The q suffix
  is skipped outside 64-bit code only for OPC_WLQ forms (in/out use size
  index 3 for "no suffix"; the first try broke `in $0x60,%al`). The
  tokens (rax.., r8.., xmm8.., pushq..) exist on both targets.
- **No behaviour change of the refactor**: tests/asmtest.S, the tests2 asm
  files and 150-236 give the same bytes and relocations as batch21 with
  both compilers (scratchpad cmp/run.sh against a batch21 worktree), and
  the one-line comparisons with GNU as (cmp16.sh, case files a d f g h p
  and the 136 single-line cases of 159) are unchanged. Messages for a
  mnemonic of the other target became "bad operand" instead of "unknown
  opcode".
- **Runtime modes**: CODE64 is seg_size == 64; each file starts in the
  mode of the target. In an ELF64 object 32-bit code gets R_X86_64_32 and
  R_X86_64_PC32 (as GNU as; 32S and PLT32 only in .code64), 16-bit code
  R_X86_64_16/PC16. i386-tcc in .code64: R_386_32/PC32, movabs of a
  symbol is "cannot relocate". Compared with `as --64`/`as --32` in all
  three modes on both compilers.
- **Enabled in 32-bit code** (73 forms GNU as accepts there, checked one by
  one; 74 since the batch36 rework added ud1, which this commit missed): with three 16-bit fixes so that they match GNU as: sysretl has a
  size (mnemonic_size), movnti none, and the 0x66 of a 0x0f opcode without
  register operand (clflushopt, clwb) is part of the opcode. str got the
  two former x86_64 forms in all modes. i386-tcc now assembles all of
  tests/asmtest.S (GNU as --32 does not, so no reference).
- Still different from GNU as, older than batch22: `smsw %ax` in 32-bit
  code; `ltr %eax` in 16-bit code (tcc 0x66), `ltr %eax` and `ltr %rax`
  in 64-bit code (refused); `str %rax` has REX.W in tcc; strw and jrcxz
  do not exist.
- Next in group C: see batch23 findings.


- **batch21 is based on batch20.** upstream-check.sh: both ok; it notes
  "236 passes without fix" (the inline copy is an optimisation, memmove gives
  the same results) and "no-test" for -m16 (its test is the tests/Makefile
  target m16test, i386 only). Merge with batch2+3: `make test`, the i386 runs
  of 99 and 229-236 and m16test pass (2026-12-10).
- **The -m16 check**: a file compiled with and without -m16; objdump -M
  i8086 of the first and objdump of the second, without addresses, bytes,
  jump targets and the l/w suffixes of 16-bit mode (tests/m16test.awk), must
  be equal. tests/m16test.c (all instruction kinds of i386-gen.c) and tcc.c
  (90888 instructions) are equal; so are the 181 tests2 files without inline
  asm. A dropped o66() shows up (tried on gadd_sp).
- objdump dumps the bytes of a code range that starts at a label symbol of
  `&&label` (STT_OBJECT?) instead of disassembling it: the awk skips lines
  without a second tab, and m16test.c keeps its computed-goto labels at the
  end of the function.
- Not with -b (error); TLS gets its prefixes; CONFIG_TCC_PIC paths and PE
  not done. Inline asm in -m16 C starts in .code16gcc, so tcctest.c's
  `repne scasb` uses %di as with GNU as (not a tcc problem).
- Not taken from 0060: regparm through memory (batch19 did it by save_reg),
  0074a shifts (group D "ask").
- Next in group C: see batch22 findings.

batch20 findings (group C, 16-bit code, assembler part):

- **batch20 is based on batch19.** upstream-check.sh: all ten ok. With batch2
  and batch3 merged (the same two conflicts), `make test` and the i386 runs of
  99, 189 and 229-235 pass (2026-12-09).
- **Matz's table merge is not a prerequisite** (user, 2026-12-09): we do the
  merge ourselves. It is still needed, but later: trampoline_64.S is built
  with -m16 (i386-tcc) and has a .code64 part, head_64.S has .code32 in the
  x86_64 compiler, so both compilers need all three modes and one table.
- **Mob bugs found in 32-bit code** (scratchpad cmp16.sh, one line at a time
  against `as --32`): pushw $imm had a 4-byte immediate and jmp/call *%ax no
  0x66 (wrong code, x86_64 too); `add $1,%eax` took 05 id (GNU as 83 /0 ib);
  mov to a segment register had a 0x66; rep/lock came before 0x66. Still
  different, not fixed: `smsw %ax` in 32-bit code lacks GNU as' 0x66.
- **.code16 was a no-op on mob**: seg_size was set and never read. The
  rewrite computes one operand size per instruction (opsize) and emits
  0x66 when it differs from the mode (gen_opsize), instead of 0059's
  sizeless_opsize/op0_mode_ok/pending_* machinery; mnemonic_size() names
  the sizes of the new w/l mnemonics and of .code16gcc. i386 only: x86_64
  gets it with the table merge.
- **Linker**: R_386_16/PC16 were refused unless -o binary; now range-checked
  as x86_64's, with the REL addend read signed. R_386_8/PC8 added.
- seg_size and code16gcc are reset per file (tcc_compile).
- Direct `jmpl label`/`jmpw label` are not GNU as syntax; only the indirect
  forms exist.
- GNU as warns "generating 32-bit push, unlike earlier gas versions" for
  push %ds in .code16gcc; 235's expect follows the current binutils.
- Relocations to forward local labels stay in the object (GNU as resolves
  them); the tests are linked, so the bytes compare.
- Next in group C: see batch21 findings.

batch19 findings (group C, i386 calling conventions):

- **batch19 is based on batch18.** upstream-check.sh: all six ok. With batch2
  and batch3 merged (the same two conflicts), `make test` and the i386 runs of
  99, 179, 186, 187 and 229-231 pass (2026-12-09).
- **One rewrite instead of 0058/0060/0097/0107/0110/0165/0181.** The default of
  -mregparm and -mrtd is applied in the backend (func_conv() in i386-gen.c),
  not in post_type, so an attribute after the declarator still counts and
  merge_funcattr needs no norm_funcall. New FuncAttr bits func_noregparm
  (regparm(0)) and func_cdecl (explicit cdecl).
- **Mob bugs found**: regparm(n) put a float, long long or struct in
  registers, did not stop at the first argument that does not fit, and
  ignored the sret pointer (229 segfaults on mob); a typedef'd function
  type lost its convention, and regparm(0) after the declarator was dropped;
  cdecl reset regparm(n) (gcc keeps the registers).
- **gcc differs from the series on redeclarations**: under -mregparm a
  regparm(0) and a plain declaration conflict, as do cdecl and plain under
  -mrtd (gcc errors "conflicting types"); the series made them compatible.
  tcc now rejects them as gcc. gcc accepts plain vs stdcall under -mrtd;
  so does tcc since the batch34 rework (squashed into the -mrtd commit).
- **gcc -mrtd also expects the libgcc helpers and implicitly declared
  functions to pop**; tcc keeps them cdecl since libtcc1 is built without
  -mrtd (func_old_type gets func_noregparm and func_cdecl).
- **Possible tcc bug, not fixed**: an asm label defined in a top-level asm
  block before a C declaration that names it with `__asm__("label")` gives
  "unresolved reference" unless the asm has `.globl`; a declaration before
  the asm block works. 229 and 231 use `.globl`.
- The series' gen_reg_args optimization is left out (group D or later).
- Next in group C: see batch20 findings.

batch18 findings (group B, new instructions, last part):

- **batch18 is based on batch17.** upstream-check.sh: all seven ok. With batch2
  and batch3 merged (the same two conflicts), `make test` and the i386 run of
  189 pass (2026-12-09).
- **0051 is split in five** (%xmm8-15, .octa, SSE, SSSE3, SHA) and its SSE4.1
  part is joined by 0099's movntdqa and 0214's blends. The implicit-%xmm0
  three-operand form comes with the blends and is reused by sha256rnds2.
- **.octa is rewritten**: four 32-bit words with a multiply-add per digit
  (any base: GNU as' 0x, 0b, leading 0 and decimal), instead of two 64-bit
  halves with special cases for base 10 and 16. Tested in 189, also on i386.
- x86_64 only, as batch17; asmtest.S is left alone (159 already compares
  with GNU as). Group B's instruction list is done; 0193 waits for group C.

batch17 findings (group B, new instructions, first part):

- **batch17 is based on batch16.** upstream-check.sh: all nine ok. With batch2
  and batch3 merged (the same two conflicts), `make test` passes (2026-12-09).
- **Every case is a line of 159_x86_64_asm**, whose expect comes from GNU as
  (the test built by gcc prints the same bytes). x86_64 only, as in the
  series: i386-asm.h has none of the 0F 01 group; the i386 forms come with the
  table merge (group C).
- **0018 and 0023 are regrouped**: the 0F 01 entries of both in one patch,
  rdrand/rdseed/rdpid, the three-byte map flags with invpcid as their first
  user, and clflushopt/clwb. **0053 is split** in lretq+sysretl, movabs (with
  0091b: a small immediate is still the imm64 form) and ud1 (with 0090a: the
  sized names, so "ud1 %eax,%ebx" gets no 0x66).
- **0090b is not needed on mob**: its ljmpw/lcallw memory forms are fine in
  mob's x86_64-asm.h (0x66ff); OPC_NO64 came with the series' table merge.

batch16 findings (group B, asm constraints):

- **batch16 is based on batch15.** upstream-check.sh: all four ok. With batch2
  and batch3 merged (the same two conflicts), `make test` and the i386 runs
  of 225, 227, 228 and 168 pass (2026-12-09).
- **0048 needs no register in the asm**: the old patch gave the flag output a
  byte register during the asm, so on i386 five flag outputs and two "r"
  inputs ran out of al..dl. As in GCC it is now set after the asm: the other
  outputs are stored first, then setcc/movzbl into %eax (or %ecx when that
  is out_reg) and a store; the moves leave the flags alone.
- **0047 is split** in "x", "t"/"u" and "X". "t"/"u" work on i386 from the
  start (the old series added that later): the x87 pair gets the asm
  register numbers after the general ones (on i386 TREG_ST0 is 4, the asm
  number of %esp); NB_ASM_GREGS is the count of general registers.
- **0211 ("=u") and 0227 (pop an untied input unless clobbered) are folded
  into "t"/"u"**: GCC's rules from the start. A clobbered st(N) without an
  input is scratch space and pops nothing (libcaca's gammapow()).
- **xmm clobbers are not ignored**: the old patch dropped them, so "x" could
  get a clobbered xmm0-7. A clobber of xmm0-7 now keeps it from the
  operands; others are accepted and ignored (tcc keeps nothing there).
- **0228 is folded into "x"**: a float constant input is put in .rodata
  first, as gv() does (vfloat_const_to_mem(), taken out of gv()); without it
  "x"(2.25) loaded 0 and "0"(-0.5L) for "=t" gave a NaN on x86_64.
- **227 checks the x87 stack depth** with fnstsw before and after the asm
  calls: a leaked st(N) does not show in printed results (libc code resets
  the tags). It passes no long double by value: on batch16 alone the double
  pop of a stack argument (0231, batch3) would show as stack depth 2.
- **"X" is like "g"**. GCC rejects "+X" on a double, so 228 uses inputs only.

batch15 findings (group B, headers and code generation):

- **batch15 is based on batch14.** With batch2 and batch3 merged (the same two
  conflicts), `make test` and the i386 runs of 221 and 223 pass (2026-12-09).
- **upstream-check.sh limits seen here**: it cannot stash a file the commit
  adds (include/limits.h: "passes without fix"), it has no test to run for a
  commit that only enables one on i386 (c054695: "no-test"), and it takes the
  first changed test (219, whose reader changed) instead of the new 224. All
  three were checked by hand: 221 fails without limits.h, 223 aborts on i386
  without the i386 code, 224 shows an .eh_frame without the tccdbg change.
- **batch10's 194 commit got a fixup** (2026-12-09): its `cp $1 $*.script` left
  `194_run_script.script` after `make test`; the tests2 clean rule now removes
  `*.script`. batch10-14 were rebased with `--update-refs` and re-exported
  (only that commit's content changed).
- **limits.h is one new file**: no guard of its own, `#define _GCC_LIMITS_H_`,
  `__has_include_next(<limits.h>)` (the cross win32 install copies include/*.h
  over win32/include), then each limit under its own `#ifndef`, from
  `__INT_MAX__`/`__LONG_MAX__`/`__LONG_LONG_MAX__`. 0057's tcc.c hunk (-MD with
  -S) belongs to 0054 (-S is not in mob).
- **0003 is one line** on mob: every GOT load is a REX.W mov, so
  gen_gotpcrel() always emits REX_GOTPCRELX (not for Mach-O, whose writer looks
  for R_X86_64_GOTPCREL). Checked: GNU ld relaxes it in a non-PIE link.
- **0039 is a statement expression** so `ap` is evaluated once (the old macro
  evaluated it up to five times).
- **0038/0074b**: backend hook gen_bitscan_op(kind, bits); no -m16 parts (not
  in mob). The test defines the libtcc1 functions with abort(), also usable on
  i386 (musl's abort() needs a `return 0` against "might return no value").
- **0064b is reworked**: the old lazy section broke the object loader (it kept
  input .eh_frame only if eh_frame_section existed) and .eh_frame_hdr for
  object-only links. Now the loader asks unwind_tables and sets
  eh_frame_section for a loaded .eh_frame; the CIE uses find_section(). An
  empty .eh_frame is no answer: GNU ld still warns about it as an orphan
  unless it has alignment 1 and no `.balign` (tested). The 219 reader got a
  READER=2 mode (has .eh_frame or not).
- Next in group B: asm 0193 (after group C), constraints (batch16), new
  instructions (batch17: 0018, 0023, 0027, 0030, 0053; left: 0051, 0099,
  0214).

batch14 findings (group B, C front end, last part):

- **batch14 is based on batch13.** With batch2 and batch3 merged (the same two
  conflicts as batch13), `make test` and the i386 runs of 216-218 pass
  (2026-12-09).
- **0021/0037 share fold_str_builtin()**: the call's tokens are collected; when
  not all arguments are string literals they are put back and the identifier
  path calls the function declared in tccdefs.h, so the `__BOTH` declarations
  (and -b's bound-checking names) stay. The old patches dropped strlen from
  `__BOTH` and called strlen()/strcmp() directly.
- **0028 keeps the tccdefs.h declarations** and folds only constants; 0080 (the
  'l' forms have the width of long, a bug of 0028 itself) is folded in.
- **0043 is split**: 219 is the x86_64 direct addressing of hidden/internal
  symbols (also for attributes), 220 the pragma. **New: an explicit
  visibility attribute wins over the pragma** (AttributeDef.vis_set; the old
  patch could not tell visibility("default") from none), and block-scope
  externs are left alone, as with gcc. Both tests read the object's
  relocations with a small reader in 219 (x86_64 ELF only); they match gcc -fPIC.
- Group B's C front end list is done.

batch13 findings (group B, C front end, builtins):

- **batch13 is based on batch12.** With batch2 and batch3 merged, `make test` and the
  i386 runs of 209-215, 156 and 167 pass (2026-12-09). **0069 conflicts with
  batch3's 89d2073** in decl(): keep its `sh_flags |=` line, then 0069's
  alignment lines (written in the mail); the tccpp.c conflict as in batch11.
- **0004 is split in four** (object_size, the two hints, bswap, trap).
- **bswap is new code, in tccgen.c**: the macros of 0004 evaluated the
  argument up to eight times; a statement expression is not allowed at file
  scope, so a macro cannot be both a constant expression and evaluate once.
  The builtin ORs shifted bytes with gen_op() (constant folding for free) and
  stores a non-constant argument into a temporary first. The series still
  has the macros: a candidate to port back.
- **0008+0073c+0219 are one patch** in the series' final form (promoted operand
  copies, mul without division). Test 213 checks results and flags against
  gcc's builtins over a value/type table (FNV hash) and a few edge cases; on
  i386 the object needs only memset and printf.
- **0007**: the case is added to the existing 156_typeof_unqual.
- **0069 also keeps .text alignment for a function** in a named section (raised,
  not only for a new one), so only data sections change (ARM and RISC-V code
  needs it). Test 215 is skipped on
  Windows and macOS.

batch12 findings (group B, C front end, first part):

- **batch12 is based on batch11.** With batch2 and batch3 merged (batch11's tccpp.c
  conflict resolved the same way), `make test` and the i386 runs of 204-208 pass
  (2026-12-09).
- **0006: a bit-field initializer is an error**, as with gcc ("used with a
  bit-field initializer"); the old patch took the integer type.
- **0024**: the looser matching of 0100a (less qualified pointer, void *, null
  pointer) is only for transparent_union arguments; a plain cast to a union
  (0012) still needs a member of the same type, as with gcc. The SymAttr
  `regvar` bit of the old patch is not part of it.
- **0015 is smaller**: put_alias() either emits the alias or keeps it for the
  end of the unit. **0094 is not needed on mob**: a static target defined
  later works there; its drop came from the series' own 3c4952a (static
  functions only when referenced), so 0094 goes with that patch.
- Still to do from the C front end list: 0004 builtins, 0007 (mob already takes
  `__typeof_unqual__`), 0008+0073c+0219+0102 overflow builtins, 0021/0037
  strlen/strcmp folding, 0028+0080 bit-scan builtins, 0043, 0069.

batch11 findings (group B, preprocessor):

- **batch11 is based on batch10.** With batch2 and batch3 merged, `make test` and the
  i386 runs of 198-203 pass (2026-12-09). **0145 conflicts with batch3's f740440**
  (`, ## args`) in macro_arg_subst(): keep batch3's else branch with
  `st = arg_expanded(nested_list, s);` (written in the mail).
- **_Pragma is new code**: the old patch only skipped the operator (pack and
  the others did nothing). Now its string is parsed by pragma_parse() from a
  temporary buffer, as the `:paste:` code does, so `_Pragma("pack(1)")`,
  push_macro and once work; with -E it gives a `#pragma` line (gcc's output
  has one blank line more); in .S files it is dropped.
- **0101**: 200 nested includes, but the #if stack (IFDEF_STACK_SIZE 64) still
  stops headers with guards at 64 levels; the test nests 50.
- **0112**: unix/linux/i386 follow tcc's own __unix__/__linux__/__i386__;
  the test is skipped on Windows (win64 has none of them).
- **0139**: the "found in a system directory" loop of the -MD code is now
  is_system_file(), used for both.
- **0145**: the argument expansion is now arg_expanded(), shared with the
  normal argument substitution.
- **0185b is cut down** to the type macros and `__SIZEOF_*__`; the old patch's
  `_MAX__`, `_C()` and `_WIDTH__` macros (about 100 lines) are left out.

batch10 findings (group B, driver):

- **batch10 is based on batch9**; it merges cleanly with batch2 and batch3 and
  `make test` passes (2026-12-09). On i386, 196 and 197 pass; 193-195 cannot run
  under the i386 wrapper (their rules use the host tcc's -ar and -run).
- **0049 is simpler**: the group is searched again while the symbol table
  grows (only a new undefined symbol can need another pass), and
  tcc_object_type() tells an archive, instead of the old symbol counts and
  ar magic reader.
- **0205 held a mob bug**: `L"" "abc"` copied the narrow bytes into the wide
  string as they are (wrong code, with or without -fshort-wchar). It is its
  own patch now. `"x" L"yz"` (narrow first) is still wrong: the type would have
  to be known at the first token.
- **0205: the wchar_t type cannot be chosen in tccdefs.h**: c2str turns its
  `#if` lines into C conditions of the tcc build. tcc_predefs() redefines
  `__WCHAR_TYPE__` after it; `__SIZEOF_WCHAR_T__` is now always defined, as
  with gcc. The old `__WCHAR_MAX__/__WCHAR_MIN__/__WCHAR_WIDTH__` lines are
  dropped (mob defines none of them).

batch9 findings (group B, assembler):

- **batch9 merges cleanly with batch2 and batch3**; `make test` and the i386
  tests (189, 191, 192) pass together (2026-12-09).

- **batch9 is based on batch8.** 0195 is split in three (the `$1` form, `sal`,
  the code generators); vmmcall, the other half of 0161, has its own patch.
- **0187: the old `lea` special case is dropped**; GNU as keeps no rule for it.
  The rule is now only "no %ss with a base of %esp/%ebp, no %ds otherwise".
- **0173** gives a warning for `(%rax, 1)` as GNU as does, and the scale
  cases sit in 159, since on i386 and x86_64 the bytes differ (the 67 prefix).
- **0193 (string instruction operands) waits for group C**: it needs the
  16-bit addressing work.
- **New mob bug found on the way**: `x86_64_FILES` in the Makefile lacks
  i386-tok.h, so after `sal`'s new token `make` kept the old tcc.o and the
  first per-commit run failed (tcc.o and libtcc.o with other token numbers).
  The Makefile patch goes before `sal`; no test can show it.

Notes on batch1: 0050's bug was worse than its old message said:
`movaps %eax, %xmm1` was accepted and assembled as `movaps %xmm0, %xmm1`. The
i386 side of 0050 is covered only by asmtest.S, which is not part of `make
test` (and on mob it stops at `bswapl` on i386 and at GNU as's `lar` check).

## 8. Bisect build check

Run on 2026-12-07: each of the 232 commits checked out alone and built with
`make tcc` (x86_64 host, gcc). i386-tcc and `make test` were not run per commit.

- **229 build, 3 do not: 0059, 0060, 0061.** 0059 declares `TOK_ASM_lretq` a
  second time (0053 had added it), and the tree builds again only at 0062
  ("fixups after rebasing the m16 work"). This is the problem Matz saw. Fix: fold
  0062 into 0059/0060 when the -m16 series is rewritten.
- **gcc warnings added** at 0034 (unused variable `body`, tccgen.c), 0071, 0072,
  0074, 0077, 0078, 0090, 0095, 0096, 0099 (one each). Every rewritten patch must
  build without new warnings.
- Still to check in upstream-check.sh: i386-tcc build, `make test` at each
  commit, and that the test fails without the fix. The current series cannot
  pass that last check: 148 code patches have no test in the same commit.
