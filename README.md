# pxs-texshare

Share GPU textures between local applications with C++17. The adapters come from
[pxs-av](https://github.com/PixelStereo/pxs-av/tree/5d6a004), which handles network video and DeckLink separately.

| Platform | CMake target | Header | Texture |
| --- | --- | --- | --- |
| macOS | `pxs-texshare::syphon` | `<pxs/texshare/syphon.h>` | Metal |
| Windows | `pxs-texshare::spout` | `<pxs/texshare/spout.h>` | D3D11 |

Clone with `--recurse-submodules`. To use the library in an application, enable C, Objective-C and Objective-C++
on macOS in the top-level project, call `add_subdirectory(third_party/pxs-texshare)` and link the platform target.
Each backend defaults to enabled on its platform. Use `PXS_TEXSHARE_SYPHON` or `PXS_TEXSHARE_SPOUT` to disable it.

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The Syphon test publishes and receives a texture in one process. It skips on hosts without Metal.
Discovery requires a running main loop. Windows CI compiles Spout. Live Spout interoperability remains unverified.

See [licensing](LICENSING.md) and [third-party notices](THIRD-PARTY-NOTICES.md) before distribution.
