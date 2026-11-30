#pragma once
#include <algorithm>
#include <cmath>

// Geometry in module-local logical pixels. The panel retains its own local
// coordinate system, independent of the anchor and host DPI transform.
struct PresetBox {
 float x=0,y=0,w=0,h=0;
 bool contains(float px,float py) const {
  return std::isfinite(px)&&std::isfinite(py)&&w>0&&h>0&&px>=x&&py>=y&&px<x+w&&py<y+h;
 }
};
struct PresetDirectionLayout { PresetBox anchor, panel; };
inline PresetDirectionLayout presetDirectionLayout(float w,float h,int mode,int direction,float headerWidth,float headerHeight){
 PresetDirectionLayout l;
 if(!std::isfinite(w)||!std::isfinite(h)||w<4||h<4||w>1e6f||h>1e6f)return l;
 if(mode!=1&&mode!=2){l.panel={0,0,w,h};return l;}
 if(direction<0||direction>3)direction=0;
 const bool side=direction>=2;
 const float autoWidth=side?(std::min)(180.f,w*.5f):w;
 const float hw=std::isfinite(headerWidth)&&headerWidth>0?std::clamp(headerWidth,1.f,w):autoWidth;
 const float hh=std::isfinite(headerHeight)?std::clamp(headerHeight,1.f,h):(std::min)(28.f,h);
 l.anchor={direction==2?w-hw:0.f,direction==1?h-hh:0.f,hw,hh};
 const float gap=2.f;
 switch(direction){
 case 1:l.panel={0,0,w,(std::max)(0.f,h-hh-gap)};break;
 case 2:l.panel={0,0,(std::max)(0.f,w-hw-gap),h};break;
 case 3:l.panel={hw+gap,0,(std::max)(0.f,w-hw-gap),h};break;
 default:l.panel={0,hh+gap,w,(std::max)(0.f,h-hh-gap)};break;
 }
 if(l.panel.w<16||l.panel.h<16)l.panel={};
 return l;
}
