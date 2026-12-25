# Technical research notes

Last reviewed: 2026-12-25

## 1. Xbox 360 homebrew toolchain

The public Free60 project maintains libXenon, a bare-metal homebrew library and Xenon PowerPC toolchain. Its documented workflow can build applications inside the public `free60/libxenon` container image. This gives the project a path to compile code without the developer owning a local PC.

References:

- https://github.com/Free60Project/libxenon
- https://github.com/Free60Project/xenon-examples
- https://github.com/Free60Project/wiki/blob/master/docs/Development/LibXenon/index.md

### Important executable-format distinction

The Free60 example project documents libXenon applications as `.elf32` files launched by XeLL Reloaded, normally from a FAT32 USB drive (as `xenon.elf`) or via TFTP. This is **not** an XEX and is not directly equivalent to an Aurora GOD title.

A documented route to reach XeLL from the dashboard exists: DashLaunch's XellLaunch feature can boot a XeLL binary from the HDD or USB. That gives us a possible Aurora-adjacent test route: start XellLaunch from the dashboard, then let XeLL load the libXenon ELF. This is a two-stage homebrew launch, not a native Aurora game entry. The exact DashLaunch/XeLL version and return-to-dashboard behavior still need hardware verification.

References:

- https://consolemods.org/wiki/Xbox_360%3AXeLL
- https://consolemods.org/wiki/Xbox_360%3AHomebrew_Apps_List

Do not rename an ELF to XEX or wrap it as GOD: that does not convert the executable format. A native Aurora-scannable XEX remains a separate future route and may require a legitimate XDK-compatible toolchain.

### Current build probe

`src/bringup/` contains a minimal libXenon program adapted to the public xenon-examples API shape. It initializes Xenos video, the console text framebuffer, USB polling and controller input. Pressing Guide or Y exits through the XeLL environment.

The GitHub Actions workflow builds it inside the public Free60 container and uploads the ELF as an artifact. This validates only compilation and artifact creation. It does not prove that the binary boots on this specific RGH3 console; hardware testing remains outstanding.

## 2. Cry of Fear source provenance

The DeCoF project describes itself as a matching decompilation of Cry of Fear 1.6a, including game DLLs, the custom GoldSrc engine, Paranoia renderer, menus and launchers.

Reference: https://github.com/caixax/DeCoF

The ReCoF project is based on DeCoF and documents a mixed licensing situation:

- ReCoF-authored additions and changes identified by its license (including `rc_` code) and its tools/documentation are MIT-licensed.
- Code derived from the Half-Life SDK retains the Half-Life 1 SDK License.
- Code derived from Paranoia retains Paranoia's terms.
- Reconstructed Cry of Fear code remains the property of its original authors; DeCoF/ReCoF do not grant rights to redistribute that code.

Reference: https://github.com/caixax/ReCoF

**Project rule:** do not bulk-copy DeCoF/ReCoF reconstructed game code into this repository or redistribute it as if it were permissively licensed. First identify each component's provenance and permissions. The safest public repository contents are independently written platform code, build scripts, technical notes, and interfaces. Users must supply their own legally obtained game data; no retail assets or binaries belong here.

## 3. Renderer implications

DeCoF identifies the Cry of Fear engine build as a custom GoldSrc engine and identifies a Paranoia OpenGL renderer in the client module. ReCoF's detailed GPU feasibility study documents extensive fixed-function OpenGL and immediate-mode rendering in both the engine and Paranoia renderer.

This means the renderer is not a simple Direct3D 9 backend swap. A port needs a graphics compatibility strategy or a substantial renderer rewrite. The Xbox 360 Xenos GPU interfaces available through libXenon are not desktop OpenGL or Direct3D 9. The renderer work must be separately investigated and measured.

Reference: https://github.com/caixax/ReCoF/blob/main/docs/feasibility/cpu_gpu.md

## 4. Practical milestones from this research

1. Build the libXenon diagnostic ELF in GitHub Actions.
2. Have the owner test the ELF through XeLL Reloaded on the RGH3 console.
3. If desired, reach XeLL through DashLaunch's XellLaunch feature; verify the exact console setup before relying on it.
4. Inventory the engine's platform dependencies and source provenance.
5. Prototype file I/O and input/audio abstractions.
6. Establish a renderer feasibility prototype before importing any large engine subsystem.

## 5. What this research does not establish

- No playable Cry of Fear port exists yet.
- No XEX has been built.
- No Aurora GOD package has been produced.
- No Xbox 360 hardware test has been performed.
- GitHub Actions success, if obtained, proves only that the CI toolchain emitted the ELF artifact.
