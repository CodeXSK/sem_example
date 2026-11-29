#pragma once
#include "it_enum_list.h"
#include <vector>
#include <algorithm>
#include <set>
#include <cwctype>
struct PresetRow { std::wstring name; int id; int kind; std::wstring key{}; int depth=0; bool open=false; };
struct PresetNode { std::wstring name; int id=0; bool group=true; std::vector<PresetNode> children; };
inline PresetNode& groupNode(PresetNode& n,const std::wstring& name){for(auto& c:n.children)if(c.group&&c.name==name)return c; n.children.push_back({name});return n.children.back();}
inline void emitPreset(const PresetNode& n,std::vector<PresetRow>& rows,const std::wstring& key,int depth,const std::set<std::wstring>& opened){
 for(const auto& c:n.children){if(!c.group){rows.push_back({c.name,c.id,0,L"",depth,false});continue;} auto k=key+std::to_wstring(c.name.size())+L":"+c.name; bool open=opened.count(k)!=0; rows.push_back({c.name,0,3,k,depth,open});if(open)emitPreset(c,rows,k,depth+1,opened);}
}
inline std::wstring categoryKey(std::wstring v){while(!v.empty()&&iswspace(v.front()))v.erase(0,1);while(!v.empty()&&iswspace(v.back()))v.pop_back();for(auto& c:v)c=static_cast<wchar_t>(towlower(c));return v;}
inline std::vector<PresetRow> presetRows(const std::wstring& list,bool factoryOpen,bool userOpen,const std::set<std::wstring>& opened={},bool prefixCategories=false,const std::wstring* hostCategories=nullptr){
 PresetNode factory{L"Factory"},user{L"User"}; std::vector<std::wstring> path; it_enum_list it(list); it_enum_list cats(hostCategories?*hostCategories:L""); cats.First();
 for(it.First();!it.IsDone();it.Next()){const auto& e=*it.CurrentItem();if(hostCategories){path.clear();if(!cats.IsDone()){auto cat=cats.CurrentItem()->text;if(!cat.empty())path.push_back(cat);cats.Next();}} switch(hostCategories?enum_entry_type::Normal:e.getType()){
 case enum_entry_type::SubMenu:path.push_back(e.text.substr(4));break;
 case enum_entry_type::SubMenuEnd:if(!path.empty())path.pop_back();break;
 case enum_entry_type::Normal:{if(e.text.empty())break; auto root=path.empty()?L"":categoryKey(path.front()); bool u=root==L"user"; auto* node=u?&user:&factory;size_t start=!path.empty()&&(u||root==L"other"||root==L"factory")?1:0;for(size_t i=start;i<path.size();++i)node=&groupNode(*node,path[i]);auto label=e.text;
 if(prefixCategories&&!u){auto p=label.find(L" / ");while(p!=std::wstring::npos&&p>0&&p+3<label.size()){node=&groupNode(*node,label.substr(0,p));label=label.substr(p+3);p=label.find(L" / ");}}
 node->children.push_back({label,hostCategories?e.index:e.value,false,{}});break;}
 default:break;}}
 std::vector<PresetRow> rows{{L"Factory",0,1,L"F",0,factoryOpen}};if(factoryOpen)emitPreset(factory,rows,L"F",1,opened);if(!user.children.empty()){rows.push_back({L"User",0,2,L"U",0,userOpen});if(userOpen)emitPreset(user,rows,L"U",1,opened);}return rows;
}
