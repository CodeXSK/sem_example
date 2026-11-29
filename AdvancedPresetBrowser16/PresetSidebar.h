#pragma once
#include "PresetRows.h"
struct SidebarModel { std::vector<PresetRow> navigation, content; std::wstring selected; };
inline SidebarModel presetSidebar(const std::wstring& list, std::wstring selected, bool prefix) {
 auto all=presetRows(list,true,true,{},prefix,true);
 SidebarModel m; for(const auto& r:all) if(r.kind) m.navigation.push_back(r);
 if(std::none_of(m.navigation.begin(),m.navigation.end(),[&](const PresetRow& r){return r.key==selected;})) selected=L"F";
 m.selected=selected; bool collecting=false; int depth=0;
 for(const auto& r:all){if(r.kind&&r.key==selected){collecting=true;depth=r.depth;continue;} if(collecting&&r.kind&&r.depth<=depth)break; if(collecting&&!r.kind)m.content.push_back(r);}
 return m;
}
