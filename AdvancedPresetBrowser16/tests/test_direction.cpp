#include "PresetDirection.h"
#include <cassert>
#include <limits>
#include <random>
int main(){
 auto l=presetDirectionLayout(800,400,0,3,140,28);assert(l.panel.w==800&&l.panel.h==400&&l.anchor.w==0);
 for(int mode:{1,2})for(int d=0;d<4;++d){l=presetDirectionLayout(800,400,mode,d,140,28);assert(l.anchor.w==140&&l.anchor.h==28);
  if(d==0)assert(l.panel.y==30&&l.panel.h==370);
  if(d==1)assert(l.anchor.y==372&&l.panel.h==370);
  if(d==2)assert(l.anchor.x==660&&l.panel.w==658);
  if(d==3)assert(l.panel.x==142&&l.panel.w==658);
 }
 std::mt19937 gen(117);std::uniform_real_distribution<float> f(-500,2000);
 for(int i=0;i<10000;++i){float w=f(gen),h=f(gen);int mode=gen()%4,dir=gen()%6; l=presetDirectionLayout(w,h,mode,dir,f(gen),f(gen));
  for(auto b:{l.anchor,l.panel}){assert(std::isfinite(b.x)&&std::isfinite(b.y)&&std::isfinite(b.w)&&std::isfinite(b.h));assert(b.w>=0&&b.h>=0);if(b.w&&b.h){assert(b.x>=0&&b.y>=0&&b.x+b.w<=w+.001f&&b.y+b.h<=h+.001f);assert(b.contains(b.x+b.w*.5f,b.y+b.h*.5f));}}
  if(l.anchor.w&&l.panel.w){assert(l.anchor.x+l.anchor.w<=l.panel.x+.001f||l.panel.x+l.panel.w<=l.anchor.x+.001f||l.anchor.y+l.anchor.h<=l.panel.y+.001f||l.panel.y+l.panel.h<=l.anchor.y+.001f);}
 }
 l=presetDirectionLayout(std::numeric_limits<float>::quiet_NaN(),400,1,1,140,28);assert(l.panel.w==0&&l.anchor.w==0);
}
