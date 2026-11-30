Advanced Preset Browser 0.4.16 — Hi-Res overlay toggle
Based on v0.4.15. Only Preset Browser Toggle changed in production code.
New GUI input pin 2: Mouse Down (bool, default false). Existing pins 0 and 1
and all 41 browser pins and module IDs are unchanged.
Wiring: Text Entry4 Mouse Down -> Preset Browser Toggle Mouse Down;
Toggle Animation Position -> s Hi-Res Image Animation Position;
Toggle Value -> Advanced Preset Browser Show Browser.
Remove PatchMemory Bool, Bool To Int and Increment3 from this visibility
circuit. Do not leave a second visibility driver. Keep the existing clickable
Text Entry4 overlay and its settings; its press/release toggles once on release,
matching Increment3. The Hi-Res Image only displays the state. If using a
clickable Image2 instead, use the previous animation-only wiring; do not feed
both click sources for a single action. Choice and Item List stay unchanged.
The toggle initializes closed on GUI creation, ignores an initially held input,
ignores repeated identical notifications, and updates the animation when the
browser closes itself via Value. No new DSP, host parameter, or timers.
Validation: actual Toggle class with simulated synchronous SDK host, eight
initial pin combinations, stale input, repeated notifications, press/release,
legacy animation updates and browser close feedback passed Clang ASan/UBSan.
GCC and Clang C++17 syntax checks with NOMINMAX and small=char passed.
Native Windows/macOS compilation and real SynthEdit/DAW wiring not tested.
Host hiding (without GUI destruction) still does not trigger initialize().
If upgrading an existing SEM instance does not expose pin 2, insert a fresh
Preset Browser Toggle and reconnect. Keep the v0.4.15 zip as backup.
