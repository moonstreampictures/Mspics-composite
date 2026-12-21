# Phenomenon 0.1.0 — development preview

Phenomenon is Moonstream Pictures' artist-focused node-based compositor, built on the open-source Natron RB-2.6 engine. It is an independent project, not an Apple product or a port of Shake.

**Status:** initial source changes; a release exists only after the native macOS build and smoke tests succeed. The first milestone is macOS 14+ on Apple Silicon. This branch is based on Natron commit `60446160cd55ad0c58812a9168c8ccfe975a7155`.

## Build and test

Enable GitHub Actions for this fork if not enabled. In **Actions → Phenomenon macOS arm64**, run the development workflow (or push to the development branch after enabling Actions). The workflow uses the upstream pinned SDK from Natron's public macos-sdk release, verifies its SHA-256 and definition key, and compiles the exact fork commit. It does not publish a GitHub Release. Once it succeeds, download the development DMG from the run's artifact.

The app is `Phenomenon.app`; its application name and About screen say Phenomenon v0.1.0. The primary executable and headless command remain `Contents/MacOS/Natron` and `Contents/MacOS/NatronRenderer` to preserve upstream build, tests and automation compatibility. The underlying engine and project schema remain 2.6.0. Native arm64 must be confirmed with `lipo -archs`. Developer ID signing/notarization is not yet configured; CI produces an internal development package only, not a publicly supported installer.

The initial preview intentionally retains Natron's engine, plug-ins, file extensions, graph layout, project format, preferences and cache identifiers. Test with throwaway projects and a clean user profile if Natron is already installed; do not run both against the same cache until settings/cache isolation is implemented. The upstream update prompt is disabled. The inherited icon and some in-app labels remain; a visual redesign and new original app icon follow after build validation.

## Acceptance checklist

- [ ] Pin and record native build inputs (source commit, SDK, plugin commits).
- [ ] Build app and DMG on macOS arm64; verify bundle metadata, binary architecture, and signature.
- [ ] Run packaged upstream C++ unit tests and a new deterministic PNG/EXR roundtrip smoke test.
- [ ] Open on a physical M-series Mac; verify splash, menu and About screen, graph, Viewer and responsive editing.
- [ ] Save, close, reopen and render a small graph; check output values, dimensions and alpha.
- [ ] Test 1080p and 4K sequences, keying/roto/tracking, project relink and cache, then record benchmark measurements.
- [ ] Review licenses, source distribution obligations, project naming/trademarks and signing before release.

## Next phases

1. v0.1: native build and studio test baseline.
2. v0.2: non-destructive shot presets, keyboard workflow, media organization, settings isolation.
3. v0.3: original streamlined workspace with large viewer, node graph, parameter inspector, curve editor and render queue.
4. v0.5: production shot tests and restricted legacy-script importer with explicit conversion reports.
5. v1.0: signed/notarized builds, tested compatibility, recovery/docs and a compliant corresponding-source distribution.

Historical inspiration: [Ron Brinkmann's Shake design sketches](https://digitalcomposting.wordpress.com/2024/05/14/shake-design-documents/). Use interaction ideas (graph dependency highlighting, viewer sampling, parameter animation and curve editing), not a reproduction of the proprietary interface or its assets. Upstream Natron documentation and license notices remain intact. See [LICENSE.txt](../LICENSE.txt) and upstream [README](../README.md). Core source is GPL-2.0-or-later; the packaged binary has GPL-3.0 and other applicable component obligations. Preserve upstream notices and audit dependencies; no Apple code or assets included.

## Four prototype VFX shots

- Green-screen composite: matte, despill, edge refinement, premult and grade.
- Screen replacement: 2D tracking, corner pin and mask.
- CGI element: EXR read, layering, alpha and color pipeline.
- Cleanup: tracked patch/matte and output render.

No completed native build or production capability is claimed until verified.
