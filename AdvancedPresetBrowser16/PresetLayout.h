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
// Keep current view if already visible; otherwise expose the selected column.
inline int presetRevealOffset(int column,int offset,int visibleColumns,int totalColumns){
 visibleColumns=(std::max)(1,visibleColumns);
 const int limit=(std::max)(0,totalColumns-visibleColumns);
 offset=std::clamp(offset,0,limit);
 if(column<0||column>=totalColumns)return offset;
 if(column<offset)return column;
 if(column-offset>=visibleColumns)return std::clamp(column-visibleColumns+1,0,limit);
 return offset;
}
