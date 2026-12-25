# Project status

**Current phase:** 1 — libXenon bring-up  
**Playable build:** none  
**XEX/GOD build:** none  
**Hardware verification:** none

## Confirmed target

- Xbox 360 Slim
- RGH3
- Aurora dashboard
- Internal HDD
- Goal: preserve the original Cry of Fear experience as completely as technically and legally possible

## Completed in repository

- [x] Initialize project documentation
- [x] Create isolated `xbox360-port` development branch
- [x] Research public Free60/libXenon toolchain
- [x] Record DeCoF/ReCoF source-provenance and license constraints
- [x] Add minimal libXenon video/USB/controller diagnostic source
- [x] Add GitHub Actions workflow to build a XeLL ELF artifact
- [x] Successfully compile the bring-up ELF with the public Free60 libXenon image
- [x] Verify the ELF exists and upload the workflow artifact
- [x] Add safe XeLL USB smoke-test instructions
- [x] Add CI checks for ELF32, big-endian byte order, and PowerPC machine type
- [x] Define a portable platform-layer boundary and implement relative-path normalization
- [x] Add host-side unit tests for path normalization
- [x] Add CI job to compile and run platform helper tests
- [x] Document distinction between ELF, XEX, Aurora launching, and GOD packaging

## Verified build

- Latest run with ELF architecture checks: https://github.com/dedkruncher/cry-of-fear-xbox-360/actions/runs/51753834760
- Result: success (build, ELF32/big-endian/PowerPC verification, artifact upload)


- Workflow run: https://github.com/dedkruncher/cry-of-fear-xbox-360/actions/runs/51753834760
- Result: success (build, ELF verification, artifact upload)
- Artifact: `cryoffear-x360-bringup-elf32`
- Artifact SHA-256: `6906a42968479e5ca6132b3c6ca84abce82bb69d5e57d90ebd0dc8d32b26e99a`
- This is a diagnostic ELF, not Cry of Fear and not an Aurora-scannable XEX.

## Current platform-layer implementation

- Relative path helper converts backslashes, collapses repeated separators and `.` components, and rejects absolute, drive-qualified, and parent-traversal paths.
- Host-side unit tests are wired into CI. This helper is lexical only; it does not perform filesystem I/O.
- File I/O, timing, input, audio, threading, and Xenos rendering backends are not implemented.

## Outstanding

- [ ] Boot the ELF through XeLL Reloaded on the physical RGH3 console
- [ ] Verify controller and video behavior on hardware
- [ ] Verify an Aurora-accessible launch route
- [ ] Complete engine dependency and renderer audit
- [ ] Obtain/confirm source permissions for every component to be ported
- [ ] Build a renderer prototype
- [ ] Load a Cry of Fear test map
- [ ] Achieve gameplay completeness
- [ ] Produce and verify final Aurora-compatible package

## Developer environment

The developer has no PC. GitHub Actions is therefore used as the remote build environment for the initial open-source toolchain. The first artifact is available for download from the linked Actions run. A console-side boot test still requires access to the Xbox 360 and a way to transfer the artifact to a FAT32 USB drive; a phone with USB-OTG may be sufficient.

Do not send passwords, access tokens, console keys, NAND dumps, proprietary SDK binaries, or copyrighted game assets.
