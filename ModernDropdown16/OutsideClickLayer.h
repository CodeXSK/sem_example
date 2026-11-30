#pragma once
#include "CheckedGuiPins.h"
#include <cmath>

// A normal transparent GUI control, not a global event hook. Place above the
// panel controls and below the menu. Capture is used only for a single click.
class OutsideClickLayerGui final : public CheckedGuiPins<MpGuiGfxBase> {
 BoolGuiPin active, dismiss;
 bool armed=false;
 bool inside(GmpiDrawing_API::MP1_POINT p) {
  const auto r=getRect();
  return std::isfinite(p.x)&&std::isfinite(p.y)&&p.x>=0&&p.y>=0&&p.x<r.getWidth()&&p.y<r.getHeight();
 }
 void cancelPress(){
  if(!armed)return;
  armed=false;
  if(getGuiHost()&&getCapture())releaseCapture();
 }
 void activeChanged(){if(!active.getValue())cancelPress();}
 void fire(){if(active.getValue()&&getHost())dismiss=!dismiss.getValue();}
public:
 OutsideClickLayerGui(){
  initializePin(0,active,static_cast<MpGuiBaseMemberPtr2>(&OutsideClickLayerGui::activeChanged));
  initializePin(1,dismiss);
 }
 int32_t MP_STDCALL arrange(GmpiDrawing_API::MP1_RECT r) override {cancelPress();return MpGuiGfxBase::arrange(r);}
 int32_t MP_STDCALL hitTest(GmpiDrawing_API::MP1_POINT p) override {return active.getValue()&&inside(p)?gmpi::MP_OK:gmpi::MP_UNHANDLED;}
 int32_t MP_STDCALL onPointerDown(int32_t flags,GmpiDrawing_API::MP1_POINT p) override {
  if(armed)return gmpi::MP_OK;
  if(hitTest(p)!=gmpi::MP_OK)return gmpi::MP_UNHANDLED;
  if(!(flags&gmpi_gui::GG_POINTER_FLAG_FIRSTBUTTON))return gmpi::MP_OK;
  if(getGuiHost()){
   if(getGuiHost()->setCapture()==gmpi::MP_OK){armed=true;return gmpi::MP_OK;}
   // Some SDK hosts set their module-capture flag before the native call.
   if(getCapture())releaseCapture();
  }
  // No capture available: still dismiss on this press, with no pending state.
  fire();return gmpi::MP_OK;
 }
 int32_t MP_STDCALL onPointerMove(int32_t,GmpiDrawing_API::MP1_POINT p) override {
  if(armed){if(!getGuiHost()||!getCapture()){armed=false;return hitTest(p);}return gmpi::MP_OK;}
  return hitTest(p);
 }
 int32_t MP_STDCALL onPointerUp(int32_t,GmpiDrawing_API::MP1_POINT p) override {
  if(!armed)return hitTest(p);
  const bool captured=getGuiHost()&&getCapture();
  cancelPress();
  if(captured)fire();
  return gmpi::MP_OK;
 }
 int32_t MP_STDCALL onMouseWheel(int32_t,int32_t,GmpiDrawing_API::MP1_POINT p) override {return hitTest(p);}
};
