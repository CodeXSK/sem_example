Advanced Preset Browser 0.4.14 — Session Reveal and Init Shortcut
Based on v0.4.13. No XML, pin, module ID, preset parser or toggle changes.

Session restore: the SDK Controller::syncPresetControls may add a memory-only
session preset when the restored state has no exact or same-name match on disk.
Track both the host Choice number and its unique, unfiltered list label/path.
When an unchanged Choice number is reassigned to another entry, or a previously
missing entry arrives, request reveal again. Ignore redundant notifications and
normalize the Factory/Other outer wrapper. No writes to Choice during reveal.
The current browsing category remains if it already contains the new choice;
otherwise reveal the corresponding root/category without opening a drawer.
If the host supplies no matching, unique Choice, no selection is guessed.
The module cannot infer a correct choice if SynthEdit itself publishes stale
or incorrect data. The real DAW project must be tested.

Init shortcut: pinned above Factory when at least two sidebar rows fit. It uses
existing Factory theme colors and normal Keep Open / Close On Select behavior.
Prefer unique exact -Init- in the direct Factory list (flat, Other or Factory);
otherwise allow a single emoji-decorated equivalent. Disable if missing,
ambiguous, negative or duplicate numeric ID; never use a User or bank Init.
No preset creation, disk changes or hardcoded program index. Clicking selects
the actual program via Choice and switches to Factory / All. The SDK may not
reload modified parameters if the program index is already selected; this is a
selection shortcut, not an independent reset-to-default command.

Validation: 15 portable test executables passed Clang C++17 with ASan/UBSan,
including same-index replacement by +303 new demo, delayed lists and choices,
manual navigation preservation, duplicate IDs and Init lookup. The new test
was rerun after final guard changes. GCC and Clang GUI syntax checks passed
with NOMINMAX and simulated Windows small macro. XML byte-for-byte unchanged.
Native MSVC/macOS compilation and real SynthEdit/DAW event ordering, rendering
and mouse interactions have not been tested. Keep v0.4.13 as backup.
