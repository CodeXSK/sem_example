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
 auto horizontal=layout(500,100,false,28,0,28,100,1,0,true,7,0);assert(horizontal.rows==1&&horizontal.index(0,1)==1);
 auto vertical=layout(200,280,false,28,0,28,100,0,1,false,7,0);assert(vertical.cols==1&&vertical.index(1,0)==1);
 std::mt19937 rng(31);
 for(int j=0;j<10000;++j){int count=rng()%1000, off=int(rng()%2000)-500;float w=float(rng()%3000),h=float(rng()%1800);bool hor=rng()%2;auto l=layout(w,h,rng()%2,28,0,float(rng()%150),float(rng()%300),rng()%30,rng()%30,hor,count,off);assert(l.offset>=0&&l.offset<=l.limit);if(l.rows&&l.cols){std::set<int> seen;for(int r=0;r<l.rows;++r)for(int c=0;c<l.cols;++c){int i=l.index(r,c);if(i>=0){assert(i<count&&seen.insert(i).second);assert(l.hit(l.body.x+(c+.5f)*l.col,l.body.y+(r+.5f)*l.row)==i);}}if(l.limit){assert(l.thumb>0&&l.thumbPos>=0);assert(l.drag(std::numeric_limits<float>::quiet_NaN(),0)==l.offset);}}}
 for(int j=0;j<3000;++j){std::wstring s;const std::wstring chars=L"<>=,0123456789ABC /-";for(unsigned i=0,n=rng()%250;i<n;++i)s+=chars[rng()%chars.size()];auto e=parse(s);assert(e.size()<=65536);}
 assert(!layout(std::numeric_limits<float>::infinity(),100,true,28,0,28,180,0,0,true,100,0).rows);
}
