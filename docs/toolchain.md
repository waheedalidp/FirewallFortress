# Toolchain and compatibility plan

Phase 02 confirms the instructor-approved 16-bit MASM or TASM assembler and DOS-compatible linker, installed using legitimate distribution media. No assembler or linker binaries are bundled here. DOSBox is the baseline environment for demonstration. Use DOSBox-X with verified 8086 CPU settings or 86Box with an 8086 machine for additional testing; version-specific settings must be checked against the actual installation.

The first smoke test must use .8086, .MODEL SMALL, .STACK, .DATA, .CODE, DS initialization and clean DOS exit. Assemble/link in the DOS environment, then run the EXE. Record assembler version, linker version, environment, build command, executable size, output and return-to-DOS behavior. Verify explicit 8086 restriction and inspect generated code/listing. Do not treat standard DOSBox alone as proof of strict 8086 compatibility.

Build scripts and CI will be defined in Phase 02 after the real toolchain is available. No invented build/CI pass or executable is claimed in Phase 01. High-level tools may support tests or asset generation only; all runtime gameplay remains assembly.

## Phase 02 implementation
The automated build uses the free MASM-compatible JWasm v2.20 release (https://github.com/Baron-von-Riedesel/JWasm/releases/tag/v2.20) and its native MZ output, not an external linker. This avoids distributing proprietary tools. It does not imply instructor approval; use the separate MASM/TASM + LINK/TLINK path for a class demonstration if required.

On Linux with JWasm installed, run `bash scripts/build.sh` (set FF_ASSEMBLER to the executable path if necessary), then `bash scripts/test-smoke.sh` with DOSBox, DOSBox-X, Xvfb and xauth installed. GitHub Actions provisions the dependencies and runs these checks. In DOS, mount the project root and run `scripts\build.bat MASM` or `scripts\build.bat TASM` using your legally installed course tools. Run `scripts\run.bat`. The first executable is a smoke program only, checking Mode 13h, VGA memory, Mode 03h restoration and DOS exit. It displays FF_SMOKE_OK or FF_SMOKE_FAIL. Automated tests check a valid .8086 program and reject a PUSHA negative control.

Runtime acceptance needs successful CI results; the local workspace lacks these tools. The DOSBox-X configuration explicitly requests cputype=8086; the plain DOSBox test is additional demonstration coverage. Reference: https://github.com/joncampbell123/dosbox-x/blob/master/dosbox-x.reference.conf .
