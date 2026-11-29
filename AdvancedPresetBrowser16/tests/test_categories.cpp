#include "PresetRows.h"
#include <cassert>
int main(){auto a=presetRows(L">>>>Other,>>>>Bass,Deep=17,<<<<,>>>>Leads,Bright=31,<<<<,<<<<,>>>>User,Custom=70,<<<<",true,false);assert(a.size()==4&&a[1].name==L"Bass"&&a[2].name==L"Leads"&&a[3].kind==2);auto b=presetRows(L"Bass / Deep=17,Leads / Bright=31",true,false,{L"F4:Bass"},true);assert(b.size()==4&&b[2].id==17&&b[2].name==L"Deep");auto c=presetRows(L"Bass / Deep=17",true,false);assert(c[1].name==L"Bass / Deep");}
