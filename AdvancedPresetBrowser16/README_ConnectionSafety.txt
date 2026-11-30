Connection safety release 0.4.18

Use the new string properties in the right-hand properties pane, rather than a Fixed Values (int) cable. Rescan the updated SEM and insert a fresh module if the editor caches the previous pin list. The original XML pins and plugin IDs have been preserved exactly. New properties are appended, default Legacy, so existing integer wiring continues to work. A valid explicit text value overrides the corresponding old integer pin. Blank, Legacy or unrecognized values defer to the old pin.

Opening Direction: Down, Up, Left, Right (or 0,1,2,3).
Header Setting: Classic (0, ignores Direction), Built-in (1), External (2, for Hi-Res overlay/Toggle). For an upward-opening Hi-Res arrangement set Header Setting=External, Opening Direction=Up, then position external art in the reserved header area.

Safety changes: validate pin IDs, voice index, raw sizes and null payloads before SDK deserialization; normalize boolean and unaligned payloads. Limit wide string payloads to 4M wchar_t. Reject invalid raw payloads rather than letting the SDK memcpy into a scalar of the wrong size. Guard failed graphics factory, brush and text-format creation. These are defensive changes; the observed SynthEdit connection crash has not been reproduced natively.
Browser refuses ambiguous or unknown preset IDs rather than choosing an unintended preset. Toggle uses the same checked pin interface. Explicit C++17 target requirement.

Validation performed with the supplied SDK on Linux: all 20 test executables (18 browser/toggle, 2 dropdown) passed under Clang AddressSanitizer and UndefinedBehaviorSanitizer; integration tests updated with invalid pin sizes, null, wrong voice, valid unaligned int, 4-byte boolean, named settings and 1000 resize/direction updates each. GCC C++17 syntax with simulated Windows small macro; Clang syntax; old XML pin definitions and numeric C++ registrations checked. Native graphics rendering, actual Fixed Values wiring in SynthEdit 1.6, Windows MSVC build, macOS Apple SDK build, and DAW runtime NOT tested. Do not treat this as commercial certification. Keep previous working version as backup. Source only, no compiled SEM.
