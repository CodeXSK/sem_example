#pragma once
#include <algorithm>
#include <array>
#include <cmath>

// Only real roots receive icons. Ordinary nested categories are text-only.
// Explicitly identified bank roots use the same icon.
inline bool presetHasFolderIcon(int kind) noexcept { return kind == 1 || kind == 2 || kind == 4; }
struct PresetFolderPoint { float x, y; };
// Original, simple outline; no image files, fonts or OS-specific API.
inline constexpr std::array<PresetFolderPoint, 8> presetFolderOutline{{
 {0.06f,0.22f}, {0.38f,0.22f}, {0.49f,0.36f}, {0.91f,0.36f},
 {0.94f,0.40f}, {0.94f,0.83f}, {0.06f,0.83f}, {0.06f,0.22f}
}};
inline float presetFolderSize(float font, float row, float availableWidth) noexcept {
 if(!std::isfinite(font)||!std::isfinite(row)||!std::isfinite(availableWidth)) return 0.0f;
 const float size=(std::min)({font*0.95f,row-8.0f,20.0f,availableWidth-32.0f});
 return size>=8.0f?size:0.0f;
}
