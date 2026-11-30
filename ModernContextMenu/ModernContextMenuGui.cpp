#include "mp_sdk_gui2.h"
#include <algorithm>
#include <string>
using namespace gmpi;
using namespace gmpi_gui;
using namespace gmpi_gui_api;
using namespace GmpiDrawing;
class ModernContextMenu : public MpGuiGfxBase {
 IntGuiPin action, clicks;
 BoolGuiPin opened;
 bool visible=false, rightHeld=false;
 int hover=-1, count=0, rightCount=0, leftCount=0;
 float x=0,y=0,w=164,h=92;
 const char* labels[3]={"Settings (test)","About (test)","Close"};
 float width(){auto r=getRect();return (std::max)(0.f,r.right-r.left);}
 float height(){auto r=getRect();return (std::max)(0.f,r.bottom-r.top);}
 int item(MP1_POINT p){if(p.x<x+4||p.x>=x+w-4||p.y<y+4||p.y>=y+h-4)return -1;return (std::min)(2,int((p.y-y-4)/28));}
 void close(){visible=false;hover=-1;opened=false;if(getCapture())releaseCapture();invalidateRect();}
public:
 ModernContextMenu(){initializePin(action);initializePin(clicks);initializePin(opened);}
 int32_t MP_STDCALL measure(MP1_SIZE, MP1_SIZE* desired) override {desired->width=320;desired->height=200;return MP_OK;}
 int32_t MP_STDCALL hitTest(MP1_POINT) override {return MP_OK;}
 int32_t MP_STDCALL hitTest2(int32_t flags,MP1_POINT) override {return MP_OK;}
 int32_t MP_STDCALL onPointerDown(int32_t flags,MP1_POINT p) override {
  if(flags & GG_POINTER_FLAG_SECONDBUTTON){
   ++rightCount; clicks=rightCount; invalidateRect();
   if(width()<w||height()<h)return MP_OK;
   x=(std::max)(0.f,(std::min)(p.x,width()-w));y=(std::max)(0.f,(std::min)(p.y,height()-h));
   visible=true;rightHeld=true;hover=-1;opened=true;action=0;setCapture();invalidateRect();return MP_OK;
  }
  if(!visible){if(flags & GG_POINTER_FLAG_FIRSTBUTTON){++leftCount;invalidateRect();return MP_OK;}return MP_UNHANDLED;}
  if(flags & GG_POINTER_FLAG_FIRSTBUTTON){int i=item(p);close();if(i>=0){action=i+1;}return MP_OK;}
  return MP_OK;
 }
 int32_t MP_STDCALL onPointerMove(int32_t,MP1_POINT p) override {if(!visible)return MP_UNHANDLED;int i=item(p);if(i!=hover){hover=i;invalidateRect();}return MP_OK;}
 int32_t MP_STDCALL onPointerUp(int32_t,MP1_POINT) override {if(rightHeld){rightHeld=false;return MP_OK;}return MP_OK;}
 int32_t MP_STDCALL arrange(MP1_RECT r) override {if(visible)close();return MpGuiGfxBase::arrange(r);}
 int32_t MP_STDCALL OnRender(GmpiDrawing_API::IMpDeviceContext* dc) override {
  Graphics g(dc);
  auto border=g.CreateSolidColorBrush(Color::FromBytes(65,69,77));
  auto bg=g.CreateSolidColorBrush(Color::FromBytes(26,28,33));
  auto hi=g.CreateSolidColorBrush(Color::FromBytes(48,57,70));
  auto fg=g.CreateSolidColorBrush(Color::FromBytes(225,229,235));
  auto fmt=g.GetFactory().CreateTextFormat(13.f,"Arial");
  fmt.SetParagraphAlignment(ParagraphAlignment::Center);fmt.SetWordWrapping(WordWrapping::NoWrap);
  g.FillRectangle(Rect(0,0,width(),height()),border);
  g.FillRectangle(Rect(1,1,width()-1,height()-1),bg);
  g.DrawTextU(std::string("RIGHT CLICK HERE"),fmt,Rect(12,8,width()-8,38),fg);
  g.DrawTextU(std::string("Left: ")+std::to_string(leftCount)+"   Right: "+std::to_string(rightCount),fmt,Rect(12,38,width()-8,68),fg);
  if(!visible)return MP_OK;
  g.FillRectangle(Rect(x,y,x+w,y+h),border);g.FillRectangle(Rect(x+1,y+1,x+w-1,y+h-1),bg);
  for(int i=0;i<3;++i){float t=y+4+i*28;if(i==hover)g.FillRectangle(Rect(x+4,t,x+w-4,t+28),hi);g.DrawTextU(std::string(labels[i]),fmt,Rect(x+12,t,x+w-8,t+28),fg);}
  return MP_OK;
 }
};
GMPI_REGISTER_GUI(MP_SUB_TYPE_GUI2, ModernContextMenu, L"Pandocrator Modern Context Menu v02");
