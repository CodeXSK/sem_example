#pragma once
#include "PresetRows.h"
struct SidebarModel { std::vector<PresetRow> navigation, content; std::wstring selected; };
inline SidebarModel presetSidebar(const std::wstring& list, std::wstring selected, bool prefix, const int* revealId=nullptr) {
 auto all=presetRows(list,true,true,{},prefix,true);
 // Resolve by host ID, never by display name or array index.
 if(revealId){
  std::vector<std::wstring> ancestors;
  for(const auto& r:all){
   if(r.kind){ ancestors.resize(static_cast<size_t>(r.depth)); ancestors.push_back(r.key); }
   else { ancestors.resize(static_cast<size_t>(r.depth)); if(r.id==*revealId && !ancestors.empty()){ selected=ancestors.back(); break; } }
  }
 }
 SidebarModel m; for(const auto& r:all) if(r.kind) m.navigation.push_back(r);
 if(std::none_of(m.navigation.begin(),m.navigation.end(),[&](const PresetRow& r){return r.key==selected;})) selected=L"F";
 m.selected=selected; bool collecting=false; int depth=0;
 for(const auto& r:all){if(r.kind&&r.key==selected){collecting=true;depth=r.depth;continue;} if(collecting&&r.kind&&r.depth<=depth)break; if(collecting&&!r.kind)m.content.push_back(r);}
 return m;
}
