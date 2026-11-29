#pragma once
#include "PresetRows.h"
struct SidebarModel { std::vector<PresetRow> navigation, content; std::wstring selected; };
inline SidebarModel presetSidebar(const std::wstring& list, std::wstring selected, bool prefix) {
 std::set<std::wstring> expanded;
 auto all=presetRows(list,true,true,expanded,prefix);
 // Expand every group for navigation, never mutate the original IDs.
 for(;;){bool changed=false; for(const auto& r:all) if(r.kind==3) changed|=expanded.insert(r.key).second; if(!changed)break; all=presetRows(list,true,true,expanded,prefix);}
 SidebarModel m; for(const auto& r:all) if(r.kind) m.navigation.push_back(r);
 if(std::none_of(m.navigation.begin(),m.navigation.end(),[&](const PresetRow& r){return r.key==selected;})) selected=L"F";
 m.selected=selected; bool collecting=false; int depth=0;
 for(const auto& r:all){if(r.kind&&r.key==selected){collecting=true;depth=r.depth;continue;} if(collecting&&r.kind&&r.depth<=depth)break; if(collecting&&!r.kind)m.content.push_back(r);}
 return m;
}
