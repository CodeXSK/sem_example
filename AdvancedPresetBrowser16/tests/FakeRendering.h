#include <memory>
#pragma once
#include "Drawing.h"
#include <cassert>
#include <cstring>
#include <vector>
using namespace GmpiDrawing_API;
#define UNKNOWN_METHODS \
 int32_t MP_STDCALL queryInterface(const gmpi::MpGuid&,void** out) override {*out=nullptr;return gmpi::MP_NOSUPPORT;} \
 int32_t MP_STDCALL addRef() override {return ++refs;} \
 int32_t MP_STDCALL release() override {return --refs;}
struct FakeBrush final : IMpSolidColorBrush {
 int refs=0; MP1_COLOR color{};
 UNKNOWN_METHODS
 void MP_STDCALL GetFactory(GmpiDrawing_API::IMpFactory** f) override {*f=nullptr;}
 void MP_STDCALL SetColor(const MP1_COLOR* c) override {color=*c;}
 MP1_COLOR MP_STDCALL GetColor() override {return color;}
};
struct FakeFont final : IMpTextFormat {
 int refs=0; UNKNOWN_METHODS
 int32_t MP_STDCALL SetTextAlignment(MP1_TEXT_ALIGNMENT) override {return 0;}
 int32_t MP_STDCALL SetParagraphAlignment(MP1_PARAGRAPH_ALIGNMENT) override {return 0;}
 int32_t MP_STDCALL SetWordWrapping(MP1_WORD_WRAPPING) override {return 0;}
 void MP_STDCALL GetTextExtentU(const char*,int32_t,MP1_SIZE* s) override {*s={10,10};}
 int32_t MP_STDCALL GetFontMetrics(MP1_FONT_METRICS* m) override {*m={};return 0;}
 int32_t MP_STDCALL SetLineSpacing(float,float) override {return 0;}
};
struct FakeFactory final : GmpiDrawing_API::IMpFactory {
 int refs=0; bool missing=false, failArial=false; FakeFont font; int fontCalls=0;
 UNKNOWN_METHODS
 int32_t MP_STDCALL CreatePathGeometry(IMpPathGeometry** p) override {*p=nullptr;return -1;}
 int32_t MP_STDCALL CreateTextFormat(const char* family,void*,MP1_FONT_WEIGHT,MP1_FONT_STYLE,MP1_FONT_STRETCH,float,void*,IMpTextFormat** out) override {
 ++fontCalls;*out=nullptr;if(missing||(failArial&&strcmp(family,"Arial")==0))return gmpi::MP_FAIL;*out=&font;font.addRef();return 0;}
 int32_t MP_STDCALL CreateImage(int32_t,int32_t,IMpBitmap** p) override {*p=nullptr;return -1;}
 int32_t MP_STDCALL LoadImageU(const char*,IMpBitmap** p) override {*p=nullptr;return -1;}
 int32_t MP_STDCALL CreateStrokeStyle(const MP1_STROKE_STYLE_PROPERTIES*,float*,int32_t,IMpStrokeStyle** p) override {*p=nullptr;return -1;}
};
struct FakeContext final : IMpDeviceContext {
 int refs=0; FakeFactory factory; bool noFactory=false; int failBrush=-1, brushCalls=0, fills=0, lines=0, texts=0, clips=0, visible=0;
 std::vector<std::unique_ptr<FakeBrush>> brushes;
 MP1_MATRIX_3X2 transform=GmpiDrawing::Matrix3x2::Identity();
 UNKNOWN_METHODS // deliberately rejects all QI requests; typed OnRender must still work
 void MP_STDCALL GetFactory(GmpiDrawing_API::IMpFactory** p) override {*p=nullptr;if(!noFactory){*p=&factory;factory.addRef();}}
 int32_t MP_STDCALL CreateSolidColorBrush(const MP1_COLOR* c,IMpSolidColorBrush** p) override {
 *p=nullptr;if(brushCalls++==failBrush)return gmpi::MP_FAIL;
 auto b=std::make_unique<FakeBrush>();b->color=*c;b->addRef();*p=b.get();brushes.push_back(std::move(b));return 0;}
 void record(const IMpBrush* b){assert(b);auto c=static_cast<const FakeBrush*>(b)->color;assert(std::isfinite(c.a));if(c.a>0)++visible;}
 void MP_STDCALL DrawLine(MP1_POINT,MP1_POINT,const IMpBrush* b,float,const IMpStrokeStyle*) override {record(b);++lines;}
 void MP_STDCALL DrawRectangle(const MP1_RECT*,const IMpBrush* b,float,const IMpStrokeStyle*) override {record(b);++lines;}
 void MP_STDCALL FillRectangle(const MP1_RECT*,const IMpBrush* b) override {record(b);++fills;}
 void MP_STDCALL DrawRoundedRectangle(const MP1_ROUNDED_RECT*,const IMpBrush* b,float,const IMpStrokeStyle*) override {record(b);++lines;}
 void MP_STDCALL FillRoundedRectangle(const MP1_ROUNDED_RECT*,const IMpBrush* b) override {record(b);++fills;}
 void MP_STDCALL DrawEllipse(const MP1_ELLIPSE*,const IMpBrush*,float,const IMpStrokeStyle*) override {}
 void MP_STDCALL FillEllipse(const MP1_ELLIPSE*,const IMpBrush*) override {}
 void MP_STDCALL DrawGeometry(const IMpPathGeometry*,const IMpBrush*,float,const IMpStrokeStyle*) override {}
 void MP_STDCALL FillGeometry(const IMpPathGeometry*,const IMpBrush*,const IMpBrush*) override {}
 void MP_STDCALL DrawBitmap(const IMpBitmap*,const MP1_RECT*,float,int32_t,const MP1_RECT*) override {}
 void MP_STDCALL DrawTextU(const char*,int32_t n,const IMpTextFormat* f,const MP1_RECT*,const IMpBrush* b,int32_t) override {assert(f);record(b);if(n>0)++texts;}
 void MP_STDCALL SetTransform(const MP1_MATRIX_3X2* p) override {transform=*p;}
 void MP_STDCALL GetTransform(MP1_MATRIX_3X2* p) override {*p=transform;}
 void MP_STDCALL PushAxisAlignedClip(const MP1_RECT*) override {++clips;}
 void MP_STDCALL PopAxisAlignedClip() override {assert(clips>0);--clips;}
 void MP_STDCALL GetAxisAlignedClip(MP1_RECT* p) override {*p={0,0,800,400};}
 void MP_STDCALL Clear(const MP1_COLOR*) override {}
 void MP_STDCALL BeginDraw() override {}
 int32_t MP_STDCALL EndDraw() override {return 0;}
 int32_t MP_STDCALL CreateBitmapBrush(const IMpBitmap*,const MP1_BITMAP_BRUSH_PROPERTIES*,const MP1_BRUSH_PROPERTIES*,IMpBitmapBrush** p) override {*p=nullptr;return -1;}
 int32_t MP_STDCALL CreateGradientStopCollection(const MP1_GRADIENT_STOP*,uint32_t,IMpGradientStopCollection** p) override {*p=nullptr;return -1;}
 int32_t MP_STDCALL CreateLinearGradientBrush(const MP1_LINEAR_GRADIENT_BRUSH_PROPERTIES*,const MP1_BRUSH_PROPERTIES*,const IMpGradientStopCollection*,IMpLinearGradientBrush** p) override {*p=nullptr;return -1;}
 int32_t MP_STDCALL CreateRadialGradientBrush(const MP1_RADIAL_GRADIENT_BRUSH_PROPERTIES*,const MP1_BRUSH_PROPERTIES*,const IMpGradientStopCollection*,IMpRadialGradientBrush** p) override {*p=nullptr;return -1;}
 int32_t MP_STDCALL CreateCompatibleRenderTarget(const MP1_SIZE*,IMpBitmapRenderTarget** p) override {*p=nullptr;return -1;}
 void check(){assert(refs==0&&factory.refs==0&&factory.font.refs==0&&clips==0);for(auto& b:brushes)assert(b->refs==0);}
};
#undef UNKNOWN_METHODS
