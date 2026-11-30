#include "../DropdownModel.h"
#include <cassert>
#include <limits>
#include <random>
#include <set>
using namespace dropdown;
int main(){
 auto v=parse(L"LowPass=10,HighPass=20,BPass,Notch=-4,Peak,Low Shelf,High Shelf");assert(v.size()==7&&v[2].id==21&&v[4].id==-3);
 assert(parse(L"").empty());assert(parse(L"A=2147483647,B").empty());assert(parse(L"range -2147483648,2147483647").empty());
 v=parse(L"A=1,B=1,>>>>Filters,----,C=9,<<<<,||||");assert(v.size()==5&&!v[0].selectable()&&!v[1].selectable()&&!v[2].selectable()&&!v[3].selectable()&&v[4].selectable());
 assert(presetUtf8(L"\u0391\u03b2\U0001f600")=="\xce\x91\xce\xb2\xf0\x9f\x98\x80");assert(presetDisplayLabel(L"LowPass \U0001f525")==L"LowPass");
 for(bool horiz:{false,true}){
  auto l=layout(600,280,true,28,150,28,140,0,0,horiz,127,0);assert(l.rows>0&&l.cols>0&&l.limit>0);assert(l.header.w==150&&l.panel.y==30);
  assert(l.index(0,0)==0);assert(l.hit(l.body.x+1,l.body.y+1)==0);
  assert(l.drag((horiz?l.track.w:l.track.h),0)==l.limit);
  auto last=layout(600,280,true,28,150,28,140,0,0,horiz,127,l.reveal(126));bool found=false;for(int r=0;r<last.rows;r++)for(int c=0;c<last.cols;c++)found|=last.index(r,c)==126;assert(found);
 }
 for(bool horiz:{false,true}){
  auto up=layout(600,280,true,28,150,28,140,0,0,horiz,127,0,1);
  assert(up.header.y==252&&up.header.h==28&&up.panel.y==0&&up.panel.h==250);
  assert(up.body.y==6&&up.rows>0&&up.cols>0&&up.limit>0);
  assert(up.track.y+up.track.h<=up.panel.h);
  assert(up.hit(up.body.x+1,up.body.y+1)==0);
  assert(up.hit(10,260)==-1&&up.hit(10,251)==-1);
  assert(up.drag(horiz?up.track.w:up.track.h,0)==up.limit);
  auto last=layout(600,280,true,28,150,28,140,0,0,horiz,127,up.reveal(126),1);
  bool found=false;for(int r=0;r<last.rows;r++)for(int c=0;c<last.cols;c++)found|=last.index(r,c)==126;assert(found);
 }
 for(int dir:{2,3})for(bool horiz:{false,true}){
  auto side=layout(600,280,true,28,150,28,140,0,0,horiz,127,0,dir);
  assert(side.header.x==(dir==2?450:0)&&side.header.y==0&&side.header.w==150);
  assert(side.panel.x==(dir==2?0:152)&&side.panel.w==448&&side.panel.h==280);
  assert(side.body.x==side.panel.x+6&&side.limit>0);
  assert(side.hit(side.body.x+1,side.body.y+1)==0);
  assert(side.hit(side.header.x+5,side.header.y+5)==-1);
  assert(side.drag(horiz?side.track.w:side.track.h,0)==side.limit);
  auto last=layout(600,280,true,28,150,28,140,0,0,horiz,127,side.reveal(126),dir);
  bool found=false;for(int r=0;r<last.rows;r++)for(int c=0;c<last.cols;c++)found|=last.index(r,c)==126;assert(found);
  auto automatic=layout(300,180,true,28,0,28,180,0,0,horiz,7,0,dir);assert(automatic.header.w==150&&automatic.panel.w==148);
  auto noHeader=layout(300,180,false,28,100,28,180,0,0,horiz,7,0,dir);assert(noHeader.panel.x==0&&noHeader.panel.w==300&&noHeader.header.w==0);
  auto tiny=layout(100,180,true,28,100,28,180,0,0,horiz,7,0,dir);assert(tiny.panel.w==0&&tiny.header.w==100);
 }
 auto hiddenHeader=layout(180,180,false,28,0,28,150,0,0,true,7,0,1);assert(hiddenHeader.panel.y==0&&hiddenHeader.panel.h==180&&hiddenHeader.header.h==0);
 auto invalidDirection=layout(180,180,true,28,0,28,150,0,0,true,7,0,-1);assert(invalidDirection.header.y==0&&invalidDirection.panel.y==30);
 auto tinyUp=layout(180,28,true,28,0,28,150,0,0,true,7,0,1);assert(tinyUp.panel.h==0&&tinyUp.header.y==0);
 auto horizontal=layout(500,100,false,28,0,28,100,1,0,true,7,0);assert(horizontal.rows==1&&horizontal.index(0,1)==1);
 auto vertical=layout(200,280,false,28,0,28,100,0,1,false,7,0);assert(vertical.cols==1&&vertical.index(1,0)==1);
 std::mt19937 rng(31);
 for(int j=0;j<10000;++j){int count=rng()%1000, off=int(rng()%2000)-500;float w=float(rng()%3000),h=float(rng()%1800);bool hor=rng()%2;auto l=layout(w,h,rng()%2,28,0,float(rng()%150),float(rng()%300),rng()%30,rng()%30,hor,count,off,j%4);assert(l.offset>=0&&l.offset<=l.limit);if(l.rows&&l.cols){assert(l.body.y>=l.panel.y&&l.body.y+l.body.h<=l.panel.y+l.panel.h+.01f);assert(l.body.x>=l.panel.x&&l.body.x+l.body.w<=l.panel.x+l.panel.w+.01f);if(l.header.h>0)assert(l.panel.y>=l.header.y+l.header.h||l.panel.y+l.panel.h<=l.header.y||l.panel.x>=l.header.x+l.header.w||l.panel.x+l.panel.w<=l.header.x);if(l.limit){assert(l.track.y>=l.panel.y&&l.track.y+l.track.h<=l.panel.y+l.panel.h+.01f);assert(l.track.x>=l.panel.x&&l.track.x+l.track.w<=l.panel.x+l.panel.w+.01f);}std::set<int> seen;for(int r=0;r<l.rows;++r)for(int c=0;c<l.cols;++c){int i=l.index(r,c);if(i>=0){assert(i<count&&seen.insert(i).second);assert(l.hit(l.body.x+(c+.5f)*l.col,l.body.y+(r+.5f)*l.row)==i);}}if(l.limit){assert(l.thumb>0&&l.thumbPos>=0);assert(l.drag(std::numeric_limits<float>::quiet_NaN(),0)==l.offset);}}}
 for(int j=0;j<3000;++j){std::wstring s;const std::wstring chars=L"<>=,0123456789ABC /-";for(unsigned i=0,n=rng()%250;i<n;++i)s+=chars[rng()%chars.size()];auto e=parse(s);assert(e.size()<=65536);}
 assert(!layout(std::numeric_limits<float>::infinity(),100,true,28,0,28,180,0,0,true,100,0).rows);
}
