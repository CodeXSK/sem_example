#pragma once
#include "Drawing.h"
#include <cmath>
// OnRender already receives an IMpDeviceContext. Avoid a redundant queryInterface
// on legacy SDK3 adapters. Copy retains the interface for this render call only.
class SafeMenuGraphics : public GmpiDrawing::Graphics {
public:
 explicit SafeMenuGraphics(GmpiDrawing_API::IMpDeviceContext* dc) { if(dc) Copy(dc); }
 void FillRoundedRectangle(GmpiDrawing::RoundedRect r,GmpiDrawing::Brush b){if(b.Get())Graphics::FillRoundedRectangle(r,b);}
 void DrawRoundedRectangle(GmpiDrawing::RoundedRect r,GmpiDrawing::Brush b,float w=1){if(b.Get())Graphics::DrawRoundedRectangle(r,b,w);}
 void FillRectangle(GmpiDrawing::Rect r,GmpiDrawing::Brush b){if(b.Get())Graphics::FillRectangle(r,b);}
 void DrawLine(float x,float y,float x2,float y2,GmpiDrawing::Brush b,float w=1){if(b.Get())Graphics::DrawLine(x,y,x2,y2,b,w);}
 void DrawTextU(std::string s,GmpiDrawing::TextFormat_readonly f,GmpiDrawing::Rect r,GmpiDrawing::Brush b,int32_t flags){if(f.Get()&&b.Get())Graphics::DrawTextU(std::move(s),f,r,b,flags);}
 GmpiDrawing::TextFormat menuFont(float size,const char* family,gmpi_gui::IMpGraphicsHost* host){
  auto factory=GetFactory();
  if(!factory.Get()&&host)host->GetDrawingFactory(factory.GetAddressOf());
  if(!factory.Get())return {};
  auto font=factory.CreateTextFormat(size,family);
  for(const char* fallback:{"Arial","Segoe UI","Helvetica","sans-serif"}){
   if(font.Get())break;
   if(std::string(family)!=fallback)font=factory.CreateTextFormat(size,fallback);
  }
  return font;
 }
};
