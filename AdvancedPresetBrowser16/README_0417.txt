Advanced Preset Browser 0.4.17 — Four Directions
Based on v0.4.16. Existing 41 browser pins and three Toggle pins unchanged.
New pins appended: 41 Direction (int 0 Down, 1 Up, 2 Left, 3 Right);
42 Header Mode (int 0 legacy full panel, 1 built-in header, 2 external anchor);
43 Header Width (float 0 auto); 44 Header Height (float 28).
In mode 0, the entire module is the browser and Direction has no effect;
this is the default for backwards compatibility. Existing Toggle connections
work as before. Mode 1 draws a clickable header showing the current preset
name, using existing theme pins. Connect Choice/Item List as before; no
external visibility driver is needed in mode 1. Mode 2 reserves a transparent,
non-interactive anchor rectangle for an external Hi-Res Image + overlay.
Keep the existing Toggle wiring to Show Browser. Place that external button
at the anchor yourself in the GUI editor; no automatic repositioning of other
modules is possible. The header/anchor stays fixed within the module, and the
panel occupies remaining space (2 logical pixel gap); the whole module must
fit the plugin GUI. For Up/Down, Width=0 spans module width. For Left/Right,
Width=0 reserves min(180, half module width). Set explicit width for your art.
Example: module 800x400, header 140x28, mode 2, Direction=1: button at
local (0,372), panel at (0,0) with size 800x370. Coordinates are logical pixels.
Direction affects the panel's position, not its internal rows/columns.
Mouse coordinates and scrollbar operations are translated into panel-local
coordinates. Rendering uses the SDK's transform, restored after rendering.
The original Toggle, IDs, list parser and selection mechanism are unchanged.
Validation: 18 test executables passed with Clang ASan/UBSan, including the
new 10,000 randomized geometry cases and real browser callbacks with a simulated
SDK host, four-direction selection, external anchor pass-through, Keep Open,
scrollbar drag, and legacy mode. GCC and Clang syntax with simulated Windows
macros passed. Native MSVC, Apple SDK, actual rendering, DPI behavior and DAW
runtime still need testing. Mode 1 is optional and should not be combined with
an independent visibility driver. Mode 2 is recommended for the Hi-Res setup.
Existing limitation: hosts that hide GUI without recreation may retain state.
Keep v0.4.16 as a backup. Source only, not a compiled SEM.
