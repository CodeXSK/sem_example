Connection safety release 1.3

Use the new string properties in the right-hand properties pane, rather than a Fixed Values (int) cable. Rescan the updated SEM and insert a fresh module if the editor caches the previous pin list. The original XML pins and plugin IDs have been preserved exactly. New properties are appended, default Legacy, so existing integer wiring continues to work. A valid explicit text value overrides the corresponding old integer pin. Blank, Legacy or unrecognized values defer to the old pin.

Opening Direction: Down, Up, Left, Right (or 0,1,2,3).
Layout Setting: Columns (0, fill down first), Rows (1, fill across first).
Rows Setting / Columns Setting: Auto (0) or an integer 1..65536. For a vertical list set Layout Setting=Rows and Columns Setting=1. Header Width/Height and the total module dimensions work as before.

Safety changes: validate pin IDs, voice index, raw sizes and null payloads before SDK deserialization; normalize boolean and unaligned payloads. Limit wide string payloads to 4M wchar_t. Reject invalid raw payloads rather than letting the SDK memcpy into a scalar of the wrong size. Guard failed graphics factory, brush and text-format creation. These are defensive changes; the observed SynthEdit connection crash has not been reproduced natively.
Font creation falls back to Arial if the requested font fails.

Validation performed with the supplied SDK on Linux: all 20 test executables (18 browser/toggle, 2 dropdown) passed under Clang AddressSanitizer and UndefinedBehaviorSanitizer; integration tests updated with invalid pin sizes, null, wrong voice, valid unaligned int, 4-byte boolean, named settings and 1000 resize/direction updates each. GCC C++17 syntax with simulated Windows small macro; Clang syntax; old XML pin definitions and numeric C++ registrations checked. Native graphics rendering, actual Fixed Values wiring in SynthEdit 1.6, Windows MSVC build, macOS Apple SDK build, and DAW runtime NOT tested. Do not treat this as commercial certification. Keep previous working version as backup. Source only, no compiled SEM.
