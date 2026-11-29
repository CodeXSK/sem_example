#include "PresetFolderIcon.h"
#include "PresetSidebar.h"
#include <cassert>
#include <limits>
int main(){
 auto model=presetSidebar(L">>>>Other,Bass - Deep=7,Drums - Kick=9,<<<<,>>>>User,MyPreset=70,<<<<",L"U",true);
 int icons=0; for(const auto& row:model.navigation){ if(presetHasFolderIcon(row.kind)){++icons;assert(row.key==L"F"||row.key==L"U");} else assert(row.kind==3); }
 assert(icons==2);assert(!presetHasFolderIcon(0));assert(!presetHasFolderIcon(3));assert(!presetHasFolderIcon(-1));
 auto empty=presetSidebar(L"",L"F",true);assert(empty.navigation.size()==1&&presetHasFolderIcon(empty.navigation[0].kind));
 assert(presetFolderSize(13,28,140)>8);assert(presetFolderSize(36,16,140)==8);assert(presetFolderSize(13,28,30)==0);assert(presetFolderSize(std::numeric_limits<float>::quiet_NaN(),28,140)==0);
 for(float font:{8.f,13.f,36.f}) for(float row:{16.f,28.f,80.f}) for(float width:{0.f,30.f,60.f,140.f,600.f}){auto sz=presetFolderSize(font,row,width);assert(sz==0||(sz>=8&&sz<=20&&sz<=row-8&&sz<=width-32));}
 assert(presetFolderOutline.front().x==presetFolderOutline.back().x&&presetFolderOutline.front().y==presetFolderOutline.back().y);
 for(auto p:presetFolderOutline)assert(p.x>=0&&p.x<=1&&p.y>=0&&p.y<=1);
}
