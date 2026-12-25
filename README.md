# Cry of Fear — Xbox 360 Port

Experimental native-port project targeting Xbox 360 Slim consoles running RGH3. Aurora is the intended game-launch environment.

**Status: early bring-up. No playable game build exists.**

## Goals

- Audit the Cry of Fear engine/source and component licenses.
- Establish a reproducible Xbox 360 homebrew build.
- Port engine/platform services before attempting full game compatibility.
- Preserve the original game's content and behavior where technically and legally possible.
- Deliver an Aurora-launchable title only after its executable format and launch path are verified.

## Target

- Console: Xbox 360 Slim
- Homebrew environment: RGH3
- Dashboard: Aurora
- Storage: internal HDD
- First milestone: build a diagnostic libXenon ELF and test it through XeLL Reloaded.
- Later milestone: establish a supported Aurora launch path, then evaluate an XEX route if the required legitimate toolchain is available.

## Executable formats — do not confuse them

The public Free60/libXenon toolchain builds PowerPC `.elf32` homebrew for XeLL Reloaded. This is the current bring-up target and is **not** an XEX or GOD package. Renaming or wrapping an ELF does not convert it.

An Aurora-ready XEX/GOD release is a separate milestone. It requires a verified executable/loader route and appropriate build tools. See [technical research](docs/TECHNICAL_RESEARCH.md).

## Technical constraints

Xbox 360 uses a PowerPC-based Xenon CPU and a console-specific runtime and GPU. A Windows x86 executable or Windows game DLL cannot simply be copied to the console. The port needs a compatible compiler/toolchain, platform layer, renderer, audio/input/filesystem integration, and replacements or ports for incompatible game modules.

The XDK and some related SDK components are proprietary. Do not commit SDK binaries, game assets, copyrighted game data, keys, or console NAND files.

## Repository layout

- `docs/` — design notes, research, milestones, and test records.
- `src/bringup/` — minimal libXenon hardware diagnostic.
- `src/platform/xbox360/` — future console platform services.
- `.github/workflows/` — reproducible CI build.

## Development principles

1. Keep original game data out of Git.
2. Keep platform-independent engine code separate from Xbox 360-specific code.
3. Record exact compiler, toolchain, target ABI, and build command.
4. Distinguish a successful CI compile from a successful XeLL boot and from a playable game.
5. Test each milestone on hardware; Aurora visibility alone does not prove that a title is playable.
6. Respect the mixed licenses and provenance of DeCoF/ReCoF components.

## Current milestone

GitHub Actions builds a diagnostic ELF using the public Free60 libXenon container. The artifact still needs to be boot-tested on the owner's RGH3 console.