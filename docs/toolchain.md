# Toolchain and compatibility plan

Phase 02 confirms the instructor-approved 16-bit MASM or TASM assembler and DOS-compatible linker, installed using legitimate distribution media. No assembler or linker binaries are bundled here. DOSBox is the baseline environment for demonstration. Use DOSBox-X with verified 8086 CPU settings or 86Box with an 8086 machine for additional testing; version-specific settings must be checked against the actual installation.

The first smoke test must use .8086, .MODEL SMALL, .STACK, .DATA, .CODE, DS initialization and clean DOS exit. Assemble/link in the DOS environment, then run the EXE. Record assembler version, linker version, environment, build command, executable size, output and return-to-DOS behavior. Verify explicit 8086 restriction and inspect generated code/listing. Do not treat standard DOSBox alone as proof of strict 8086 compatibility.

Build scripts and CI will be defined in Phase 02 after the real toolchain is available. No invented build/CI pass or executable is claimed in Phase 01. High-level tools may support tests or asset generation only; all runtime gameplay remains assembly.
