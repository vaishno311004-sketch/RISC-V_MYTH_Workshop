# Additional Day 2 exercise — Native GCC, RISC-V GCC, objdump and Spike

> **Status: Prepared, not execution-verified.** The source and instructions are checked in, but no screenshots or local run logs confirming the Spike output have yet been supplied. This is an extension of the recorded Day 2 PicoRV32 lab, **not** a replacement for its existing evidence.

## Goal

Build the same C summation program natively, cross-compile it for RISC-V with two optimization levels, inspect the instruction disassembly, run it in the RISC-V Spike ISA simulator with the Proxy Kernel (`pk`), and practice interactive debugging.

## File

- [`sum1ton.c`](sum1ton.c): sums integers from 1 through 100 and prints the result.

Expected output:

```text
Sum of numbers from 1 to 100 is 5050
```

This output is **expected**, not yet an observed Spike result.

## Requirements

- Native `gcc`
- RISC-V Linux-target toolchain: `riscv64-linux-gnu-gcc`, `riscv64-linux-gnu-objdump`, `riscv64-linux-gnu-readelf`
- RISC-V ISA simulator `spike` and a compatible RISC-V Proxy Kernel `pk`
- An Ubuntu environment with these tools installed and accessible in `PATH`

**Why this differs from the original commands:** `-o sum1ton.o` without `-c` creates an *executable* despite the `.o` suffix; this guide uses `.elf` names. The original `riscv64-unknown-elf-gcc -march=rv64i -mabi=lp64` command depends on a compatible bare-metal C library and PK configuration. For a `printf` executable, the Linux-targeted compiler with `-static` is a more reproducible default. A given installation can still require adjusting the ISA and ABI for its libraries.

## 1. Native build and run

```bash
gcc -O1 sum1ton.c -o sum1ton_native
./sum1ton_native
```

## 2. RISC-V cross-compile at two optimization levels

```bash
riscv64-linux-gnu-gcc -static -O1 \
  -march=rv64gc -mabi=lp64d -o sum1ton_O1.elf sum1ton.c

riscv64-linux-gnu-gcc -static -Ofast \
  -march=rv64gc -mabi=lp64d -o sum1ton_Ofast.elf sum1ton.c
```

`-O1` enables ordinary optimization; `-Ofast` enables more aggressive optimization, including transformations that may not preserve strict language/IEEE floating-point semantics. The integer-summation example should give the same mathematical result under both options.

## 3. Inspect the RISC-V ELF and disassembly

```bash
file sum1ton_O1.elf
riscv64-linux-gnu-readelf -h sum1ton_O1.elf
riscv64-linux-gnu-objdump -d sum1ton_O1.elf | less

riscv64-linux-gnu-objdump -d sum1ton_O1.elf > disassembly_O1.txt
riscv64-linux-gnu-objdump -d sum1ton_Ofast.elf > disassembly_Ofast.txt
```

Find `<main>:` or `<sum1ton>:` to inspect the generated instructions. Optimization may inline `sum1ton` or evaluate the fixed computation at compile time, so a separate `sum1ton` symbol or a recognizable loop is **not guaranteed**.

## 4. Run with Spike and PK

```bash
spike pk ./sum1ton_O1.elf
spike pk ./sum1ton_Ofast.elf
```

Confirm that Spike and PK work together before interpreting errors in the program. A PK executable may be at a custom path; use that path instead of bare `pk` if needed. The Proxy Kernel must support the executable's ISA/ABI and expected system calls.

## 5. Interactive debugging

```bash
spike -d pk ./sum1ton_O1.elf
```

At Spike's debugger prompt:

```text
help
pc 0
reg 0 a0
```

The argument `0` identifies hart 0. Step using Enter where supported by the installed Spike version; use `help` for its actual supported commands. The first instructions belong to the proxy kernel or C runtime, so the initial PC or `a0` will not necessarily show the summation result. To examine application instructions, use the addresses from `objdump` and the debugger's stepping/breakpoint facilities. Use `q` to quit, if supported.

## If the original unknown-elf commands fail

The supplied exercise originally used:

```bash
riscv64-unknown-elf-gcc -O1 -mabi=lp64 -march=rv64i -o sum1ton.o sum1ton.c
```

If this reports `stdio.h: No such file or directory` or missing C-library symbols, the installed bare-metal toolchain lacks the required headers/libraries for this program. Use the Linux-target toolchain above, or configure a compatible newlib/PK environment. Do not just rename the output file or mix incompatible ABIs.

## Evidence to capture after the actual run

1. Native `./sum1ton_native` result.
2. Successful `-O1` and `-Ofast` cross-compilation.
3. `readelf` / `objdump` showing RISC-V ELF instructions.
4. `spike pk ./sum1ton_O1.elf` output.
5. `spike -d pk ./sum1ton_O1.elf` showing a PC or register inspection.

**Only after the commands are run successfully should this exercise be marked completed.** Keep original screenshots rather than creating simulated terminal evidence.

[Back to Day 2 report](../README.md) · [Upstream Spike documentation](https://github.com/riscv-software-src/riscv-isa-sim)
