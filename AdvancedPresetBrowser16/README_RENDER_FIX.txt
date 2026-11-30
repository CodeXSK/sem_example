Rendering compatibility update (SDK3 / SynthEdit 1.6 target)
- Retain the typed IMpDeviceContext passed by OnRender directly; do not query it again.
- Initialize nonzero XML input defaults locally before host updates; host updates still override them.
- Graceful partial drawing when individual brushes or font resources are unavailable; font fallbacks.
- Supply a useful initial measured size for zero/nonfinite size requests.
- All XML pin declarations, IDs and module IDs unchanged.
- All 24 test executables across both packages passed under Clang ASan/UBSan on Linux, including simulated device-context rendering and resource failure tests.
- Native SynthEdit 1.6 rendering and Windows/macOS compilation remain unverified.
First test: use a fresh instance, default opacity 1, nonzero GUI size. For the preset browser set Header Mode=1 or Show Browser=true. Outside Click Layer not required.
