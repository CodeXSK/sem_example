#pragma once
#include "PresetRows.h"
struct PresetCell { int index, column, row; };
inline std::vector<PresetCell> presetLayout(const std::vector<PresetRow>& rows,int capacity) {
 capacity=(std::max)(1,capacity); std::vector<PresetCell> cells; int c=0,r=0;
 for(int i=0;i<(int)rows.size();++i) {
  // Each category starts a fresh column. Continuation columns hold presets only.
  if(r>=capacity || (rows[i].kind && r>0)) { ++c; r=0; }
  cells.push_back({i,c,r++});
 }
 return cells;
}
