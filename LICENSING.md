# Licensing

pxs-texshare is **dual-licensed**, like pxs-core. Each file is available, at your choice, under:

1. the **GNU Affero General Public License, version 3** ([LICENSE](LICENSE)); or
2. a **commercial licence**, granted by the copyright holder under a separate written agreement, for use where the AGPL's
   terms do not fit.

The AGPL comes with an [additional permission](LICENSE-EXCEPTION.md) (section 7) to combine pxs-texshare with the NDI runtime
and the DeckLink driver and SDK.

The SPDX expression of every file is `AGPL-3.0-only OR LicenseRef-PixelStereo-Commercial`. Nothing in this repository
grants a commercial licence until a written agreement is signed. Contributions are accepted only with the right for the
copyright holder to relicense them (see [CONTRIBUTING.md](CONTRIBUTING.md)). Pixel Stereo's own applications are published by
the copyright holder, who is not bound by the licence of their own code.

## Third-party code and runtimes

| Component | Licence | How it is used |
| --- | --- | --- |
| Syphon (`third_party/syphon`) | BSD 3-Clause | submodule, compiled in on macOS: reproduce its notice in binary distributions |
| Spout2 (`third_party/spout2`) | BSD 2-Clause | submodule, compiled in on Windows: reproduce its notice in binary distributions |
