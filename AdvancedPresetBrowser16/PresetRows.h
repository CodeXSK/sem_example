#pragma once
#include "SafePresetInput.h"
#include <vector>
#include <algorithm>
#include <set>
#include <map>
struct PresetRow { std::wstring name; int id; int kind; std::wstring key{}; int depth=0; bool open=false; };
struct PresetNode { std::wstring name; int id=0; bool group=true; std::vector<PresetNode> children; };
inline std::wstring presetKeyPart(const std::wstring& name){return std::to_wstring(name.size())+L":"+name;}
inline PresetNode& groupNode(PresetNode& n,const std::wstring& name){for(auto& c:n.children)if(c.group&&c.name==name)return c; n.children.push_back({name});return n.children.back();}
inline void emitPreset(const PresetNode& n,std::vector<PresetRow>& rows,const std::wstring& key,int depth,const std::set<std::wstring>& opened,bool allOpen=false){
 for(const auto& c:n.children){if(!c.group){rows.push_back({c.name,c.id,0,L"",depth,false});continue;} auto k=key+presetKeyPart(c.name); bool open=allOpen||opened.count(k)!=0; rows.push_back({c.name,0,3,k,depth,open});if(open)emitPreset(c,rows,k,depth+1,opened,allOpen);}
}
inline std::vector<PresetRow> presetRows(const std::wstring& list,bool factoryOpen,bool userOpen,const std::set<std::wstring>& opened={},bool prefixCategories=false,bool allOpen=false){
 PresetNode factory{L"Factory"},user{L"User"}; std::map<std::wstring,PresetNode> banks; std::vector<std::wstring> path; std::vector<enum_entry> entries; if(!parsePresetInput(list,entries))return {{L"Factory",0,1,L"F",0,factoryOpen}};
 for(const auto& e:entries){switch(e.getType()){
 case enum_entry_type::SubMenu:if(path.size()>=32)return {{L"Factory",0,1,L"F",0,factoryOpen}};path.push_back(e.text.substr(4));break;
 case enum_entry_type::SubMenuEnd:if(!path.empty())path.pop_back();break;
 case enum_entry_type::Normal:{bool u=!path.empty()&&path.front()==L"User"; auto* node=u?&user:&factory;size_t start=!path.empty()&&(u||path.front()==L"Other"||path.front()==L"Factory")?1:0; auto label=e.text; std::wstring bank;
 // A bank must be explicitly identified. Never infer identity from arbitrary folders.
 if(start<path.size()&&path[start].compare(0,6,L"Bank: ")==0&&path[start].size()>6){bank=path[start].substr(6);++start;}
 else if(prefixCategories&&start==path.size()&&label.compare(0,7,L"Bank - ")==0){auto end=label.find(L" - ",7);if(end!=std::wstring::npos&&end>7&&end+3<label.size()){bank=label.substr(7,end-7);label=label.substr(end+3);}}
 if(!bank.empty()){auto it=banks.try_emplace(bank,PresetNode{bank});node=&it.first->second;}
 const bool atRoot=start==path.size();
 for(size_t i=start;i<path.size();++i)node=&groupNode(*node,path[i]);
 if(prefixCategories&&atRoot){auto p=label.find(L" - ");int levels=0;while(p!=std::wstring::npos&&p>0&&p+3<label.size()&&levels++<32){node=&groupNode(*node,label.substr(0,p));label=label.substr(p+3);p=label.find(L" - ");}}
 node->children.push_back({label,e.value,false,{}});break;}
 default:break;}}
 std::vector<PresetRow> rows{{L"Factory",0,1,L"F",0,factoryOpen}};if(factoryOpen)emitPreset(factory,rows,L"F",1,opened,allOpen);
 if(!user.children.empty()){rows.push_back({L"User",0,2,L"U",0,userOpen});if(userOpen)emitPreset(user,rows,L"U",1,opened,allOpen);}
 for(const auto& entry:banks){const auto key=L"B"+presetKeyPart(entry.first);const bool open=allOpen||opened.count(key)!=0;rows.push_back({entry.first,0,4,key,0,open});if(open)emitPreset(entry.second,rows,key,1,opened,allOpen);}
 return rows;
}
