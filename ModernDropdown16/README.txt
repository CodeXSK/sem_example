CURRENT RELEASE: see README_CURRENT.txt for setup and current validation.

Modern Dropdown 1.4.0 — SynthEdit 1.6 (source)
Separate GMPI GUI module. Derived from the Advanced Preset Browser 0.4.15
palette, bounded enum parser, Unicode/emoji display utilities and scroll
interaction. The existing preset browser is not modified or included.

BUILD
Copy the entire ModernDropdown16 directory into your sem_example repository,
next to AdvancedPresetBrowser16. Enable add_subdirectory(ModernDropdown16)
if your top-level CMake does not auto-discover modules. Uses the same
build_gmpi_plugin helper and SDK include environment as the existing browser.
Build the ModernDropdown target on Windows/macOS using the normal workflow.
Module ID: Pandocrator Modern Dropdown. No DSP or host parameter registration.

WIRING
Connect Choice and Item List to the same compatible GUI outputs used for
List Entry4 (typically PatchMemory List or another GUI list source). Choice
is a bidirectional int GUI pin; Item List is a string GUI input. It accepts
SDK comma-separated enum values, e.g. LowPass=10,HighPass=20,BPass=30,Peak=40.
Actual enum IDs, including negative values and gaps, are preserved. No automatic
choice is sent for empty, invalid or ambiguous lists. Duplicate IDs are
non-selectable. Separators and submenu labels are displayed as non-selectable
rows (flat, not nested floating submenus); end/column-break markers are omitted.
No native context-menu/Hint/Style pins from List Entry4 are implemented; this
is not an exact drop-in replacement for every List Entry4 function.

INTEGRATED HEADER MODE (default)
Show Header=1, Show Menu=0. Size the module in the GUI editor to include the
header AND the desired expanded menu. Header Height/Width set the clickable
header size; width=0 uses full module width. Click header to toggle open/closed.
When closed only header area draws/accepts clicks. Place the control on top of
other GUI controls. Direction=0 (Down, default): header at the top; panel below.
Direction=1 (Up): header at the bottom; panel above.
Direction=2 (Left): header at the upper right; panel to its left.
Direction=3 (Right): header at the upper left; panel to its right.
The header does not move when opening/closing. Invalid values fall back to
Down. The arrow points toward the panel when closed and away when open.
All four modes are INSIDE the reserved module bounds. For Up, align the
module's bottom edge with the bottom of the desired header. For Left, align
its right edge with the right edge of the desired header. For Right, align
its left edge with the left edge of the desired header. In side modes,
Header Width=0 automatically uses the smaller of half the module width and
Column Width. Set an explicit Header Width for precise placement; leave
sufficient width for the menu. Side panels use the full module height.
Example side layout: module 340x240, Header Width=120, Header Height=28,
Column Width=180, Layout Mode=1, Max Columns=1, Direction=2 or 3.
Direction has no effect when Show Header=0; place the independent panel
on the desired side of the external trigger yourself.
Example: module 180x260, Header Height=28, Row Height=28, Column Width=180,
Layout Mode=1, Max Columns=1, Max Rows=0, for a classic vertical dropdown.

CUSTOM EXTERNAL TRIGGER MODE
Show Header=0. The whole module bounds are the menu panel. Connect Show Menu
to the GUI-only Preset Browser Toggle (Value output), and Image2 Animation
Position to the toggle's Animation Position, as with the preset browser.
The toggle is supplied in the existing browser package, not duplicated here.
Avoid persistent PatchMemory Bool for UI visibility. Hidden panel draws nothing
and returns MP_UNHANDLED for hit testing. Show Menu is a bidirectional GUI
state pin so Close On Select can update a connected toggle.

LAYOUT
Layout Mode=0 fills top-to-bottom, then next column, with horizontal scrolling.
Layout Mode=1 fills left-to-right, then next row, with vertical scrolling.
Max Rows/Max Columns: 0=auto; positive values limit visible grid capacity.
For a single horizontal row: Mode=0, Max Rows=1, Max Columns=0.
For a single vertical column: Mode=1, Max Columns=1, Max Rows=0.
For a 3-column grid: Mode=1, Max Columns=3, Max Rows=0; choose enough width.
Row Height and Column Width are target dimensions; cells stretch to available
width, and may be reduced to fit. Scrollbar appears on overflow. Drag, click
track or use mouse wheel. Header/panel bounds follow the GUI editor size.
Keep Open=1 overrides Close On Select=1. External choice changes highlight
and reveal the item without automatically closing the panel.

THEME
All 15 color pins accept six HEX digits, with or without #. Invalid colors
fall back to defaults. Opacity and Background Opacity range 0..1; the latter
only applies to the menu background. Font Family defaults to Arial; actual
font availability/fallback depends on the platform. Show Check toggles a
vector checkmark; Hide Emoji filters display labels only. Center Text toggles
horizontal alignment. No native OS popup, external artwork or continuous timer.

LIMITS / QA
Embedded, not floating outside module/plugin. Click outside is not captured
and does not automatically close the dropdown; click header or external toggle
again. Keyboard navigation is not implemented. Menus smaller than the space
needed for a row plus scrollbar may have no selectable visible rows; resize.
Parser input limit 4M wchar_t and 65536 entries. Linux GCC and Clang C++17 syntax
checks with supplied SDK and simulated Windows small macro; model test with
10000 randomized layouts, 3000 randomized parser inputs and Unicode; real GUI
class test with simulated SDK pin routing, hit testing, capture and scrolling.
Both test executables passed Clang ASan/UBSan for 1.2. The 10000 randomized
layouts exercise all four directions, with targeted side header/panel bounds,
selection, reveal, scrollbar drag on both axes, tiny geometry and external
trigger tests. GCC syntax with simulated Windows small macro also passed.
All 39 XML pins and the module ID are unchanged from 1.1; Direction remains
integer pin 38 with default 0. Graphics rendering itself and
actual host lifecycle were not exercised. Native MSVC and Apple builds and
SynthEdit/DAW runtime QA are still required before commercial release. Verify
SDK licensing for your distribution separately. No guarantee of bug-free use.

Run portable tests on Linux (set SDK to supplied modules/se_sdk3):
clang++ -std=c++17 -I "$SDK" -fsanitize=address,undefined -g tests/test_model.cpp -o test_model && ./test_model
clang++ -std=c++17 -DNOMINMAX -I "$SDK" -fsanitize=address,undefined -g tests/test_gui.cpp "$SDK/mp_sdk_gui.cpp" "$SDK/mp_sdk_common.cpp" "$SDK/it_enum_list.cpp" -o test_gui && ./test_gui

NUMERIC PROPERTIES / HEADER TRANSPARENCY
This release deliberately changes GUI configuration pin types from int to float and removes the duplicate string/Legacy setting pins. Insert fresh instances after rebuilding and rescanning; do not reuse old saved module instances or integer configuration wiring. Choice remains int and Item List remains string. Numeric controls are discrete: valid fractional values round to the nearest integer; out-of-range and non-finite values fall back to 0. Header Opacity and Header Border Opacity default to 1, range 0..1, independent of the menu background and text/arrow. At zero the respective draw call is skipped, including on hover. Global Opacity still multiplies the colors. Header remains clickable even when transparent.
Direction: 0 Down, 1 Up, 2 Left, 3 Right.
Validation: all 20 tests across the two packages passed with Clang ASan/UBSan on Linux using the supplied SDK, including simulated GUI host pin events, numeric property edge cases and hit testing with zero opacity. GCC C++17 syntax checks (NOMINMAX and simulated small macro) and XML/C++ pin type/ID checks passed. Actual rendering and property-pane behavior, native MSVC and Apple SDK compilation, and real SynthEdit/DAW runtime remain untested. Source only, no commercial certification.
Layout Mode: 0 columns first, 1 rows first. Max Rows and Max Columns: 0 auto, 1..65536 explicit capacity. Example horizontal: mode 0, rows 1, columns 0. Example vertical: mode 1, rows 0, columns 1. 41 GUI pins.
