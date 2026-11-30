#include "mp_sdk_gui2.h"
#include <algorithm>
#include <string>
#include <vector>
#include <cmath>
using namespace gmpi;
using namespace gmpi_gui;
using namespace gmpi_gui_api;
using namespace GmpiDrawing;
class ModernContextMenu : public MpGuiGfxBase {
 IntGuiPin action, clicks;
 BoolGuiPin opened;
 StringGuiPin items;
 IntGuiPin bgColor,borderColor,hoverColor,textColor;
 FloatGuiPin opacity,fontSize,menuWidth,rowHeight,borderWidth;
 BoolGuiPin debug, overlay;
 IntGuiPin leftPassed, rightHits;
 int passed=0,hits=0;
 bool visible=false,rightHeld=false,leftHeld=false;
 int hover=-1,count=0;
 float x=0,y=0,w=180,h=92,rh=28;
 std::vector<std::string> labels;
 static float clamp(float v,float lo,float hi){return std::isfinite(v)?(std::max)(lo,(std::min)(v,hi)):lo;}
 float width(){auto r=getRect();return (std::max)(0.f,r.right-r.left);}
 float height(){auto r=getRect();return (std::max)(0.f,r.bottom-r.top);}
 int item(MP1_POINT p){if(p.x<x+4||p.x>=x+w-4||p.y<y+4||p.y>=y+h-4)return -1;int i=int((p.y-y-4)/rh);return i>=0&&i<int(labels.size())?i:-1;}
 void close(){visible=false;hover=-1;opened=false;rightHeld=false;leftHeld=false;if(getCapture())releaseCapture();invalidateRect();}
 void changed(){if(visible)close();invalidateRect();}
 void parse(){labels.clear();std::wstring s=items;std::string v;for(auto c:s){if(c==L'|'||c==L'\n'){if(!v.empty())labels.push_back(v);v.clear();}else if(c!=L'\r'){if(c<128)v+=char(c);else v+='?';}if(labels.size()>=64)break;}if(!v.empty()&&labels.size()<64)labels.push_back(v);}
 static Color rgb(int v,float a){return Color::FromBytes((v>>16)&255,(v>>8)&255,v&255,static_cast<int>(a*255.f+0.5f));}
public:
 ModernContextMenu(){initializePin(action);initializePin(clicks);initializePin(opened);initializePin(items);initializePin(bgColor);initializePin(borderColor);initializePin(hoverColor);initializePin(textColor);initializePin(opacity);initializePin(fontSize);initializePin(menuWidth);initializePin(rowHeight);initializePin(borderWidth);initializePin(debug);initializePin(overlay);initializePin(leftPassed);initializePin(rightHits);}
 int32_t MP_STDCALL measure(MP1_SIZE, MP1_SIZE* desired) override {desired->width=320;desired->height=200;return MP_OK;}
 bool inside(MP1_POINT p){return p.x>=0 && p.y>=0 && p.x<width() && p.y<height();}
 // Legacy hit testing has no button information: retain a hit for compatibility.
 int32_t MP_STDCALL hitTest(MP1_POINT p) override {return inside(p)?MP_OK:MP_UNHANDLED;}
 int32_t MP_STDCALL hitTest2(int32_t flags,MP1_POINT p) override {
  if(visible)return MP_OK;
  if(!inside(p))return MP_UNHANDLED;
  if(!overlay)return MP_OK;
  if(flags & GG_POINTER_FLAG_SECONDBUTTON)return MP_OK;
  return MP_UNHANDLED;
 }
 int32_t MP_STDCALL onPointerDown(int32_t flags,MP1_POINT p) override {
  if(flags & GG_POINTER_FLAG_SECONDBUTTON){
   if(visible)close();++count;clicks=count;rightHits=++hits;parse();
   if(labels.empty()||width()<48||height()<24)return MP_OK;
   w=clamp(menuWidth,48,width());rh=clamp(rowHeight,16,128);
   float fit=(height()-8)/float(labels.size());if(fit<12){invalidateRect();return MP_OK;}rh=(std::min)(rh,fit);h=8+rh*labels.size();
   x=clamp(p.x,0,width()-w);y=clamp(p.y,0,(std::max)(0.f,height()-h));
   visible=true;rightHeld=true;hover=-1;opened=true;action=0;setCapture();invalidateRect();return MP_OK;
  }
  if(!visible){if(flags & GG_POINTER_FLAG_FIRSTBUTTON)leftPassed=++passed;return MP_UNHANDLED;}
  if(flags & GG_POINTER_FLAG_FIRSTBUTTON){int i=item(p);leftHeld=true;hover=i;invalidateRect();return MP_OK;}
  return MP_OK;
 }
 int32_t MP_STDCALL onPointerMove(int32_t,MP1_POINT p) override {if(!visible)return MP_UNHANDLED;int i=item(p);if(i!=hover){hover=i;invalidateRect();}return MP_OK;}
 int32_t MP_STDCALL onPointerUp(int32_t,MP1_POINT p) override {if(rightHeld){rightHeld=false;return MP_OK;}if(visible&&leftHeld){int i=item(p);close();if(i>=0)action=i+1;return MP_OK;}return visible?MP_OK:MP_UNHANDLED;}
 int32_t MP_STDCALL arrange(MP1_RECT r) override {if(visible)close();return MpGuiGfxBase::arrange(r);}
 int32_t MP_STDCALL OnRender(GmpiDrawing_API::IMpDeviceContext* dc) override {
  Graphics g(dc);float a=clamp(opacity,0,1);
  auto border=g.CreateSolidColorBrush(rgb(borderColor,a));auto bg=g.CreateSolidColorBrush(rgb(bgColor,a));auto hi=g.CreateSolidColorBrush(rgb(hoverColor,a));auto fg=g.CreateSolidColorBrush(rgb(textColor,a));
  auto fmt=g.GetFactory().CreateTextFormat(clamp(fontSize,8,64),"Arial");fmt.SetParagraphAlignment(ParagraphAlignment::Center);fmt.SetWordWrapping(WordWrapping::NoWrap);
  if(debug){auto db=g.CreateSolidColorBrush(Color::FromBytes(26,28,33));auto df=g.CreateSolidColorBrush(Color::FromBytes(225,229,235));if(!overlay)g.FillRectangle(Rect(0,0,width(),height()),db);g.DrawTextU(std::string(overlay?"GLOBAL OVERLAY (TEST)":"RIGHT CLICK HERE"),fmt,Rect(12,8,width()-8,38),df);g.DrawTextU(std::string("Right: ")+std::to_string(count)+"  Left delivered: "+std::to_string(passed),fmt,Rect(12,38,width()-8,68),df);}
  if(!visible)return MP_OK;
  float b=clamp(borderWidth,0,4);b=(std::min)(b,(std::min)(w,h)*0.25f);
  if(b>0)g.FillRectangle(Rect(x,y,x+w,y+h),border);g.FillRectangle(Rect(x+b,y+b,x+w-b,y+h-b),bg);
  for(int i=0;i<int(labels.size());++i){float t=y+4+i*rh;if(i==hover)g.FillRectangle(Rect(x+4,t,x+w-4,t+rh),hi);g.DrawTextU(labels[i],fmt,Rect(x+12,t,x+w-8,t+rh),fg);}
  return MP_OK;
 }
};
GMPI_REGISTER_GUI(MP_SUB_TYPE_GUI2, ModernContextMenu, L"Pandocrator Modern Context Menu v04");
