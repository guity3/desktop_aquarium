// Desktop Aquarium - all artwork, drawn from shapes once and cached as small pictures.
#pragma once
#include <windows.h>
#include <d2d1.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <functional>
#include <unordered_map>
#include "game.h"
using namespace D2D1;
typedef D2D1_POINT_2F P2; typedef D2D1_MATRIX_3X2_F Mx;
template<class T> void rel(T*&p){ if(p){p->Release();p=nullptr;} }
inline D2D1_COLOR_F C(uint32_t h,float a=1){ return ColorF(h,a); }
inline uint32_t mixc(uint32_t a,uint32_t b,float t){ uint32_t r=0; for(int s=0;s<24;s+=8){ float x=(a>>s)&255,y=(b>>s)&255; r|=(uint32_t)(x+(y-x)*t)<<s; } return r; }

extern ID2D1Factory* gFac;
struct Cv { // thin drawing helper
  ID2D1RenderTarget* rt; ID2D1SolidColorBrush* b=nullptr; ID2D1StrokeStyle* round=nullptr;
  Cv(ID2D1RenderTarget*r):rt(r){ rt->CreateSolidColorBrush(C(0),&b); gFac->CreateStrokeStyle(StrokeStyleProperties(D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_CAP_STYLE_ROUND,D2D1_LINE_JOIN_ROUND),nullptr,0,&round); }
  ~Cv(){ rel(b); rel(round); } Cv(const Cv&)=delete;
  ID2D1Brush* c(uint32_t h,float a=1){ b->SetColor(C(h,a)); return b; }
  static ID2D1PathGeometry* geo(const char*s){ ID2D1PathGeometry*g=nullptr; ID2D1GeometrySink*k=nullptr; gFac->CreatePathGeometry(&g); g->Open(&k); bool open=false; P2 cur{};
    auto n=[&]{ return strtof(s,(char**)&s); };
    while(*s){ if(*s==' '){s++;continue;} char m=*s++;
      if(m=='M'){ if(open)k->EndFigure(D2D1_FIGURE_END_OPEN); cur.x=n();cur.y=n(); k->BeginFigure(cur,D2D1_FIGURE_BEGIN_FILLED); open=true; }
      else if(m=='L'){ cur.x=n();cur.y=n(); k->AddLine(cur); }
      else if(m=='C'){ D2D1_BEZIER_SEGMENT z; z.point1.x=n();z.point1.y=n();z.point2.x=n();z.point2.y=n();z.point3.x=n();z.point3.y=n(); k->AddBezier(z); cur=z.point3; }
      else if(m=='Q'){ P2 q; q.x=n();q.y=n(); P2 e; e.x=n();e.y=n(); D2D1_BEZIER_SEGMENT z={{cur.x+(q.x-cur.x)*2/3,cur.y+(q.y-cur.y)*2/3},{e.x+(q.x-e.x)*2/3,e.y+(q.y-e.y)*2/3},e}; k->AddBezier(z); cur=e; }
      else if(m=='Z'){ k->EndFigure(D2D1_FIGURE_END_CLOSED); open=false; } }
    if(open)k->EndFigure(D2D1_FIGURE_END_OPEN); k->Close(); k->Release(); return g; }
  void fill(const char*p,uint32_t h,float a=1){ auto g=geo(p); rt->FillGeometry(g,c(h,a)); g->Release(); }
  void line(const char*p,uint32_t h,float w,float a=1){ auto g=geo(p); rt->DrawGeometry(g,c(h,a),w,round); g->Release(); }
  void shape(const char*p,uint32_t f,uint32_t o,float w){ auto g=geo(p); rt->FillGeometry(g,c(f)); rt->DrawGeometry(g,c(o),w,round); g->Release(); }
  void ell(float x,float y,float rx,float ry,uint32_t h,float a=1){ rt->FillEllipse(Ellipse({x,y},rx,ry),c(h,a)); }
  void ring(float x,float y,float rx,float ry,uint32_t h,float w,float a=1){ rt->DrawEllipse(Ellipse({x,y},rx,ry),c(h,a),w); }
  void seg(float x,float y,float X,float Y,uint32_t h,float w,float a=1){ rt->DrawLine({x,y},{X,Y},c(h,a),w,round); }
  void rr(float x,float y,float w,float h,float r,uint32_t f,float a=1){ rt->FillRoundedRectangle(RoundedRect(RectF(x,y,x+w,y+h),r,r),c(f,a)); }
  void rl(float x,float y,float w,float h,float r,uint32_t f,float sw,float a=1){ rt->DrawRoundedRectangle(RoundedRect(RectF(x,y,x+w,y+h),r,r),c(f,a),sw); }
  void grad(D2D1_RECT_F r,P2 p,P2 q,uint32_t a,float aa,uint32_t bb,float ba){ if(aa<1||ba<1){ bool hz=std::fabs(q.x-p.x)>.5f; float A=hz?r.left:r.top,B=hz?r.right:r.bottom,P=hz?p.x:p.y,Q=hz?q.x:q.y; for(float v=std::floor(A);v<B;v+=2){ float k=std::clamp((v+1-P)/(Q-P),0.f,1.f),e=std::min(v+2,B); rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED); rt->FillRectangle(hz?RectF(v,r.top,e,r.bottom):RectF(r.left,v,r.right,e),c(mixc(a,bb,k),aa+(ba-aa)*k)); } rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE); return; } D2D1_GRADIENT_STOP s[2]={{0,C(a,aa)},{1,C(bb,ba)}}; ID2D1GradientStopCollection*g=nullptr; ID2D1LinearGradientBrush*l=nullptr;
    rt->CreateGradientStopCollection(s,2,D2D1_GAMMA_2_2,D2D1_EXTEND_MODE_CLAMP,&g); rt->CreateLinearGradientBrush(LinearGradientBrushProperties(p,q),g,&l); if(l)rt->FillRectangle(r,l); rel(l);rel(g); }
  void glow(float x,float y,float rx,float ry,uint32_t h,float a){ const int N=rx>300?60:28; float acc=0; for(int i=0;i<N;i++){ float k=1-(i+.5f)/N, w=(1-k)*(1-k)*a, d=(w-acc)/std::max(.01f,1-acc); acc=w; ell(x,y,rx*k,ry*k,h,d); } }
  // paint something, clipped to the inside of a shape, then outline the shape
  void clipped(const char*p,uint32_t o,float w,const std::function<void(Cv&)>&f){ const float W=280,H=240,S=2; ID2D1BitmapRenderTarget*t=nullptr; D2D1_PIXEL_FORMAT pf=PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED); D2D1_SIZE_F sz={W,H}; D2D1_SIZE_U ps={(UINT)(W*S),(UINT)(H*S)};
    if(FAILED(rt->CreateCompatibleRenderTarget(&sz,&ps,&pf,D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_NONE,&t)))return; t->SetDpi(96,96); t->BeginDraw(); t->Clear(C(0,0)); t->SetTransform(Mx(Matrix3x2F::Translation(W/2,H/2)*Matrix3x2F::Scale(S,S))); { Cv q(t); f(q); } t->EndDraw();
    ID2D1Bitmap*bm=nullptr; t->GetBitmap(&bm); ID2D1BitmapBrush*bb=nullptr; float ds=96/96.f; (void)ds; D2D1_SIZE_F bs=bm->GetSize(); rt->CreateBitmapBrush(bm,BitmapBrushProperties(D2D1_EXTEND_MODE_CLAMP,D2D1_EXTEND_MODE_CLAMP,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR),BrushProperties(1,Mx(Matrix3x2F::Scale(W/bs.width,H/bs.height)*Matrix3x2F::Translation(-W/2,-H/2))),&bb);
    auto g=geo(p); if(bb)rt->FillGeometry(g,bb); rt->DrawGeometry(g,c(o),w,round); g->Release(); rel(bb);rel(bm);rel(t); }
};

enum Part { TAIL, BODY, FIN };
struct Rig { P2 tail, fin, eye; float eyeR; uint32_t core; };
static const Rig RIG[NSPEC]={
 {{-38,0},{6,10},{42,-8},10,0x66d9c4}, {{-52,0},{8,14},{48,-10},12,0xffd04a}, {{-54,0},{8,10},{52,-7},11,0xa9c3dd}, {{-60,0},{4,12},{54,-8},11,0xff8a24},
 {{-46,0},{6,14},{44,-6},10,0xfff0c2}, {{-66,0},{10,12},{58,-10},11,0x2f6bff}, {{-66,2},{4,16},{42,-18},16,0xa8d86a}, {{-58,2},{8,20},{44,-14},10,0x6b8794},
 {{-84,0},{52,12},{80,-7},5.5f,0x7f9a72}, {{-80,-2},{50,10},{74,-5},5,0x8d8a86} };
// The part of the fish that shows its version. Metallic colours get a shine.
struct Accent { uint32_t c; bool metal; const char* name; };
inline Accent accent(int sp,int v){ static const Accent A[3][3]={ {{0xff8a24,false,"Orange"},{0xe8323c,false,"Red"},{0x1fae5b,true,"Metallic Green"}}, {{0xc8743c,true,"Copper"},{0xc3ced8,true,"Silver"},{0xf2b92c,true,"Gold"}}, {{0xfafcff,false,"White"},{0x23262e,false,"Black"},{0x2f6fe0,true,"Metallic Blue"}} }; return A[sp<=ANGEL?0:sp<=PIRANHA?1:2][v]; }
inline void sheen(Cv&q,Accent a,float x0,float x1){ q.rt->FillRectangle(RectF(-140,-120,140,120),q.c(a.c)); if(!a.metal)return; for(float x=x0;x<x1;x+=34){ q.seg(x,-120,x-46,120,mixc(a.c,0x0c1626,.55f),9,.45f); q.seg(x+12,-120,x-34,120,0xffffff,8,.62f); q.seg(x+20,-120,x-26,120,0xffffff,3,.35f); } }

inline void eye(Cv&c,float x,float y,float r,float look=.22f){ c.ell(x,y,r+2.4f,r+2.4f,0x1d2b3f); c.ell(x,y,r,r,0xffffff); c.ell(x+r*look,y+r*.05f,r*.66f,r*.68f,0x16202f); c.ell(x+r*.5f,y-r*.32f,r*.25f,r*.25f,0xffffff); }
inline void sadEye(Cv&c,float x,float y,float r,uint32_t lid){ uint32_t o=mixc(lid,0x14233a,.72f); float R=r*1.12f; c.ell(x,y,R+2.4f,R+2.4f,0x1d2b3f); c.ell(x,y,R,R,0xffffff); c.ell(x+r*.08f,y+r*.2f,r*.8f,r*.8f,0x16202f); c.ell(x+r*.38f,y-r*.16f,r*.32f,r*.32f,0xffffff); c.ell(x-r*.22f,y+r*.48f,r*.2f,r*.2f,0xffffff,.9f); c.ell(x+r*.1f,y+r*.86f,r*.5f,r*.16f,0x9fe4ff,.9f); // big watery eye
  char p[200]; snprintf(p,200,"M %.1f %.1f C %.1f %.1f %.1f %.1f %.1f %.1f Z",x-R-1.6f,y-r*.1f,x-r*1.15f,y-r*1.2f,x-r*.2f,y-r*1.5f,x+r*.5f,y-r*1.16f); c.fill(p,lid); c.seg(x-R-1.4f,y-r*.1f,x+r*.5f,y-r*1.1f,o,2.4f); // outer corner droops
  c.seg(x-r*1.15f,y-r*1.25f,x+r*.35f,y-r*2.15f,o,r*.34f); // worried brow, raised towards the front
  c.fill((snprintf(p,200,"M %.1f %.1f C %.1f %.1f %.1f %.1f %.1f %.1f C %.1f %.1f %.1f %.1f %.1f %.1f Z",x-r*.1f,y+r*1.25f,x+r*.5f,y+r*2.f,x+r*.4f,y+r*2.7f,x-r*.1f,y+r*2.7f,x-r*.6f,y+r*2.7f,x-r*.7f,y+r*2.f,x-r*.1f,y+r*1.25f),p),0x6fd0ff); c.ell(x-r*.28f,y+r*2.2f,r*.12f,r*.2f,0xffffff,.9f); }
inline void goldEye(Cv&c,float x,float y,float r,bool sad){ float R=sad?r*1.12f:r; c.glow(x,y,r*2.6f,r*2.6f,0xffe27a,.55f); c.ell(x,y,R+2.4f,R+2.4f,0x5a3a08); c.ell(x,y,R,R,0xffc51f); c.ell(x-r*.15f,y-r*.3f,r*.62f,r*.45f,0xfff0a8,.8f); c.ell(x+r*.2f,y+(sad?r*.2f:r*.05f),r*.44f,r*.5f,0x2a1804); c.ell(x+r*.42f,y-r*.3f,r*.22f,r*.22f,0xffffff);
  float q=r*.62f,X=x+r*1.15f,Y=y-r*1.05f; char p[200]; snprintf(p,200,"M %.1f %.1f L %.1f %.1f L %.1f %.1f L %.1f %.1f L %.1f %.1f L %.1f %.1f L %.1f %.1f L %.1f %.1f Z",X,Y-q,X+q*.22f,Y-q*.22f,X+q,Y,X+q*.22f,Y+q*.22f,X,Y+q,X-q*.22f,Y+q*.22f,X-q,Y,X-q*.22f,Y-q*.22f); c.fill(p,0xfff6c4); }
// worn on the head: base at (0,0), drawn upwards
inline void drawHorns(Cv&c){ for(int k=0;k<2;k++) c.clipped(k?"M 4 2 C 2 -10 6 -24 20 -33 C 19 -22 21 -12 18 3 C 14 6 8 6 4 2 Z":"M -18 3 C -24 -8 -26 -22 -17 -34 C -14 -24 -7 -13 -4 2 C -8 6 -14 6 -18 3 Z",0x4a0d14,3.4f,[&](Cv&q){ q.ell(0,0,60,60,0xd8202c); q.seg(k?9.f:-17.f,2,k?15.f:-18.f,-28,0xff7a70,4,.75f); q.seg(k?4.f:-22.f,-6,k?22.f:0.f,-9,0x7d0e18,2,.6f); q.seg(k?5.f:-22.f,-14,k?22.f:-4.f,-17,0x7d0e18,2,.6f); }); }
inline void drawMaidHat(Cv&c){ for(int i=0;i<7;i++){ float a=-1.15f+i*.383f; float x=std::sin(a)*29,y=-std::cos(a)*22+8; c.ell(x,y,9.4f,9.4f,0x3a4256); } for(int i=0;i<7;i++){ float a=-1.15f+i*.383f; float x=std::sin(a)*29,y=-std::cos(a)*22+8; c.ell(x,y,7.2f,7.2f,0xffffff); c.ell(x+1,y+2.4f,4.4f,3.4f,0xdfe6f2); }
  c.line("M -27 5 C -18 -14 18 -14 27 5",0x3a4256,14); c.line("M -27 5 C -18 -14 18 -14 27 5",0xffffff,9.4f); c.line("M -25 5 C -16 -11 16 -11 25 5",0x23262e,3); // white frills with a black ribbon
  c.shape("M 25 3 L 38 -5 L 38 11 Z",0x23262e,0x0c0e14,2); c.shape("M 25 3 L 34 14 L 24 18 Z",0x23262e,0x0c0e14,2); c.ell(25,4,4,4,0x3a4256); }
inline void drawHalo(Cv&c){ c.glow(0,0,46,26,0xffef9a,.75f); c.ring(0,0,27,9.5f,0x9a6a08,9.5f); c.ring(0,0,27,9.5f,0xffd23c,6.4f); c.ring(0,-.8f,27,9.5f,0xfff6c2,2.2f); }
struct Hat { P2 at; float tilt, scale; }; static const Hat HEAD[NSPEC]={ {{37,-25},10,.8f},{{38,-39},16,1},{{42,-26},12,.85f},{{42,-34},16,.95f},{{28,-46},28,.9f},{{44,-38},16,1},{{16,-66},12,1.15f},{{42,-46},22,1.05f},{{66,-26},8,.72f},{{62,-20},9,.62f} };
inline void teeth(Cv&c,float x0,float y0,float x1,float y1,int n,float h){ for(int i=0;i<n;i++){ float a=(i+.05f)/n,b=(i+.95f)/n,m=(a+b)/2; char p[140]; snprintf(p,140,"M %.1f %.1f L %.1f %.1f L %.1f %.1f Z",x0+(x1-x0)*a,y0+(y1-y0)*a,x0+(x1-x0)*m,y0+(y1-y0)*m+h,x0+(x1-x0)*b,y0+(y1-y0)*b); c.fill(p,0xfffdf0); } }

inline void drawPart(Cv&c,int sp,int v,int part,bool sad=false,bool gold=false){
  uint32_t m=RIG[sp].core, o=mixc(m,0x14233a,.72f), lt=mixc(m,0xffffff,.55f), dk=mixc(m,0x14233a,.22f); Accent A=accent(sp,v); uint32_t ao=sp>=ARAPAIMA&&v==1?0x0c0e14:mixc(A.c,0x14233a,.68f); const float w=4.6f;
  auto fin=[&](const char*p,float sw=4.6f){ c.clipped(p,ao,sw,[&](Cv&q){ sheen(q,A,-130,150); }); }; // a fin in the version colour
  auto cheek=[&](float x,float y){ if(!sad)c.ell(x,y,8,5,0xff5d7a,.38f); }; auto mouth=[&](float x,float y,float s){ char p[90]; if(sad)snprintf(p,90,"M %.1f %.1f Q %.1f %.1f %.1f %.1f",x-4*s,y+7*s,x+3*s,y-5*s,x+9*s,y+4*s); else snprintf(p,90,"M %.1f %.1f Q %.1f %.1f %.1f %.1f",x,y,x+5*s,y+5*s,x+10*s,y-.5f*s); c.line(p,o,3.4f); };
  switch(sp){
  case GUPPY:
    if(part==TAIL){ fin("M -34 0 C -52 -20 -80 -46 -100 -40 C -96 -26 -106 -16 -102 -4 C -108 8 -98 22 -102 38 C -80 46 -52 20 -34 0 Z"); for(auto p:{P2{-76,-20},P2{-88,-2},P2{-76,16},P2{-62,0}}) c.ell(p.x,p.y,5,5,0xffffff,.75f); }
    if(part==BODY){ fin("M 14 -22 C 4 -46 -20 -48 -30 -40 C -24 -30 -26 -20 -22 -12 Z"); c.clipped("M 70 2 C 64 -20 34 -30 6 -26 C -18 -22 -34 -10 -44 0 C -34 12 -16 24 8 27 C 36 30 64 22 70 2 Z",o,w,[&](Cv&q){ q.ell(0,0,130,110,m); q.ell(16,26,66,20,lt); q.ell(-34,0,24,30,A.c,.55f); q.ell(20,-26,40,9,0xffffff,.28f); }); cheek(46,9); mouth(55,9,.9f); }
    if(part==FIN) fin("M 10 6 C -4 8 -16 16 -18 26 C -4 28 10 22 14 10 Z",4); break;
  case GOLDFISH:
    if(part==TAIL) fin("M -48 0 C -66 -30 -92 -54 -116 -44 C -112 -28 -98 -14 -92 -2 C -100 12 -114 26 -114 46 C -90 54 -64 28 -48 0 Z");
    if(part==BODY){ fin("M 34 -38 C 20 -72 -20 -70 -36 -52 C -28 -44 -30 -34 -30 -22 Z"); fin("M -10 34 C -16 50 -30 58 -40 54 C -38 44 -36 34 -30 24 Z"); c.clipped("M 78 4 C 72 -36 30 -48 -6 -42 C -36 -36 -52 -14 -60 0 C -50 18 -34 38 -4 43 C 34 48 74 36 78 4 Z",o,w,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(22,40,72,28,lt); for(int i=0;i<4;i++)for(int j=0;j<3;j++) q.ring(-34+i*17+(j%2)*8.f,-16+j*14.f,9,8,dk,2.4f,.55f); q.ell(30,-36,40,10,0xffffff,.35f); }); cheek(56,12); mouth(62,13,1.1f); }
    if(part==FIN) fin("M 12 10 C -4 12 -22 22 -26 38 C -8 42 12 32 18 16 Z",4); break;
  case TETRA:
    if(part==TAIL) fin("M -50 0 C -64 -16 -84 -38 -106 -38 C -100 -20 -90 -8 -86 0 C -90 8 -100 20 -106 38 C -84 38 -64 16 -50 0 Z");
    if(part==BODY){ fin("M 22 -26 C 14 -50 -6 -56 -18 -50 C -14 -40 -14 -32 -14 -22 Z"); fin("M -6 24 C -14 40 -34 44 -44 38 C -42 28 -42 20 -42 10 Z"); c.clipped("M 84 4 C 74 -20 40 -33 4 -29 C -24 -25 -44 -11 -58 0 C -44 12 -22 26 6 29 C 42 31 74 23 84 4 Z",o,w,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(20,30,80,18,0xf4f9ff); { auto g=Cv::geo("M -70 2 C -40 -2 -10 2 22 6 C 16 30 -20 34 -70 20 Z"); ID2D1BitmapBrush*n=nullptr;(void)n; q.rt->FillGeometry(g,q.c(A.c)); g->Release(); if(A.metal){ q.line("M -56 10 C -30 5 -4 8 14 12",0xffffff,4,.65f); q.line("M -50 18 C -30 14 -8 18 6 20",mixc(A.c,0x0c1626,.5f),3,.5f); } } q.line("M 66 -10 C 30 -16 -10 -13 -66 -1",0x18c8ff,9); q.line("M 60 -12 C 30 -17 -10 -15 -50 -5",0xc9f7ff,2.8f); }); cheek(62,9); mouth(66,9,1); }
    if(part==FIN) fin("M 14 8 C 0 8 -14 16 -16 28 C -2 32 14 24 18 13 Z",4); break;
  case CLOWN:
    if(part==TAIL) c.clipped("M -54 0 C -66 -20 -86 -32 -100 -26 C -106 -10 -106 10 -100 26 C -86 32 -66 20 -54 0 Z",o,w,[&](Cv&q){ q.ell(-70,0,60,60,0x26201f); auto g=Cv::geo("M -50 -40 L -94 -40 C -98 -10 -98 10 -94 40 L -50 40 Z"); q.rt->PushAxisAlignedClip(RectF(-95,-60,-40,60),D2D1_ANTIALIAS_MODE_PER_PRIMITIVE); sheen(q,A,-130,60); q.rt->PopAxisAlignedClip(); g->Release(); });
    if(part==BODY){ fin("M 40 -34 C 26 -54 4 -52 -6 -42 C -18 -54 -36 -44 -44 -26 L -30 -16 Z"); fin("M -8 34 C -14 50 -30 52 -38 44 L -30 24 Z");
      c.clipped("M 80 4 C 74 -30 38 -42 4 -38 C -30 -34 -52 -14 -68 0 C -52 16 -30 34 4 38 C 40 42 76 32 80 4 Z",o,w,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(20,-34,60,10,0xffffff,.3f); for(auto z:{P2{30,13},P2{-14,15},P2{-56,8}}){ q.seg(z.x,-60,z.x+4,60,0x2a2320,z.y+9); q.seg(z.x,-60,z.x+4,60,0xffffff,z.y); } }); cheek(60,11); mouth(64,13,1.1f); }
    if(part==FIN) fin("M 10 8 C -6 8 -22 18 -24 34 C -6 38 12 28 16 14 Z",4.2f); break;
  case ANGEL:
    if(part==TAIL) fin("M -42 0 C -58 -20 -76 -36 -92 -34 C -88 -20 -86 -8 -86 0 C -86 8 -88 20 -92 34 C -76 36 -58 20 -42 0 Z");
    if(part==BODY){ fin("M 30 -40 C 10 -70 -40 -96 -74 -96 C -60 -76 -40 -50 -30 -20 Z"); fin("M 30 40 C 10 70 -40 96 -74 96 C -60 76 -40 50 -30 20 Z"); c.clipped("M 70 2 C 56 -26 36 -56 8 -56 C -18 -54 -36 -20 -50 0 C -36 20 -18 54 8 57 C 36 58 60 26 70 2 Z",o,w,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(30,20,40,40,0xffffff,.5f); for(float x:{32.f,2.f,-28.f}) q.seg(x+5,-70,x-2,70,0x2e3a50,9,.88f); }); cheek(50,10); mouth(56,9,.9f); c.line("M 12 50 Q 20 78 6 104",ao,4); }
    if(part==FIN) fin("M 10 10 C -2 12 -14 20 -16 32 C -2 34 10 28 14 16 Z",3.8f); break;
  case TANG:
    if(part==TAIL) fin("M -60 0 C -74 -22 -94 -44 -110 -42 C -102 -22 -98 -10 -98 0 C -98 10 -102 22 -110 42 C -94 44 -74 22 -60 0 Z");
    if(part==BODY){ fin("M 50 -36 C 30 -62 -30 -58 -54 -30 L -44 -8 Z"); fin("M 30 38 C 10 60 -34 54 -54 28 L -44 8 Z"); c.clipped("M 84 6 C 78 -28 42 -46 4 -44 C -30 -42 -54 -18 -72 0 C -54 18 -30 42 4 45 C 42 47 78 34 84 6 Z",o,w,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(30,40,70,16,lt,.5f); auto g=Cv::geo("M 44 -20 C 10 -44 -40 -30 -80 -2 L -80 6 C -50 4 -34 20 -4 18 C 14 16 14 0 -2 -2 C 8 -14 26 -14 44 -20 Z"); q.rt->FillGeometry(g,q.c(0x12204a)); g->Release(); q.ell(-16,4,16,7,m); }); cheek(66,8); mouth(70,11,1); }
    if(part==FIN) fin("M 14 8 C 0 8 -16 18 -18 34 C -2 38 16 28 20 14 Z",4); break;
  case PUFFER:
    if(part==TAIL) fin("M -60 2 C -72 -14 -86 -24 -98 -20 C -100 -4 -100 10 -98 24 C -86 28 -72 18 -60 2 Z");
    if(part==BODY){ for(int i=0;i<22;i++){ float a=i*6.2832f/22+.1f; if(std::cos(a)>.86f)continue; float x=std::cos(a),y=std::sin(a); char p[160]; snprintf(p,160,"M %.1f %.1f L %.1f %.1f L %.1f %.1f Z",x*66-y*8,y*62+x*8,x*88,y*83,x*66+y*8,y*62-x*8); c.shape(p,A.metal&&i%2?mixc(A.c,0xffffff,.55f):A.c,ao,3.4f); }
      c.clipped("M 72 2 C 74 -40 40 -68 0 -68 C -42 -68 -72 -38 -72 2 C -72 42 -42 68 0 68 C 40 68 74 42 72 2 Z",o,w,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(14,56,84,48,0xfffaf0); for(auto z:{P2{-34,-38},P2{-6,-52},P2{-50,-10},P2{-20,-22},P2{12,-38},P2{-46,-26}}){ q.ell(z.x,z.y,9,7,mixc(A.c,0x14233a,.25f)); q.ell(z.x-1,z.y-1,7,5.4f,A.c); if(A.metal)q.ell(z.x-3,z.y-2.6f,3,1.8f,0xffffff,.85f); } q.ell(20,-54,30,8,0xffffff,.4f); }); cheek(46,8); if(sad){ c.line("M 56 12 Q 62 4 69 9",o,4); } else { c.ell(68,4,8,7,o); c.ell(68,4,4.5f,4,0xff8f9f); } }
    if(part==FIN) fin("M 6 10 C -10 6 -26 14 -28 26 C -20 38 -2 36 10 24 Z",4); break;
  case PIRANHA:
    if(part==TAIL) fin("M -52 2 C -66 -20 -88 -46 -108 -44 C -100 -24 -94 -8 -92 2 C -94 12 -100 26 -108 46 C -88 48 -66 24 -52 2 Z");
    if(part==BODY){ fin("M 20 -46 C 8 -76 -22 -78 -38 -66 C -34 -52 -36 -40 -40 -22 Z"); fin("M 4 46 C -8 66 -36 64 -52 48 C -50 36 -48 26 -46 14 Z"); c.clipped("M 76 -2 C 76 -24 56 -46 26 -50 C -12 -54 -40 -26 -64 -4 L -64 8 C -40 34 -14 54 20 54 C 52 54 80 42 84 22 C 84 12 78 8 76 -2 Z",o,w,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(26,52,72,34,0xe4483c); q.ell(24,50,56,20,0xff7a5e,.55f); q.ell(6,-44,50,14,mixc(m,0x14233a,.35f),.6f); Rng r; r.s=40; for(int i=0;i<15;i++){ float x=-48+(i%5)*15+r.r(-3,3),y=-24+(i/5)*15+r.r(-3,3); q.ell(x,y,3.2f,2.6f,A.metal?mixc(A.c,0xffffff,.35f):A.c,.95f); } auto g=Cv::geo("M 90 6 C 70 12 50 14 34 12 C 40 28 64 34 92 26 Z"); q.rt->FillGeometry(g,q.c(0x35101c)); g->Release(); });
      teeth(c,38,13,80,8,5,8); teeth(c,42,27,82,24,5,-9); if(!sad)c.seg(34,-29,56,-22,o,4.4f); }
    if(part==FIN) fin("M 14 18 C 0 20 -16 28 -20 42 C -4 46 14 38 20 26 Z",4); break;
  case ARAPAIMA: { const float z=3.4f;
    if(part==TAIL) fin("M -80 -9 C -94 -19 -110 -16 -115 0 C -110 16 -94 19 -80 9 Z",z);
    if(part==BODY){ fin("M -14 -24 C -34 -44 -68 -42 -84 -8 L -70 -6 Z",z); fin("M -14 24 C -34 44 -68 42 -84 8 L -70 6 Z",z); c.clipped("M 105 -7 C 94 -21 62 -28 22 -28 C -20 -28 -58 -20 -88 -8 L -88 8 C -58 18 -20 26 22 27 C 66 27 98 14 105 -7 Z",o,z,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(30,30,90,14,0xe8edd6); for(int i=0;i<11;i++)for(int j=0;j<4;j++){ float x=-80+i*11.5f+(j%2)*5.7f,y=-18+j*11.f; bool ac=x<-18||((i+j)%3==0&&x<20); q.ell(x,y,6.4f,5.6f,mixc(m,0x14233a,.45f),.8f); q.ell(x+1.2f,y-.6f,5,4.4f,ac?A.c:mixc(m,0xffffff,.22f)); if(ac&&A.metal)q.ell(x+.2f,y-2,2.4f,1.3f,0xffffff,.8f); } q.ell(66,-24,40,6,0xffffff,.22f); q.line("M 54 -24 C 46 -8 46 8 56 22",o,3,.75f); }); if(sad)c.line("M 84 8 Q 92 0 100 3",o,3); else c.line("M 104 -6 C 98 3 90 6 82 5",o,3); }
    if(part==FIN) fin("M 58 12 C 46 14 32 22 26 34 C 40 38 58 30 66 18 Z",z); } break;
  case STURGEON: { const float z=3.2f;
    if(part==TAIL) fin("M -76 -4 C -90 -12 -104 -34 -117 -44 C -115 -26 -107 -10 -101 0 C -104 8 -106 16 -105 24 C -94 20 -84 12 -76 4 Z",z);
    if(part==BODY){ fin("M -36 -16 C -42 -36 -58 -42 -66 -40 C -64 -28 -62 -20 -60 -11 Z",z); fin("M -40 13 C -46 26 -58 32 -65 31 C -63 23 -62 16 -60 9 Z",z); for(int i=0;i<4;i++) c.line(("M "+std::to_string(80+i*4)+" 12 Q "+std::to_string(78+i*4)+" 20 "+std::to_string(82+i*4)+" 27").c_str(),o,2.2f);
      c.clipped("M 114 -3 C 100 -8 84 -21 44 -25 C 2 -28 -50 -17 -84 -6 L -84 5 C -50 12 2 21 46 20 C 80 18 102 8 114 -3 Z",o,z,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(30,26,100,16,0xf1ece2); q.ell(40,-24,60,6,mixc(m,0x14233a,.3f),.5f); q.line("M 56 -20 C 50 -8 50 6 58 16",o,2.6f,.75f); });
      auto plate=[&](float x,float y,float s){ char p[160]; snprintf(p,160,"M %.1f %.1f L %.1f %.1f L %.1f %.1f L %.1f %.1f Z",x+s,y+s*.1f,x,y-s*.75f,x-s,y,x,y+s*.6f); c.shape(p,A.c,ao,2.2f); if(A.metal)c.seg(x-s*.35f,y-s*.2f,x+s*.25f,y-s*.32f,0xffffff,1.8f,.85f); else if(v==1)c.seg(x-s*.35f,y-s*.2f,x+s*.2f,y-s*.3f,0xffffff,1.3f,.35f); };
      for(int i=0;i<9;i++){ float x=40-i*12.f; plate(x,-24.5f+std::pow((40-x)/110,1.4f)*13,6.8f); plate(x-2,-3+(40-x)*.02f,5.4f); } if(sad)c.line("M 86 11 Q 91 5 97 6",o,2.6f); else c.line("M 98 6 C 94 9 90 10 86 9",o,2.6f); }
    if(part==FIN) fin("M 54 9 C 42 12 26 26 22 38 C 38 38 56 28 62 14 Z",z); } break;
  }
  if(part==BODY){ float ex=RIG[sp].eye.x,ey=RIG[sp].eye.y,er=RIG[sp].eyeR; if(sad)sadEye(c,ex,ey,er,m); if(gold)goldEye(c,ex,ey,er,sad); else if(!sad)eye(c,ex,ey,er); if(sad&&gold){ uint32_t so=mixc(m,0x14233a,.72f); c.seg(ex-er*1.15f,ey-er*1.25f,ex+er*.35f,ey-er*2.15f,so,er*.34f); } }
}
inline void drawEgg(Cv&c,int sp,int v){ // core colour shell with a band and spots in the version colour
  uint32_t m=RIG[sp].core,o=mixc(m,0x14233a,.7f); Accent A=accent(sp,v); c.clipped("M 0 -58 C 30 -58 46 -14 46 10 C 46 40 26 54 0 54 C -26 54 -46 40 -46 10 C -46 -14 -30 -58 0 -58 Z",o,6,[&](Cv&q){ q.ell(0,0,140,120,mixc(m,0xffffff,.35f)); q.rt->PushAxisAlignedClip(RectF(-80,-6,80,18),D2D1_ANTIALIAS_MODE_PER_PRIMITIVE); sheen(q,A,-60,110); q.rt->PopAxisAlignedClip(); for(auto z:{P2{-16,-32},P2{14,-26},P2{-22,34},P2{6,38},P2{28,30}}){ q.ell(z.x,z.y,7,7.6f,A.c); if(A.metal)q.ell(z.x-2,z.y-2.6f,2.6f,2,0xffffff,.8f); } q.ell(-20,-30,8,14,0xffffff,.6f); }); }

struct Sprite { ID2D1Bitmap*bm=nullptr; float w=0,h=0; };
struct Theme { uint32_t top,bot,far1,far2,sand,sandD; };
static const Theme TH[NTANK]={ {0x63dcf0,0x0f6fa6,0x3aaccf,0x2389b4,0xf7e2ab,0xdcb873}, {0xa5e6b4,0x0f5450,0x5cb596,0x2f8576,0xcfc08a,0xa3935f}, {0x27387f,0x080c26,0x202c68,0x161d4b,0x545a96,0x383c70}, {0x92dccb,0x17506f,0x5bb0ae,0x3a8896,0xe6cf9d,0xbf9f69} };

inline void coral(Cv&c,Rng&r,float x,float y,float a,float len,float w,uint32_t h,int d){ float X=x+std::sin(a)*len,Y=y-std::cos(a)*len; c.seg(x,y,X,Y,h,w); if(d<=0){ c.ell(X,Y,w*.72f,w*.72f,mixc(h,0xffffff,.35f)); return; } int n=d>2?3:2; for(int i=0;i<n;i++) coral(c,r,X,Y,a+(i-(n-1)/2.f)*r.r(.45f,.75f)+r.r(-.12f,.12f),len*r.r(.66f,.84f),w*.76f,h,d-1); }
inline void hills(Cv&c,float W,float H,float base,float amp,uint32_t h,float ph){ ID2D1PathGeometry*g; ID2D1GeometrySink*k; gFac->CreatePathGeometry(&g); g->Open(&k); k->BeginFigure({0,H},D2D1_FIGURE_BEGIN_FILLED); for(float x=0;x<=W+20;x+=20) k->AddLine({x,base-amp*(.5f+.32f*std::sin(x*.0042f+ph)+.18f*std::sin(x*.0113f+ph*2.3f)+.06f*std::sin(x*.031f+ph))}); k->AddLine({W+20,H}); k->EndFigure(D2D1_FIGURE_END_CLOSED); k->Close(); k->Release(); c.rt->FillGeometry(g,c.c(h)); g->Release(); }
inline void rock(Cv&c,float x,float y,float s,uint32_t h){ char p[200]; snprintf(p,200,"M %.0f %.0f C %.0f %.0f %.0f %.0f %.0f %.0f C %.0f %.0f %.0f %.0f %.0f %.0f Z",x-s,y,x-s*.95f,y-s*.7f,x-s*.35f,y-s*.95f,x,y-s*.8f,x+s*.5f,y-s*.9f,x+s*1.05f,y-s*.4f,x+s,y); c.shape(p,h,mixc(h,0x14233a,.5f),4); c.ell(x-s*.3f,y-s*.58f,s*.3f,s*.12f,0xffffff,.16f); c.ell(x+s*.35f,y-s*.25f,s*.2f,s*.09f,0,.10f); }
inline void column(Cv&c,float x,float y,float h,bool broken){ uint32_t s=0xe9dcc0,o=0x5d6a6b; c.rr(x-46,y-22,92,30,5,s); c.rl(x-46,y-22,92,30,5,o,4); char p[260]; if(broken) snprintf(p,260,"M %.0f %.0f L %.0f %.0f L %.0f %.0f L %.0f %.0f L %.0f %.0f L %.0f %.0f Z",x-32,y-22,x-32,y-h,x-10,y-h-24,x+6,y-h+4,x+32,y-h-12,x+32,y-22); else snprintf(p,260,"M %.0f %.0f L %.0f %.0f L %.0f %.0f L %.0f %.0f Z",x-32,y-22,x-28,y-h,x+28,y-h,x+32,y-22); c.shape(p,s,o,4); for(int i=-1;i<2;i++) c.seg(x+i*16.f,y-32,x+i*15.f,y-h+22,0xb9ab8c,5); if(!broken){ c.rr(x-46,y-h-24,92,26,5,s); c.rl(x-46,y-h-24,92,26,5,o,4); } c.ell(x-22,y-h*.45f,12,8,0x6fae84,.8f); c.ell(x-14,y-h*.42f,9,7,0x86c496,.8f); }

// The back of an aquarium: the same place seen from behind, so it is mirrored and in deeper, bluer light
inline void drawBackdrop0(Cv&c,int th,float W,float H,float fl,bool back);
inline void drawBackdrop(Cv&c,int side,float W,float H,float fl){ if(side<NTANK){ drawBackdrop0(c,side,W,H,fl,false); return; } D2D1_MATRIX_3X2_F M; c.rt->GetTransform(&M); c.rt->SetTransform(Matrix3x2F::Scale(-1,1)*Matrix3x2F::Translation(W,0)*M); drawBackdrop0(c,side-NTANK,W,H,fl,true); c.rt->SetTransform(M); }
inline void drawBackdrop0(Cv&c,int th,float W,float H,float fl,bool back){ Theme t=TH[th]; if(back){ uint32_t d=th==2?0x05061a:0x0b2f63; t.top=mixc(t.top,d,.30f); t.bot=mixc(t.bot,d,.35f); t.far1=mixc(t.far1,d,.30f); t.far2=mixc(t.far2,d,.32f); t.sand=mixc(t.sand,d,.20f); t.sandD=mixc(t.sandD,d,.24f); } Rng r; r.s=991+th*7; float sand=fl-46;
  c.grad(RectF(0,0,W,H),{0,0},{0,fl},t.top,1,t.bot,1); c.glow(W*.42f,-60,W*.55f,H*.55f,th==2?0x9fb4ff:0xffffff,(th==2?.28f:.5f)*(back?.5f:1));
  if(th==2){ c.glow(W*.76f,110,120,120,0xf3f1ff,.55f); c.ell(W*.76f,110,40,40,0xf6f3ff,.85f); c.ell(W*.76f+12,102,8,7,0xcfcdf0,.7f); c.ell(W*.76f-12,120,6,5,0xcfcdf0,.7f); }
  hills(c,W,H,sand-40,back?250:190,t.far1,.7f+th+(back?2.6f:0)); hills(c,W,H,sand-5,back?170:130,t.far2,2.4f+th*1.7f+(back?1.9f:0));
  if(th==0){ rock(c,W*.10f,sand+16,120,0x8c83a8); rock(c,W*.90f,sand+16,100,0x9a8bb0); rock(c,W*.975f,sand+20,70,0x7d769b);
    coral(c,r,W*.055f,sand+8,-.1f,62,20,0xff6f91,3); coral(c,r,W*.17f,sand+12,.1f,44,15,0xffa04d,3); coral(c,r,W*.945f,sand+6,.05f,58,18,0xb57bff,3); coral(c,r,W*.60f,sand+14,-.05f,30,11,0xff7f6b,3);
    for(int i=0;i<3;i++){ float x=W*.215f+i*36,s=30-i*6.f; c.ell(x,sand+14-s*.4f,s,s*.86f,0x5fc79a); c.ring(x,sand+14-s*.4f,s,s*.86f,0x276b58,3.5f); for(int j=-1;j<2;j++) c.line(("M "+std::to_string(x+j*s*.5f-4)+" "+std::to_string(sand+14-s*.9f)+" Q "+std::to_string(x+j*s*.5f+7)+" "+std::to_string(sand+14-s*.4f)+" "+std::to_string(x+j*s*.5f-3)+" "+std::to_string(sand+12)).c_str(),0x3f9d79,3); }
    for(int i=0;i<4;i++){ float x=W*.845f+i*22,h=46+((i*29)%40); c.rr(x-9,sand+14-h,18,h,8,0xffd05c); c.ell(x,sand+16-h,9,4.5f,0x8a5a1f); } }
  if(th==1){ rock(c,W*.05f,sand+20,130,0x5e7a70); rock(c,W*.88f,sand+18,140,0x547066); rock(c,W*.79f,sand+20,64,0x6d887c); rock(c,W*.36f,sand+16,52,0x6d887c); c.shape(("M "+std::to_string(W*.5f)+" "+std::to_string(sand+20)+" L "+std::to_string(W*.5f+4)+" "+std::to_string(sand-14)+" L "+std::to_string(W*.5f+230)+" "+std::to_string(sand-26)+" L "+std::to_string(W*.5f+236)+" "+std::to_string(sand+16)+" Z").c_str(),0x8b6a4a,0x3f3226,4); c.ell(W*.5f+233,sand-5,13,21,0xd6b487); c.ring(W*.5f+233,sand-5,7,12,0x8b6a4a,3); }
  if(th==2){ for(auto z:{P2{.07f,96},P2{.9f,120},P2{.55f,54}}) rock(c,W*z.x,sand+18,z.y,0x353a73); struct M{float x,h;uint32_t c;}; for(auto z:{M{.13f,120,0x5ff2e0},M{.165f,72,0xff8be0},M{.60f,84,0x9f8bff},M{.83f,140,0x5ff2e0},M{.865f,80,0xffc36b},M{.03f,66,0x9f8bff}}){ float x=W*z.x,y=sand+16; c.glow(x,y-z.h,z.h*1.5f,z.h*1.2f,z.c,.5f); c.seg(x,y,x+4,y-z.h,mixc(z.c,0xffffff,.6f),z.h*.12f); char p[220]; float q=z.h*.5f,Y=y-z.h+6; snprintf(p,220,"M %.0f %.0f C %.0f %.0f %.0f %.0f %.0f %.0f C %.0f %.0f %.0f %.0f %.0f %.0f Z",x-q,Y,x-q*.8f,Y-q*1.1f,x+q*.8f,Y-q*1.1f,x+q,Y,x+q*.5f,Y+q*.24f,x-q*.5f,Y+q*.24f,x-q,Y); c.shape(p,z.c,mixc(z.c,0x14233a,.6f),4); for(int i=-1;i<2;i++) c.ell(x+i*q*.45f,Y-q*(i?.3f:.52f),q*.13f,q*.1f,0xffffff,.75f); } }
  if(th==3){ column(c,W*.09f,sand+18,430,false); column(c,W*.205f,sand+18,430,false); c.rr(W*.09f-70,sand-452,W*.115f+140,44,6,0xe9dcc0); c.rl(W*.09f-70,sand-452,W*.115f+140,44,6,0x5d6a6b,4); for(int i=0;i<9;i++) c.rr(W*.09f-50+i*(W*.115f+90)/9,sand-442,14,24,3,0xb9ab8c); column(c,W*.92f,sand+20,250,true); column(c,W*.60f,sand+16,110,true); rock(c,W*.985f,sand+20,70,0x90928b);
    float x=W*.29f,y=sand+10; char p[300]; snprintf(p,300,"M %.0f %.0f C %.0f %.0f %.0f %.0f %.0f %.0f L %.0f %.0f C %.0f %.0f %.0f %.0f %.0f %.0f Z",x-11,y-80,x-52,y-60,x-34,y-10,x-13,y,x+13,y,x+34,y-10,x+52,y-60,x+11,y-80); c.shape(p,0xc9774f,0x57301f,4); c.rr(x-17,y-94,34,16,5,0xc9774f); c.rl(x-17,y-94,34,16,5,0x57301f,4); c.line(("M "+std::to_string(x-32)+" "+std::to_string(y-44)+" L "+std::to_string(x+32)+" "+std::to_string(y-44)).c_str(),0xf2d7a0,6); }
  hills(c,W,H,sand+15,20,t.sand,4.2f+th); c.grad(RectF(0,fl-10,W,H),{0,fl-10},{0,H},t.sandD,0,t.sandD,1);
  for(int i=0;i<W/42;i++){ float x=r.f()*W,y=r.r(sand+26,H-10),s=r.r(20,54); char p[120]; snprintf(p,120,"M %.0f %.0f Q %.0f %.0f %.0f %.0f",x,y,x+s*.5f,y-6,x+s,y); c.line(p,t.sandD,3,.7f); }
  for(int i=0;i<W/60;i++){ float x=r.f()*W,y=r.r(sand+30,fl+20),s=r.r(3,8); c.ell(x,y,s*1.3f,s,mixc(t.sandD,i%3?0x5a6070:0xffffff,.45f)); }
}

// ---- cached plants: base at bottom centre
inline void drawPlant1(Cv&c,int th,int k,float w,float h);
inline void drawPlant(Cv&c,int side,int k,float w,float h){ int th=side%NTANK; drawPlant1(c,th,k,w,h-12); c.ell(0,h/2-1,w*.44f,11,side<NTANK?TH[th].sand:mixc(TH[th].sand,th==2?0x05061a:0x0b2f63,.20f)); }
inline void drawPlant1(Cv&c,int th,int k,float w,float h){ // w,h box, centred
  float b=h/2; Rng r; r.s=55+th*13+k*5;
  if(th==1){ uint32_t g=k?0x3f8f4f:0x5a9e3c; char p[200]; snprintf(p,200,"M 0 %.0f C 24 %.0f -24 %.0f 0 %.0f",b,b*.3f,-b*.3f,-b+40); c.line(p,mixc(g,0x14233a,.4f),9); c.line(p,g,5); for(int i=0;i<(h-54)/26;i++){ float y=b-22-i*26,x=std::sin((b-y)/h*6.28f)*7,s=i&1?1:-1; snprintf(p,200,"M %.0f %.0f C %.0f %.0f %.0f %.0f %.0f %.0f C %.0f %.0f %.0f %.0f %.0f %.0f Z",x,y,x+s*18,y-24,x+s*36,y-22,x+s*50,y-36,x+s*44,y-6,x+s*20,y,x,y); c.shape(p,i%3?g:mixc(g,0xffffff,.2f),mixc(g,0x14233a,.5f),3); c.ell(x+s*6,y-4,5,5,mixc(g,0xf2e58a,.6f)); } return; }
  uint32_t cols[4][2]={{0x48b96a,0x8fd14f},{0,0},{0x4c7de0,0xa56be8},{0x5aa978,0x3d8f7f}}; uint32_t g=cols[th][k&1]; for(int i=0;i<5;i++){ float x=-w*.3f+i*w*.15f,H=h*r.r(.6f,.97f),q=r.r(-w*.12f,w*.12f),z=w*.055f; char p[260]; snprintf(p,260,"M %.1f %.1f C %.1f %.1f %.1f %.1f %.1f %.1f C %.1f %.1f %.1f %.1f %.1f %.1f Z",x-z,b,x-z-q,b-H*.4f,x-z+q*1.4f,b-H*.7f,x+q,b-H,x+z+q*1.8f,b-H*.7f,x+z*1.8f-q,b-H*.4f,x+z,b); c.shape(p,mixc(g,i&1?0xffffff:0x14233a,.12f),mixc(g,0x14233a,.5f),3); }
}
static const uint32_t RAINBOW[7]={0xff4d5e,0xff9a3c,0xffe14a,0x4fd66b,0x35c9e8,0x4a7bff,0xb35cff};
inline void drawCoin(Cv&c,int t){ // coins: a swirl stamped on them; gems: cut stones; the pearl
  static const uint32_t F[8]={0xd07f42,0xd3dde6,0xffcb3d,0x1fae5b,0xd9293a,0x2f6fe0,0x2a2d36,0xffffff};
  if(t==PEARL){ c.glow(0,0,30,30,0xffc9ec,.7f); c.ell(0,0,18,18,0x6b5560); c.ell(0,0,15.5f,15.5f,0xfff3fb); c.ell(-5,-6,5,4,0xffffff); c.ell(5,6,6,5,0xe9b6dc,.6f); return; }
  if(t<8){ uint32_t f=F[t],o=t==6?0x07080c:mixc(f,0x2a1a12,.7f),d=t==6?0x6d7484:mixc(f,0x1c1410,.4f); bool metal=t>=3; c.ell(0,0,18,18,t==7?0x3a2a55:o); const char*disc="M 15.5 0 C 15.5 8.6 8.6 15.5 0 15.5 C -8.6 15.5 -15.5 8.6 -15.5 0 C -15.5 -8.6 -8.6 -15.5 0 -15.5 C 8.6 -15.5 15.5 -8.6 15.5 0 Z";
    c.clipped(disc,t==7?0x3a2a55:o,1,[&](Cv&q){ if(t==7) for(int i=0;i<7;i++) q.seg(-13.5f+i*4.6f+6,-24,-13.5f+i*4.6f-6,24,RAINBOW[i],5.4f); else q.ell(0,0,20,20,f); if(metal){ q.seg(-4,-22,-14,22,0xffffff,4.5f,.55f); q.seg(3,-22,-7,22,0xffffff,1.6f,.4f); q.seg(16,-22,6,22,0,5,.18f); } });
    c.ring(0,0,12.4f,12.4f,t==7?0xffffff:d,1.8f,t==7?.8f:1); c.line("M -7 6.5 C -3 8.5 4 8.5 7 6 C 9 3 4 2.4 0 2.6 C -5 2.6 -6.4 -.6 -2.6 -1.6 C 1 -2.4 5 -1.6 4.4 -4 C 4 -5.6 1 -5 .4 -8",t==7?0x3a2a55:t==6?0xd6dce8:o,3.2f); c.ell(-8,-9,3.4f,2.4f,0xffffff,.8f); return; }
  bool rb=t==10,bk=t==9; uint32_t b=bk?0x2b2f3d:0xbfeeff,o=bk?0x05060a:rb?0x3a2a55:0x1d5a78; c.glow(0,0,34,34,bk?0xa9b6ff:rb?0xffd6ff:0xd8f7ff,.8f);
  c.clipped("M -12 -15 L 12 -15 L 22 -4 L 0 20 L -22 -4 Z",o,3,[&](Cv&q){ if(rb) for(int i=0;i<7;i++) q.seg(-21+i*7.f,-30,-21+i*7.f,30,RAINBOW[i],7.6f); else q.ell(0,0,40,40,b); auto fc=[&](const char*p,uint32_t h,float a){ q.fill(p,h,a); }; fc("M -12 -15 L -22 -4 L -9 -4 Z",0xffffff,bk?.32f:.5f); fc("M -12 -15 L 0 -15 L -9 -4 Z",0xffffff,bk?.18f:.8f); fc("M 0 -15 L 12 -15 L 9 -4 Z",0xffffff,bk?.42f:.35f); fc("M -9 -4 L 9 -4 L 0 20 Z",0xffffff,bk?.14f:.45f); fc("M 9 -4 L 22 -4 L 0 20 Z",0x0a2a4a,bk?.5f:.22f); });
  c.line("M -22 -4 L 22 -4 M -12 -15 L -9 -4 L 0 -15 L 9 -4 L 12 -15 M -9 -4 L 0 20 L 9 -4",bk?0x9aa6c8:o,1.3f,.75f); c.line("M 13 -20 L 13 -12 M 9 -16 L 17 -16",0xffffff,2); }
inline void drawChest(Cv&c,bool full){ uint32_t w=0xa8642f,o=0x3b2314,g=0xffc93c; if(full){ c.glow(0,-14,88,70,0xffe27a,.75f); c.shape("M -44 -14 C -46 -52 -20 -62 0 -62 C 20 -62 46 -52 44 -14 Z",0x6b3c1c,o,4.5f); for(auto p:{P2{-26,-16},P2{-10,-24},P2{8,-20},P2{24,-15},P2{0,-13}}){ c.ell(p.x,p.y,12,11,0x8a5a12); c.ell(p.x,p.y,9.6f,8.6f,g); } } else { c.shape("M -46 -6 C -46 -36 -28 -44 0 -44 C 28 -44 46 -36 46 -6 Z",w,o,4.5f); c.line("M -24 -40 L -24 -8 M 24 -40 L 24 -8",g,6); }
  c.shape("M -46 -8 L 46 -8 L 42 36 L -42 36 Z",w,o,4.5f); c.line("M -40 14 L 40 14",0x7d471e,3); c.line("M -24 -6 L -23 34 M 24 -6 L 23 34",g,6); c.rr(-9,-14,18,20,4,g); c.rl(-9,-14,18,20,4,o,3); c.ell(0,-5,3,4,o); }
inline void drawSnail(Cv&c){ uint32_t o=0x4a2f45; c.shape("M -36 22 C -30 10 10 12 20 8 C 22 -6 26 -14 34 -14 C 44 -12 44 8 36 18 C 30 24 -20 24 -36 22 Z",0xffd9a0,o,3.6f); c.line("M 31 -12 L 27 -26 M 38 -12 L 42 -25",o,3.6f); c.ell(27,-27,4,4,o); c.ell(42,-26,4,4,o); c.ell(-3,-4,24,22,o); c.ell(-3,-4,20.5f,18.5f,0xe57aa8); c.line("M 12 0 C 10 12 -14 12 -16 -2 C -16 -16 4 -16 5 -4 C 4 4 -6 4 -6 -3",o,3.2f); c.ell(-10,-14,6,3.5f,0xffffff,.5f); c.ell(36,0,2.6f,3,0x16202f); c.line("M 34 9 Q 37 11 40 8",o,2.4f); }

// ---- helpers that live in the tank. Drawn facing right.
inline void drawTurtle(Cv&c,int part){ uint32_t o=0x23402c,sk=0x9ccf6a; if(part==1){ c.shape("M 18 14 C 14 32 2 48 -14 54 C -20 46 -12 26 -2 12 Z",sk,o,4); c.ell(-4,40,4,3,0x7bb04e); return; } // part 1: front flipper
  c.shape("M -44 12 C -58 20 -68 30 -70 40 C -58 42 -44 32 -36 20 Z",sk,o,4); c.shape("M -58 0 L -76 -4 L -60 10 Z",sk,o,3.4f); c.shape("M 40 -2 C 48 -22 72 -26 82 -12 C 88 0 80 14 64 14 C 54 14 46 12 40 8 Z",sk,o,4.4f);
  c.clipped("M -62 8 C -58 -30 -26 -46 2 -44 C 34 -42 52 -18 54 8 C 30 18 -34 20 -62 8 Z",o,4.6f,[&](Cv&q){ q.ell(0,0,90,70,0x4f9a52); for(auto p:{P2{-34,-8},P2{-6,-18},P2{24,-10},P2{-20,-34},P2{12,-38},P2{42,2},P2{-52,6}}){ q.ell(p.x,p.y,15,12.5f,0x2f6b3b); q.ell(p.x,p.y,12,9.8f,0x76bd5c); q.ell(p.x-3,p.y-3,5,3,0xb8e58e,.8f); } q.ell(-6,-40,34,6,0xffffff,.25f); q.line("M -64 6 C -34 16 30 16 58 6",0xe8d79a,8); });
  eye(c,68,-10,6.2f); c.line("M 72 5 Q 78 7 82 2",o,2.8f); c.ell(60,3,5,3,0xff5d7a,.4f); }
inline void drawCrab(Cv&c,int part){ uint32_t m=0xf2643c,o=0x6b1f12,l=0xffa07a; if(part==1){ c.line("M 24 -2 C 36 -8 42 -14 44 -20",o,9); c.line("M 24 -2 C 36 -8 42 -14 44 -20",m,5); c.shape("M 40 -16 C 30 -30 36 -46 50 -48 C 46 -40 47 -36 50 -33 C 54 -36 58 -40 58 -46 C 68 -38 64 -18 48 -15 Z",m,o,3.6f); c.ell(44,-26,4,5,l,.7f); return; }
  for(int s=-1;s<2;s+=2)for(int i=0;i<3;i++){ float x=s*(18+i*7.f); char p[120]; snprintf(p,120,"M %.0f 8 Q %.0f %.0f %.0f 22",x,x+s*12.f,2+i*3.f,x+s*(12+i*3.f)); c.line(p,o,7); c.line(p,m,3.6f); }
  c.seg(-9,-14,-10,-28,o,5.4f); c.seg(9,-14,10,-28,o,5.4f); c.clipped("M -34 0 C -34 -18 -16 -22 0 -22 C 16 -22 34 -18 34 0 C 32 16 14 20 0 20 C -14 20 -32 16 -34 0 Z",o,4,[&](Cv&q){ q.ell(0,0,60,40,m); q.ell(0,16,28,9,0xffd0b0); q.ell(-10,-14,14,4,0xffffff,.35f); for(auto p:{P2{-20,-6},P2{20,-6},P2{-12,-12}})q.ell(p.x,p.y,3,2.4f,0xc8431f); }); eye(c,-10,-31,5.6f,.1f); eye(c,10,-31,5.6f,.1f); c.line("M -7 4 Q 0 10 7 4",o,3); c.ell(-18,3,4.5f,3,0xffd0c0,.7f); c.ell(18,3,4.5f,3,0xffd0c0,.7f); }
inline void drawHermit(Cv&c){ uint32_t o=0x4a2a3c,m=0xe9785a; for(int i=0;i<3;i++){ char p[100]; snprintf(p,100,"M %d 12 Q %d 8 %d 24",8+i*9,20+i*9,17+i*11); c.line(p,0x6b2a1a,6.4f); c.line(p,m,3.2f); } c.shape("M 6 -2 C 18 -12 38 -8 42 4 C 42 16 20 20 6 16 Z",m,0x6b2a1a,3.6f);
  c.clipped("M 16 16 C 20 -6 8 -34 -20 -34 C -46 -32 -52 -6 -40 8 C -32 18 -8 22 16 16 Z",o,4.2f,[&](Cv&q){ q.ell(0,0,80,60,0xb79be8); q.ell(-10,14,40,8,0xe6d6ff); for(int i=0;i<4;i++)q.seg(-44+i*17.f,-40,-30+i*13.f,26,0x8d6ccb,3.4f,.7f); q.ell(-22,-26,12,4,0xffffff,.5f); }); c.line("M -8 2 C -8 -14 -30 -14 -30 -2 C -30 8 -16 8 -16 0",o,3.6f);
  c.seg(30,-6,32,-20,0x6b2a1a,4); c.seg(38,-4,42,-17,0x6b2a1a,4); eye(c,32,-22,4.8f,.2f); eye(c,43,-19,4.8f,.2f); c.line("M 34 7 Q 38 9 41 5",0x6b2a1a,2.6f); c.shape("M 38 10 C 52 2 64 8 62 18 C 56 14 52 16 54 22 C 44 24 36 18 38 10 Z",m,0x6b2a1a,3.2f); }
inline void drawSeahorse(Cv&c){ uint32_t m=0xffb545,o=mixc(m,0x14233a,.72f),lt=mixc(m,0xffffff,.55f),dk=mixc(m,0x14233a,.22f); c.shape("M -14 4 C -28 -14 -44 -12 -46 2 C -46 18 -30 24 -14 18 Z",0xff8fb0,0x7a2b46,3.8f); c.line("M -4 34 C -10 62 4 84 22 80 C 36 76 34 58 22 60 C 14 62 16 70 22 70",o,21); c.line("M -4 34 C -10 62 4 84 22 80 C 36 76 34 58 22 60 C 14 62 16 70 22 70",m,12.5f);
  for(auto p:{"M 4 -76 L 12 -96 L 18 -74 Z","M -14 -64 L -24 -80 L -4 -76 Z","M -6 -72 L -6 -94 L 8 -78 Z"}) c.shape(p,0xff8fb0,0x7a2b46,3.4f);
  c.clipped("M 58 -52 C 58 -44 40 -42 30 -38 C 26 -28 30 -14 30 2 C 30 26 16 44 2 46 C -14 46 -16 34 -14 20 C -12 4 -20 -10 -20 -34 C -20 -62 -4 -78 14 -76 C 26 -74 30 -62 40 -60 C 52 -60 58 -58 58 -52 Z",o,4.6f,[&](Cv&q){ q.ell(0,0,140,120,m); q.ell(24,6,16,40,lt); for(int i=0;i<6;i++) q.seg(8,-26+i*12.f,34,-24+i*12.f,dk,3,.7f); q.ell(-10,-50,8,20,0xffffff,.25f); }); c.ell(20,-42,7,4.5f,0xff5d7a,.4f); eye(c,14,-56,9);
  c.shape("M -8 8 C -10 26 0 36 16 34 C 30 32 34 20 32 8 Z",0x8a5a2f,0x3b2314,3.6f); c.line("M -9 9 L 33 9",0xffcb3d,5); c.line("M -4 6 C 0 -10 24 -10 28 6",0x3b2314,3); } // a little satchel for the coins
inline void drawJelly(Cv&c,int part){ uint32_t m=0xc79bff,lt=mixc(m,0xffffff,.55f),o=mixc(m,0x14233a,.55f); if(part==1){ for(int i=0;i<6;i++){ float x=-40+i*16.f; char p[160]; snprintf(p,160,"M %.0f 8 C %.0f 30 %.0f 46 %.0f 64 C %.0f 78 %.0f 86 %.0f %.0f",x,x-26,x+22,x-2,x-24,x+20,x+4,92+(i%3)*9.f); c.line(p,i%2?m:lt,i%2?5:8,.85f); } return; }
  c.glow(0,-20,92,84,0xe2c8ff,.45f); c.clipped("M -58 14 C -66 -44 -34 -76 0 -76 C 34 -76 66 -44 58 14 C 48 26 40 10 28 18 C 18 28 10 12 0 18 C -10 28 -18 12 -28 18 C -40 26 -48 24 -58 14 Z",o,4.6f,[&](Cv&q){ q.ell(0,0,140,120,m,.92f); q.ell(0,-14,42,40,lt,.6f); q.ell(-24,-52,16,9,0xffffff,.75f); for(int i=-2;i<3;i++) q.ell(i*20.f,6,6,4,0xffffff,.5f); }); eye(c,-14,-18,7,.12f); eye(c,16,-18,7,.12f); c.ell(-26,-6,7,4,0xff5d7a,.4f); c.ell(28,-6,7,4,0xff5d7a,.4f); c.line("M -4 -8 Q 1 -3 6 -8",o,3.2f); }
inline void drawMermaid(Cv&c,int part){ uint32_t o=0x3a1f3c,sk=0xb9794f,skd=0x9a5f3a,t=0xff8a5c,hair=0xb9b4f0,hd=0x857fd0;
  if(part==1){ c.clipped("M -70 60 C -86 44 -106 42 -118 50 C -106 56 -101 64 -100 72 C -108 80 -108 92 -104 100 C -88 96 -76 86 -66 74 Z",0x8a3a22,4,[&](Cv&q){ q.ell(-90,72,60,50,0xffc27a); for(int i=0;i<4;i++)q.seg(-70,68,-116,48+i*15.f,0xe8763f,3,.6f); }); return; }
  for(int i=0;i<6;i++){ float k=i/5.f,x=-14-34*k,y=-38+58*k; c.ell(x,y,11-3.4f*k,10-2.6f*k,o); } for(int i=0;i<6;i++){ float k=i/5.f,x=-14-34*k,y=-38+58*k; c.ell(x,y,8.4f-3*k,7.4f-2.4f*k,i%2?hair:hd); } c.ell(-49,24,5,5,0xffcb3d); // braid
  c.clipped("M -14 12 C -17 38 -34 56 -62 58 C -70 58 -74 58 -76 57 C -74 70 -68 78 -58 79 C -18 81 14 56 18 13 Z",0x8a3a22,4.2f,[&](Cv&q){ q.ell(-30,40,90,70,t); for(int i=0;i<7;i++)for(int j=0;j<7;j++)q.ring(-70+i*14+(j%2)*7.f,14+j*10.f,8,7,0xe0633a,2,.6f); q.line("M 14 20 C 8 50 -20 70 -56 72",0xffd0a0,7,.55f); });
  c.line("M -8 -6 C -18 4 -14 14 -4 16",o,11); c.line("M -8 -6 C -18 4 -14 14 -4 16",skd,6.4f);
  c.shape("M -12 -18 C -15 -2 -16 8 -15 17 C -4 23 10 23 18 17 C 19 6 20 -6 15 -18 Z",sk,o,4); c.clipped("M -13 -15 C -15 0 -15 4 -15 9 C -4 14 10 14 18 9 C 19 2 19 -6 16 -15 C 8 -9 -4 -9 -13 -15 Z",o,3.4f,[&](Cv&q){ q.ell(0,0,50,40,0x2fb6a8); q.ell(2,-4,14,5,0x8ff0e2,.6f); }); c.line("M -15 14 C -4 20 10 20 18 14",0xffcb3d,4.4f);
  c.line("M 12 -9 C 24 -2 30 4 42 -6",o,11.5f); c.line("M 12 -9 C 24 -2 30 4 42 -6",sk,7); c.ell(44,-8,5.4f,5.4f,sk);
  c.seg(44,-8,54,-28,0x7a5a10,5.4f); c.seg(44,-8,54,-28,0xffcb3d,3); { char p[220]; float X=56,Y=-34; std::string s="M"; for(int i=0;i<10;i++){ float a=-1.5708f+i*.62832f,R=i%2?4.6f:11; snprintf(p,220," %s%.1f %.1f",i?"L ":"",X+std::cos(a)*R,Y+std::sin(a)*R); s+=p; } s+=" Z"; c.glow(X,Y,24,24,0xfff2a0,.7f); c.shape(s.c_str(),0xfff2a0,0x9a7a18,2.6f); } // star wand
  c.shape("M -18 -44 C -18 -26 -8 -18 4 -18 C 18 -18 26 -28 26 -42 C 26 -58 16 -66 4 -66 C -10 -66 -18 -56 -18 -44 Z",sk,o,4); c.clipped("M -24 -34 C -30 -62 -12 -78 6 -76 C 24 -76 34 -60 30 -44 C 24 -50 20 -56 18 -60 C 8 -50 -6 -48 -12 -50 C -14 -42 -16 -36 -24 -34 Z",o,3.8f,[&](Cv&q){ q.ell(0,-50,60,50,hair); q.line("M -20 -40 C -20 -60 0 -70 16 -68",0xe6e3ff,4,.8f); q.line("M -16 -46 C -8 -56 8 -60 20 -62",hd,2.6f,.8f); });
  eye(c,5,-38,4.8f,.2f); eye(c,18,-38,4.8f,.2f); c.line("M 8 -27 Q 13 -23 17 -27",0x7a2b2b,2.8f); c.ell(0,-30,4,2.6f,0xff6a6a,.5f); c.ell(22,-30,3.4f,2.4f,0xff6a6a,.5f); for(int i=0;i<5;i++){ float a=i*1.2566f; c.ell(-13+std::cos(a)*5.4f,-60+std::sin(a)*5.4f,4,4,0xff7fa8); } c.ell(-13,-60,3.4f,3.4f,0xffe27a); }
inline void drawClam(Cv&c,bool open,bool pearl){ uint32_t o=0x4a3a6b,a=0xcdb6f2,b=0xa88ad8; auto ribs=[&](Cv&q,float y0,float y1){ for(int i=-3;i<4;i++)q.seg(i*4.f,y1,i*16.f,y0,b,4,.75f); };
  if(open){ c.clipped("M -46 2 C -58 -34 -34 -64 0 -64 C 34 -64 58 -34 46 2 Z",o,4.4f,[&](Cv&q){ q.ell(0,0,90,90,0xf6dcef); q.ell(0,-24,34,30,0xffc4dc,.8f); q.ell(-14,-46,14,6,0xffffff,.6f); ribs(q,-66,0); }); c.ell(0,3,41,10,0x6b2f55); c.ell(0,4,37,7.4f,0xe88fb4); if(pearl){ c.glow(0,-8,48,42,0xfff6d8,.9f); c.ell(0,-8,16,16,0x8a7a90); c.ell(0,-8,13.6f,13.6f,0xfffaf4); c.ell(-4,-13,5,4,0xffffff); c.ell(4,-3,6,4.6f,0xe6cbe0,.7f); } }
  c.clipped(open?"M -48 2 C -46 26 -24 34 0 34 C 24 34 46 26 48 2 C 30 12 -30 12 -48 2 Z":"M -48 8 C -46 28 -24 34 0 34 C 24 34 46 28 48 8 C 30 14 -30 14 -48 8 Z",o,4.4f,[&](Cv&q){ q.ell(0,20,90,60,a); ribs(q,0,40); q.ell(-18,20,12,4,0xffffff,.5f); });
  if(!open){ c.clipped("M -48 8 C -54 -14 -30 -30 0 -30 C 30 -30 54 -14 48 8 C 30 15 -30 15 -48 8 Z",o,4.4f,[&](Cv&q){ q.ell(0,0,90,60,a); ribs(q,-34,24); q.ell(-16,-20,16,5,0xffffff,.55f); }); c.line("M -18 -4 Q -13 0 -8 -4 M 8 -4 Q 13 0 18 -4",o,2.8f); } } // asleep until it opens

struct Art { // everything tied to one screen's graphics device
  ID2D1RenderTarget*rt=nullptr; float s=1; P2 off{0,0}; Matrix3x2F base() const { return Matrix3x2F::Scale(s,s)*Matrix3x2F::Translation(off.x,off.y); }
  ID2D1Bitmap*bar=nullptr; std::string barKey; ID2D1BitmapRenderTarget*pile=nullptr; uint64_t pileKey=0; double pileAt=0; std::unordered_map<int,Sprite> m; ID2D1Bitmap*bg=nullptr; int bgTheme=-1;
  void clear(){ for(auto&k:m)rel(k.second.bm); m.clear(); rel(bg); bgTheme=-1; rel(bar); barKey.clear(); rel(pile); pileKey=0; }
  ID2D1Bitmap* bake(float w,float h,float px,const std::function<void(Cv&)>&f,bool centre){ D2D1_SIZE_F sz={std::ceil(w*px),std::ceil(h*px)}; D2D1_SIZE_U pz={(UINT)sz.width,(UINT)sz.height}; D2D1_PIXEL_FORMAT pf=PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED); ID2D1BitmapRenderTarget*t=nullptr; if(FAILED(rt->CreateCompatibleRenderTarget(&sz,&pz,&pf,D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_NONE,&t)))return nullptr; t->BeginDraw(); t->Clear(C(0,0)); Matrix3x2F M=Matrix3x2F::Scale(px,px); if(centre)M=Matrix3x2F::Translation(w/2,h/2)*M; t->SetTransform(M); {Cv c(t);f(c);} t->EndDraw(); ID2D1Bitmap*b=nullptr; t->GetBitmap(&b); t->Release(); return b; }
  Sprite& get(int key,float w,float h,float zoom,const std::function<void(Cv&)>&f){ auto it=m.find(key); if(it!=m.end())return it->second; Sprite p; p.w=w;p.h=h;p.bm=bake(w,h,s*zoom,f,true); return m[key]=p; }
  void put(const Sprite&p,const Mx&M,float a=1){ if(!p.bm)return; rt->SetTransform(M*base()); rt->DrawBitmap(p.bm,RectF(-p.w/2,-p.h/2,p.w/2,p.h/2),a,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR); }
  Sprite& fish(int sp,int v,int part,bool sad=false,bool gold=false,bool big=false){ if(part!=BODY)sad=gold=false; return get(10000+sp*100+v*30+part+(sad?3:0)+(gold?6:0)+(big?12:0),280,240,SPEC[sp].size/200*1.15f*(big?1.5f:1),[=](Cv&c){ drawPart(c,sp,v,part,sad,gold); }); }
  Sprite& worn(int k){ return get(3000+k,130,110,1.6f,[k](Cv&c){ if(k==0)drawHorns(c); else if(k==1)drawMaidHat(c); else drawHalo(c); }); }
  Sprite& egg(int sp,int v){ return get(2000+sp*3+v,110,130,.62f,[=](Cv&c){ drawEgg(c,sp,v); }); }
  void drawFish(int sp,int v,float x,float y,float size,float face,float tilt,float ph,float a=1,bool blink=false,bool old=false,bool flip=false,bool sad=false,int tr=0){ bool gold=tr&T_LUCKY,big=tr&T_BIG; const Rig&R=RIG[sp]; float k=size/200,fx=std::fabs(face)<.14f?(face<0?-.14f:.14f):face,q=std::sin(ph);
    Matrix3x2F B=Matrix3x2F::Scale(k*fx,k*(flip?-1:1))*Matrix3x2F::Rotation(tilt)*Matrix3x2F::Translation(x,y); sad=sad&&!flip;
    put(fish(sp,v,TAIL,false,false,big),Matrix3x2F::Scale({.78f+.22f*q,1},R.tail)*Matrix3x2F::Skew(0,q*6,R.tail)*B,a); put(fish(sp,v,BODY,sad,gold,big),B,a); put(fish(sp,v,FIN,false,false,big),Matrix3x2F::Rotation(std::sin(ph*.8f)*13,R.fin)*B,a);
    if((blink&&!sad)||old||flip){ rt->SetTransform(B*base()); Cv c(rt); float ex=R.eye.x,ey=R.eye.y,r=R.eyeR; if(flip){ float z=r*.8f; c.ell(ex,ey,r+2,r+2,0xffffff,a); c.seg(ex-z,ey-z,ex+z,ey+z,0x16202f,r*.4f,a); c.seg(ex-z,ey+z,ex+z,ey-z,0x16202f,r*.4f,a); } else if(blink&&!sad){ c.ell(ex,ey,r+1.5f,r+1.5f,R.core,a); c.seg(ex-r,ey+1,ex+r,ey+1,mixc(R.core,0x14233a,.72f),3,a); } if(old&&!flip){ if(sad)c.seg(ex-r*1.15f,ey-r*1.25f,ex+r*.35f,ey-r*2.15f,0xf5f5f5,r*.6f,a); else c.seg(ex-r*.9f,ey-r*1.55f,ex+r,ey-r*1.35f,0xf5f5f5,r*.6f,a); } }
    if(tr&(T_HARDY|T_SPAWNER|T_IMMORTAL)){ const Hat&H=HEAD[sp]; auto on=[&](int w,float dx,float dy,float z,float turn){ put(worn(w),Matrix3x2F::Scale(w==1?-H.scale*z:H.scale*z,H.scale*z)*Matrix3x2F::Rotation(H.tilt+turn)*Matrix3x2F::Translation(H.at.x+dx,H.at.y+dy)*B,a); }; if(tr&T_SPAWNER)on(1,-5*H.scale,3,1,-6); if(tr&T_HARDY)on(0,tr&T_SPAWNER?3.f:0,2,1,0); if(tr&T_IMMORTAL)on(2,4,-34*H.scale-(tr&(T_HARDY|T_SPAWNER)?8:0)+std::sin(ph*.35f)*2.5f,1.05f,-H.tilt*.5f); } }
};
