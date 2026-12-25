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
- [x] Document distinction between ELF, XEX, Aurora launching, and GOD packaging

## Outstanding

- [ ] Observe a successful GitHub Actions build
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

The developer has no PC. GitHub Actions is therefore used as the remote build environment for the initial open-source toolchain. A console-side boot test still requires someone with access to the Xbox 360 and a way to transfer the artifact to it.

Do not send passwords, access tokens, console keys, NAND dumps, proprietary SDK binaries, or copyrighted game assets.