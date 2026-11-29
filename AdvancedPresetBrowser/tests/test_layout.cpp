#include "PresetLayout.h"
#include <cassert>
int main(){ std::vector<PresetRow> rows{{L"Factory",0,1}}; for(int i=0;i<127;i++)rows.push_back({L"p",i,0}); rows.push_back({L"User",0,2}); for(int i=0;i<127;i++)rows.push_back({L"u",i+127,0}); auto a=presetLayout(rows,16); assert(a.size()==256); for(int i=0;i<256;i++){assert(a[i].index==i); assert(a[i].row==i%16); assert(a[i].column==i/16);} assert(a[128].row==0); auto b=presetLayout(rows,15); assert(b[128].row==0); assert(b[128].column==9); }
