#include "PresetRows.h"
#include <cassert>
int main(){
 std::wstring categories=L",User,Bass";
 auto r=presetRows(L"-Init-,Disk preset,Deep",true,true,{L"F4:Bass"},false,&categories);
 assert(r.size()==6 && r[1].name==L"-Init-" && r[1].id==0 && r[3].id==2 && r[5].id==1);
 auto a=presetRows(L">>>> user ,Disk=42,<<<<",true,true);assert(a.size()==3&&a[2].id==42);
 auto b=presetRows(L"",true,true);assert(b.size()==1);
}
