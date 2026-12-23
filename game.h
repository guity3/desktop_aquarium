// Desktop Aquarium - game rules. No Windows code in here, so it can be tested anywhere.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

// ---- money: what each coin is worth and how many minutes it lasts. It blinks for the last 5%.
struct CoinSpec { const char* name; double value, minutes; };
#ifndef AQ_TEST_NUMBERS
static const CoinSpec COINS[] = { {"Copper",1,2.5},{"Silver",4,7.5},{"Gold",12,12.5},{"Metallic Green",100,25},{"Metallic Red",320,37.5},{"Metallic Blue",500,50},{"Metallic Black",750,125},{"Metallic Rainbow",8500,250},{"Diamond Gem",26000,625},{"Black Diamond Gem",560000,12500},{"Rainbow Gem",1120000,50000} };
#else
#define AQ_PART 1
#include "test-numbers.inc"
#undef AQ_PART
#endif
static const int NCOIN = 11, PEARL = 11;
static const double CHEST_SHARE = .10; // the chest saves this share of every missed coin

// ---- fish. every = seconds between coins; oldEvery = the same for an old fish, whose coin is one level better
//      food = hours a full belly lasts; meal = hours that eating one keeps a hunter full (0 = nothing eats it)
//      extra = how often, in percent, version 2 drops 2 coins and version 3 drops 3 coins instead of 1
struct Spec { const char* name; double cost; int coin; double every, oldEvery, food; int extra; double lifeH; float size, speed; double meal; const char* blurb; };
enum { GUPPY, GOLDFISH, TETRA, CLOWN, ANGEL, TANG, PUFFER, PIRANHA, ARAPAIMA, STURGEON };
#ifndef AQ_TEST_NUMBERS
static const Spec SPEC[] = {
 {"Guppy",          10,     0, 30,    60,    5,   42, 1,     80,  62, 16,  "Small, cheerful, cheap"},
 {"Goldfish",       95,     1, 60,    90,    7,   21, 4,     92,  52, 20,  "A dependable classic"},
 {"Tetra",          500,    2, 120,   480,   5,   29, 12,    96,  70, 24, "Tiny neon sign"},
 {"Clownfish",      1200,   3, 300,   480,   11,  26, 48,    116, 66, 32, "Never tells a joke"},
 {"Angelfish",      3100,   4, 600,   600,   20,  24, 168,   129, 46, 44, "Elegant, and knows it"},
 {"Tang",           13500,  5, 600,   600,   20,  51, 730,   144, 74, 60, "Always in a hurry"},
 {"Pufferfish",     25000,  6, 420,   2400,  13,  24, 400,   156, 36, 0,  "Round and worried"},
 {"Piranha",        76500,  7, 3000,  4800,  100, 30, 1500,  196, 64, 0,  "Mind your fingers"},
 {"Arapaima Gigas", 666666, 8, 3600,  39600, 167, 37, 8760,  280, 44, 0,  "River royalty"},
 {"Sturgeon",       1e8,    9, 25200, 25200, 833, 50, 80000, 396, 36, 0,  "Older than your house"},
};
static const int TURTLE_MAX = 6, JELLY_MAX = 4;
#else
#define AQ_PART 2
#include "test-numbers.inc"
#undef AQ_PART
#endif
static const int NSPEC = 10;
enum Stage { EGG, BABY, YOUNG, ADULT, OLD };
static const char* const STAGE[] = {"Egg","Baby","Young","Adult","Old"};
static const double STAGE_AT[] = {0, .001, .02, .10, .90, 1}; // share of its life at which each stage starts
static const int STAGE_COIN[] = {0, -2, -1, 0, 1};            // coin levels below or above the fish's own
static const double VER_COST[] = {1,3,30}, VER_LIFE[] = {1,3,25}; static const int VER_COIN[] = {0,0,0};

// Can a hunter at this stage eat that fish at that stage? Old fish hunt, and are hunted, as adults.
inline bool hunter(int sp,int st){ return sp>=PIRANHA && st>=YOUNG; }
inline bool eats(int sp,int st,int prey,int pst){ if(!hunter(sp,st)||pst==EGG)return false; if(st==OLD)st=ADULT; if(pst==OLD)pst=ADULT; bool small=prey<=TETRA, mid=prey==CLOWN||prey==ANGEL||prey==TANG;
  if(sp==PIRANHA) return small && pst==(st==YOUNG?BABY:YOUNG);
  if(sp==ARAPAIMA) return st==YOUNG ? (small&&pst==YOUNG)||(mid&&pst==BABY) : (small&&pst==ADULT)||(mid&&pst==YOUNG);
  return (small||mid) && pst==ADULT; }

// ---- special traits, rolled once when an egg hatches. Each is rolled on its own, so a very lucky fish can have several.
enum { T_BIG=1, T_LUCKY=2, T_HARDY=4, T_SPAWNER=8, T_IMMORTAL=16, T_HATCHED=32, T_ANY=31 };
struct TraitSpec { const char* name; double chance; }; static const TraitSpec TRAITS[] = { {"Big",.10},{"Lucky",.05},{"Hardy",.01},{"Spawner",.001},{"Immortal",.0001} };
static const int NTRAIT = 5; static const double FULL_GROWN = .16; // an Immortal stops ageing here: adult and full size

enum Up { U_HANDFUL, U_MAGNET, U_FEEDER, U_SNAIL, U_ROOM, U_TURTLE, U_HERMIT, U_SEAHORSE, U_CRAB, U_CLAM, U_JELLY, U_MERMAID, NUP };
struct UpSpec { const char* name; double cost, growth; int max; };
static const UpSpec UPS[NUP] = {
 {"Bigger Handful", 60,   3.0, 6}, {"Coin Magnet",  80,   3.0, 8}, {"Auto-Feeder", 400,  3.6, 8}, {"Helper Snail", 1500, 3.8, 6},
 {"More Room",      300,  3.6, 8}, {"Turtle",       1500, 4.5, TURTLE_MAX}, {"Hermit Crab", 800,  3.5, 4}, {"Seahorse",     12500, 3.6, 6},
 {"Crab",           15000, 3.8, 6}, {"Clam",         2000, 4.5, 8}, {"Jellyfish",   25000, 6.0, JELLY_MAX}, {"Mermaid",      8000, 4.0, 5},
};
// What each level of the new helpers does (level 0 = not owned)
#ifndef AQ_TEST_NUMBERS
static const int    TURTLE_COIN[] = {0, 1,2,3,4,5,6};                     // coin it drops...
static const double TURTLE_EVERY  = 480;                                  // ...every this many seconds
static const double CLAM_PEARL[] = {0, 2000,6500,16500,39500,91000,206000,465000,1050000}; // each level pays for itself in 1, 2, 4, 8... weeks
static const double JELLY_EVERY[] = {0, 120,90,60,45};                    // seconds between upgrades
static const int    JELLY_UPTO[] = {0, 2,3,4,5};                          // best coin it can improve, so Metallic Black is the best it can make
#else
#define AQ_PART 3
#include "test-numbers.inc"
#undef AQ_PART
#endif
static const int    SNAIL_HOURS[] = {0, 7,6,5,4,3,2};                    // hours to cross the whole screen, however wide it is
static const float  HERMIT_REACH[] = {0, 130,230,350,520};
static const int    HORSE_HOLDS[] = {0, 5,10,20,35,60,100};
static const double CRAB_DIG[] = {0, 90,60,45,30,20,15};                  // seconds between digs
static const int    CRAB_FOOD[] = {0, 2,3,4,5,6,8};                       // pellets per throw
static const double MAID_CHANCE[] = {0, .10,.20,.30,.40,.50};
static const double WEEK = 7*86400., CLAM_OPEN = 12*3600.;
static const double FEEDER_H[] = {0,1,2,4,8,12,16,24,48};
struct TankSpec { const char* name; double cost; const char* blurb; };
static const TankSpec TANKS[] = {
 {"Coral Reef", 0, "Bright, warm and busy"}, {"Kelp Forest", 10000, "Tall, green and swaying"},
 {"Moonlit Deep", 600000, "Dark water, soft glow"}, {"Sunken Ruins", 3e7, "Something was here before"},
};
static const int NTANK = 4, NSIDE = 8; // sides 0-3 are the fronts, 4-7 the backs of the same aquariums
static const int LIGHT_MIN = 20, LIGHT_MAX = 150, LIGHT_STEP = 10, NLIGHT = (LIGHT_MAX-LIGHT_MIN)/LIGHT_STEP+1;
static const double BACK_COST[NTANK] = {15000, 150000, 2e6, 6e7};

struct Fish {
  int sp = 0, ver = 0, tr = 0; double age = 0;      // age: share of its life used up, 0 to 1
  double fed = 0, fedMax = 1, coinT = 0;    // seconds until hungry, what counts as a full belly, seconds until next coin
  float x = 0, y = 0, vx = 0, vy = 0, tx = 0, ty = 0, face = 1, phase = 0, think = 0, gulp = 0; int dir = 1; bool hunting = false, scared = false; float z = 0; int going = 0; // z: 0 here, 1 out of sight in the background
};
struct Food { float x, y, t; float vy = 0, vx = 0; };
struct Coin { float x, y; double t; double v; int tier; bool inPile = false; float vy = 0, pull = 0; bool improved = false, asked = false; int sp = -1, ver = 0; };
struct Helper { float x = 0, y = 0, vx = 0, vy = 0, tx = 0, ty = 0, think = 0, busy = 0, face = 1, phase = 0; double timer = 0; int dir = 1; bool set = false, on = false; };
struct Ghost { int sp, ver, tr; float x, y, t, face; };
struct Pop { float x, y, t; double v; };   // v = -1: "Chomp!"  v = -2 - n: hatched with trait n  v = -20: "New baby!"  -21: "Upgraded!"  -22: "New egg!"  -23: "Pearl!"

struct Tank {
  bool owned = false; std::vector<Fish> fish; double hopper = 0, chest = 0; std::vector<Coin> coins;
  double pouch = 0, turtleT = TURTLE_EVERY; int pouchN = 0; std::vector<Coin> buried, held; // what the seahorse carries, what the crab can dig up, what the jellyfish holds
  Helper turtle, hermit, horse, crab, jelly, maid;
  std::vector<Food> food; std::vector<Ghost> ghosts; std::vector<Pop> pops;
  float W = 1920, H = 1080, floorY = 960; double snailX = 500; int snailDir = 1; float feedT = 0, feedT2 = 5;
  float chestX() const { return W * .82f; }
  float feederX() const { return W * .70f; }
  float clamX() const { return W * .46f; }
};

struct Rng { uint32_t s = 2463534242u; uint32_t n(){ s^=s<<13; s^=s>>17; s^=s<<5; return s; }
  float f(){ return (n() & 0xffffff) / 16777216.f; } float r(float a,float b){ return a+(b-a)*f(); } };

inline double coinLife(const Coin& c){ return c.tier==PEARL ? 1e18 : COINS[c.tier].minutes*60; }
inline bool coinBlink(const Coin& c){ return c.t > coinLife(c)*.95; }

inline std::string money(double v){
  static const char* S[] = {"","K","M","B","T","Qa","Qi"}; int i = 0; v = std::floor(v + 1e-6);
  while (v >= 1000 && i < 6) { v /= 1000; i++; }
  char b[40]; if (!i) snprintf(b,40,"%.0f",v); else { // round down, so the display never promises money you lack
    double p = v < 10 ? 100 : v < 100 ? 10 : 1; v = std::floor(v*p+1e-6)/p;
    snprintf(b,40,v<10?"%.2f%s":v<100?"%.1f%s":"%.0f%s",v,S[i]); }
  return b;
}
inline std::string hours(double h){ char b[32]; auto put=[&](double v,const char*one,const char*many){ bool w=std::fabs(v-std::round(v))<.05; snprintf(b,32,w?"%.0f %s":"%.1f %s",v,w&&std::round(v)==1?one:many); };
  if (h < 1) put(h*60,"min","min"); else if (h < 72) put(h,"hour","hours"); else if (h < 8000) put(std::round(h/24),"day","days"); else put(h/8760,"year","years"); return b; }

// What happened since the player last touched a tank
struct AwayLog { double coins=0,value=0,chest=0,horse=0,snail=0; int hatched=0,died=0,eaten=0; };
static const int AWAY_HOURS[] = {1,2,4,12,24,0}; static const int NAWAY = 6; // how long before the message shows; 0 = never

struct Game {
  double cash = 30; int ups[NTANK][NUP] = {};  // upgrades belong to one aquarium, its front and back together
  Tank tank[NSIDE]; bool seen[NSPEC] = {};
  double earned = 0, refund = 0; Rng rng; // refund: money just paid back for upgrade levels that no longer exist
  AwayLog log, report; double touched = 0, reportFor = 0; int awayHours = 4; // report is what the shop shows, reportFor how long the player was away
  // Call when the player's mouse moves over a tank. Returns true when there is something new to tell.
  bool isBack(double now) const { return touched>0&&awayHours>0&&now-touched>=awayHours*3600.; }
  bool touch(double now){ bool n=isBack(now); if(n){ report=log; reportFor=now-touched; } touched=now; log={}; return n; }
  int light[NTANK] = {100,100,100,100}; // brightness of each aquarium in percent
  void setLight(int t,int v){ light[t%NTANK]=std::clamp(v,LIGHT_MIN,LIGHT_MAX); }
  double clock = 0, clamFrom[NTANK] = {}; uint32_t clamSeed[NTANK] = {1,2,3,4}; long clamTaken[NSIDE] = {-1,-1,-1,-1,-1,-1,-1,-1};

  Game(){ tank[0].owned = true; seen[0] = true; for (int i=0;i<2;i++) addFish(0,0,0); }

  int lv(int t,int u) const { return ups[t%NTANK][u]; }
  int idx(const Tank& k) const { return (int)(&k-tank); }
  static double belly(int sp){ return SPEC[sp].food*3600; }
  static double mealSec(int prey){ return SPEC[prey].meal*3600; }
  static double lifeSec(int sp,int ver){ return SPEC[sp].lifeH*3600*VER_LIFE[ver]; }
  static double life(const Fish& f){ return lifeSec(f.sp,f.ver); }
  static int stage(const Fish& f){ double a=f.age+1e-4/life(f); int s=EGG; while(s<OLD&&a>=STAGE_AT[s+1])s++; return s; }
  double cost(int sp,int ver) const { return SPEC[sp].cost*VER_COST[ver]; }
  static int coinLevel(int sp,int ver,int st){ return std::clamp(SPEC[sp].coin+VER_COIN[ver]+STAGE_COIN[st],0,NCOIN-1); }
  int cap(int t) const { return 8+2*lv(t,U_ROOM); }
  static int space(int sp){ float l=SPEC[sp].size; return l>=375?5:l>250?3:l>=110?2:1; } // how many places a fish takes up, by its Length
  // Both sides of an aquarium share one limit, one family and one set of fish
  static int other(int t){ return (t+NTANK)%NSIDE; }
  bool paired(int t) const { return tank[t].owned&&tank[other(t)].owned; }
  int used(int t) const { int n=0; for(auto&f:tank[t].fish)n+=space(f.sp); return n; }
  int count(int t) const { return used(t)+(paired(t)?used(other(t)):0); }
  int room(int t) const { return cap(t)*(paired(t)?2:1); }
  int handful(int t) const { return 1+lv(t,U_HANDFUL); }
  float magnet(int t) const { return 42+24.f*lv(t,U_MAGNET); }
  double feederMax(int t) const { return FEEDER_H[lv(t,U_FEEDER)]*3600; }
  double upCost(int t,int u) const { return std::floor(UPS[u].cost*std::pow(UPS[u].growth,lv(t,u))); }
  double pearl(int sp,int ver) const { return cost(sp,ver)*.1; }
  bool unlocked(int sp) const { return sp==0 || seen[sp-1] || seen[sp]; }
  static bool immortal(const Fish& f){ return f.tr&T_IMMORTAL; }
  static double every(const Fish& f){ return (stage(f)==OLD?SPEC[f.sp].oldEvery:SPEC[f.sp].every)/(f.tr&T_BIG?2:1); }      // Big: coins twice as fast
  static double appetite(const Fish& f){ return immortal(f)?0:f.tr&T_BIG?1.5:1; }       // Big: eats 50% more
  static int perDrop(const Fish& f){ return f.tr&T_LUCKY?2:1; }                          // Lucky: two at a time
  static double extraChance(int sp,int ver){ return ver?SPEC[sp].extra*.01:0; }           // versions 2 and 3: 1 or 2 more coins, this often
  int coinsNow(const Fish& f){ double p=extraChance(f.sp,f.ver); return perDrop(f)*(1+(p>0&&rng.n()/4294967296.0<p?f.ver:0)); }
  double coinsMany(const Fish& f,double n){ double p=extraChance(f.sp,f.ver),e=0; if(p>0){ if(n<200)for(double i=0;i<n;i++)e+=rng.n()/4294967296.0<p; else { double z=0; for(int i=0;i<12;i++)z+=rng.f(); e=std::clamp(std::round(n*p+(z-6)*std::sqrt(n*p*(1-p))),0.,n); } } return perDrop(f)*(n+e*f.ver); }
  bool needsFood(const Fish& f) const { return !immortal(f) && stage(f)!=EGG; }
  bool hunts(const Fish& f) const { return !immortal(f) && hunter(f.sp,stage(f)); }
  bool canEat(const Fish& h,const Fish& p) const { return hunts(h) && !(p.tr&(T_HARDY|T_IMMORTAL)) && eats(h.sp,stage(h),p.sp,stage(p)); }
  bool hungry(const Fish& f) const { return f.fed<=0 && needsFood(f); }
  // Rolls the traits the moment a fish is out of its egg. Returns the traits it got.
  int hatch(Fish& f){ if((f.tr&T_HATCHED)||stage(f)==EGG)return 0; f.tr|=T_HATCHED; log.hatched++; for(int i=0;i<NTRAIT;i++) if(rng.n()/4294967296.0<TRAITS[i].chance) f.tr|=1<<i; if(immortal(f))f.fed=f.fedMax; f.coinT=std::min(f.coinT,every(f)); return f.tr&T_ANY; }
  // A Spawner has a baby instead of a coin if it is grown up, has a grown-up partner of its kind, no egg or baby of its kind is about, and there is room.
  bool canSpawn(int t,const Fish& f,size_t extra=0) const { if(!(f.tr&T_SPAWNER)||stage(f)<ADULT||count(t)+((int)extra+1)*space(f.sp)>room(t))return false; bool mate=false; for(int q=0;q<(paired(t)?2:1);q++) for(auto&p:tank[q?other(t):t].fish){ if(&p==&f||p.sp!=f.sp||p.ver!=f.ver)continue; int s=stage(p); if(s==EGG||s==BABY)return false; mate|=s>=ADULT; } return mate; }
  Fish newborn(const Fish& f){ Fish b; b.sp=f.sp; b.ver=f.ver; b.age=STAGE_AT[BABY]; b.tr=T_HATCHED; b.fedMax=belly(b.sp); b.fed=b.fedMax; b.coinT=SPEC[f.sp].every; b.x=b.tx=f.x; b.y=b.ty=f.y; b.dir=f.dir; b.face=(float)f.dir; b.phase=rng.f()*6.28f; return b; }
  static double huntAt(const Fish& f){ return f.fedMax*.1; } // a hunter looks for its next meal when nearly empty
  float grown(const Fish& f) const { return grown0(f)*(f.tr&T_BIG?1.5f:1.f); }
  float grown0(const Fish& f) const { float a=(float)f.age; auto l=[&](double p,double q,float u,float w){ return u+(w-u)*std::clamp((float)((a-p)/(q-p)),0.f,1.f); };
    switch(stage(f)){ case EGG: return .3f; case BABY: return l(.001,.02,.36f,.5f); case YOUNG: return l(.02,.10,.56f,.76f); default: return l(.10,.16,.84f,1.f); } }

  void addFish(int t,int sp,int ver){ Tank& k=tank[t]; Fish f; f.sp=sp; f.ver=ver; f.fed=f.fedMax=belly(sp); f.fed*=.6; f.x=rng.r(.15f,.85f)*k.W; f.y=-20;
    f.tx=f.x; f.ty=rng.r(.25f,.7f)*k.H; f.phase=rng.f()*6.28f; f.coinT=rng.r(.3f,.8f)*SPEC[sp].every; f.dir=rng.n()&1?1:-1; f.face=(float)f.dir; k.fish.push_back(f); }
  // Never lets the player get stuck: with no fish anywhere and no money, guppies are free.
  double price(int sp,int ver) const { if (sp==0 && ver==0 && cash<SPEC[0].cost) { for (auto&t:tank) if(t.fish.size()||t.coins.size()||t.chest>=1) return SPEC[0].cost; return 0; } return cost(sp,ver); }
  bool buyFish(int t,int sp,int ver){ double c=price(sp,ver); if(!tank[t].owned||!unlocked(sp)||cash<c||count(t)+space(sp)>room(t))return false;
    cash-=c; addFish(t,sp,ver); seen[sp]=true; return true; }
  bool buyUp(int t,int u){ t%=NTANK; double c=upCost(t,u); if(lv(t,u)>=UPS[u].max||cash<c)return false; cash-=c; ups[t][u]++;
    if(u==U_FEEDER){ tank[t].hopper=feederMax(t); tank[t+NTANK].hopper=feederMax(t); } if(u==U_CLAM&&ups[t][u]==1){ clamFrom[t]=clock; clamSeed[t]=rng.n()|1; clamTaken[t]=clamTaken[t+NTANK]=-1; } return true; }
  // ---- clam: once in every 7 days since it was bought it opens for 12 hours, at a moment picked at random for each tank
  long clamWeek(int t) const { double f=clamFrom[t%NTANK]; return lv(t,U_CLAM)&&clock>=f?(long)std::floor((clock-f)/WEEK):-1; }
  double clamStart(int t,long w) const { Rng q; q.s=clamSeed[t%NTANK]^(uint32_t)(w*2654435761u)^(uint32_t)((t+1)*40503u*7919u); if(!q.s)q.s=77; for(int i=0;i<6;i++)q.n(); return clamFrom[t%NTANK]+w*WEEK+q.f()*(WEEK-CLAM_OPEN); }
  bool clamOpen(int t) const { long w=clamWeek(t); if(w<0||!tank[t].owned)return false; double s=clamStart(t,w); return clock>=s&&clock<s+CLAM_OPEN; }
  bool clamReady(int t) const { return clamOpen(t)&&clamTaken[t]!=clamWeek(t); }
  double sideCost(int t) const { return t<NTANK?TANKS[t].cost:BACK_COST[t-NTANK]; }
  bool buyTank(int t){ if(tank[t].owned||(t>=NTANK&&!tank[t-NTANK].owned)||cash<sideCost(t))return false; cash-=sideCost(t); tank[t].owned=true; tank[t].hopper=feederMax(t); return true; }
  void gain(double v){ cash+=v; earned+=v; }

  void feed(int t,float x,float y){ Tank&k=tank[t]; int n=handful(t); for(int i=0;i<n&&k.food.size()<60;i++)
      k.food.push_back({std::clamp(x+(i?rng.r(-20.f-14*n,20.f+14*n):0),20.f,k.W-20),y+(i?rng.r(-22,22):0),0}); }
  bool refill(int t){ if(!lv(t,U_FEEDER))return false; tank[t].hopper=feederMax(t); return true; }

  void meal(Fish& h,int prey){ h.fedMax=mealSec(prey); h.fed=h.fedMax; h.gulp=.5f; h.hunting=false; }
  int prey(const Tank& k,const Fish& h) const { int b=-1; for(int i=0;i<(int)k.fish.size();i++){ auto&p=k.fish[i]; if(&p==&h||!canEat(h,p))continue; if(b<0||cost(p.sp,p.ver)<cost(k.fish[b].sp,k.fish[b].ver))b=i; } return b; } // cheapest first
  // The seahorse takes coins that have used 30% of their time, whether anyone is watching or not
  int stow(Tank&k,double v,double n){ int m=(int)std::min(n,(double)std::max(0,HORSE_HOLDS[lv(idx(k),U_SEAHORSE)]-k.pouchN)); k.pouch+=m*v; k.pouchN+=m; log.horse+=m*v; return m; }
  void missed(Tank&k,const Coin&c){ k.chest+=c.v*CHEST_SHARE; log.chest+=c.v*CHEST_SHARE; if(!lv(idx(k),U_CRAB))return; k.buried.push_back(c); if(k.buried.size()>100){ size_t b=0; for(size_t i=1;i<k.buried.size();i++)if(k.buried[i].v<k.buried[b].v)b=i; k.buried.erase(k.buried.begin()+b); } }
  // ---- the snail while nobody is watching. It crawls on at its own pace; `at` is where it was when this stretch of time began.
  struct Crawl { bool on = false; double at = 0, speed = 1, span = 0; } crawl; // at: 0 to W on the way right, W to 2W on the way back
  void crawlFrom(int t,double dt){ Tank&k=tank[t]; int l=lv(t,U_SNAIL); crawl.on=l>0; crawl.span=dt; if(l){ crawl.at=k.snailDir>0?k.snailX:2*k.W-k.snailX; crawl.speed=k.W/(SNAIL_HOURS[l]*3600.); } }
  void crawlEnd(Tank&k){ if(!crawl.on)return; double p=std::fmod(crawl.at+crawl.speed*crawl.span,2.*k.W); k.snailDir=p<k.W?1:-1; k.snailX=p<k.W?p:2*k.W-p; }
  // Seconds into this stretch at which the snail first touches a coin that lands at x after `from` seconds
  double snailAt(const Tank&k,double x,double from) const { if(!crawl.on)return 1e300; double D=2.*k.W,p=std::fmod(crawl.at+crawl.speed*from,D),q=p<k.W?p:D-p; if(std::fabs(q-x)<26)return from; auto ahead=[&](double a){ return std::fmod(a-p+2*D,D); }; return from+std::min(ahead(x-26),ahead(D-x-26))/crawl.speed; }
  void snailGets(double v){ gain(v); log.snail+=v; }
  void letGo(Tank&k){ for(auto&c:k.held){ c.t=0; k.coins.push_back(c); } k.held.clear(); }
  void ageCoins(Tank&k,double dt){ for(auto&c:k.coins){ c.t+=dt; if(c.t>=coinLife(c))missed(k,c); } k.coins.erase(std::remove_if(k.coins.begin(),k.coins.end(),[](const Coin&c){return c.t>=coinLife(c);}),k.coins.end()); }

  // n coins dropped while nobody watched, the first of them `first` seconds ago; `lost` of them have run out since
  void landed(Tank&k,int cl,const Fish*f,double first,double ev,double n,double lost){ double v=COINS[cl].value,L=COINS[cl].minutes*60; bool horse=lv(idx(k),U_SEAHORSE)>0;
    auto spot=[&]{ return rng.r(.06f,.94f)*k.W; };
    // One coin that fell `age` seconds before the end: whoever reaches it first gets it. Returns true if it is gone.
    auto taken=[&](double age,float x){ double born=crawl.span-age,by=snailAt(k,x,born),end=std::min(crawl.span,born+L); bool snail=by<=end; if(horse&&age>=L*.3&&!(snail&&by<=born+L*.3)&&stow(k,v,1))return true; if(snail){ snailGets(v); return true; } return false; };
    if(lost>0){ double out=0,gone=0;
      if(crawl.on&&lost<=3000){ for(double q=0;q<lost;q++)for(int z=0,per=f?coinsNow(*f):1;z<per;z++){ out++; if(!taken(first-q*ev,spot()))gone++; } }
      else { out=f?coinsMany(*f,lost):lost; double got=0; if(crawl.on){ int hit=0; for(int i=0;i<3000;i++){ double born=crawl.span-(first-std::floor(lost*i/3000)*ev); hit+=snailAt(k,spot(),born)<=born+L; } got=std::floor(out*hit/3000); snailGets(got*v); } double kept=horse?stow(k,v,out-got):0; gone=out-got-kept; } // very many coins: work out the snail's share from a sample
      k.chest+=gone*v*CHEST_SHARE; log.chest+=gone*v*CHEST_SHARE; log.coins+=out; log.value+=out*v; if(lv(idx(k),U_CRAB)) for(int z=0;z<std::min(100.,gone);z++) k.buried.push_back({0,0,0,v,cl}); }
    for(double q=lost;q<n;q++) for(int z=0,per=f?coinsNow(*f):1;z<per;z++){ log.coins++; log.value+=v; double age=std::max(0.,first-q*ev); float x=spot(); if(taken(age,x))continue; dropAway(k,v,cl,age,x); } }
  // ---- away: works out any stretch of time nobody is watching, jumping from one event to the next.
  // Coins drop as usual: those that would have run out by now count as missed, the rest are lying on the sand.
  void horseAway(Tank&k,int t,double dt){ if(lv(t,U_SEAHORSE)) for(size_t i=0;i<k.coins.size();){ auto&c=k.coins[i]; if(c.tier!=PEARL&&c.t+dt>=coinLife(c)*.3&&stow(k,c.v,1))k.coins.erase(k.coins.begin()+i); else i++; } }
  void away(int t,double dt){
    Tank&k=tank[t]; if(!k.owned||dt<=0)return; dt=std::min(dt,400*86400.); letGo(k); for(auto&f:k.fish){ f.z=0; f.going=0; }
    for(auto&c:k.coins)c.pull=0;
    crawlFrom(t,dt);
    if(crawl.on) for(int pass=0;pass<2;pass++){ // coins already on the sand: the snail takes those it reaches in time, unless the seahorse is there first
      for(size_t i=0;i<k.coins.size();){ auto&c=k.coins[i]; bool pearl=c.tier==PEARL; if(pearl&&lv(t,U_MERMAID)&&!c.asked){ i++; continue; } // the mermaid gets her try at every pearl
        double by=snailAt(k,c.x,0),end=std::min(dt,coinLife(c)-c.t); if(!pass&&!pearl&&lv(t,U_SEAHORSE))end=std::min(end,std::max(0.,coinLife(c)*.3-c.t)); if(by<=end){ snailGets(c.v); k.coins.erase(k.coins.begin()+i); } else i++; }
      if(!pass)horseAway(k,t,dt); }
    else horseAway(k,t,dt);
    ageCoins(k,dt); if(dt>30)k.food.clear(); double left=dt;
    while(left>0&&!k.fish.empty()){
      for(bool again=true;again;){ again=false; for(auto&h:k.fish) if(hunts(h)&&h.fed<=huntAt(h)){ int p=prey(k,h); if(p<0)continue; int sp=k.fish[p].sp,ver=k.fish[p].ver; meal(h,sp); log.eaten++; k.fish.erase(k.fish.begin()+p); (void)ver; again=true; break; } }
      if(paired(t)) for(size_t i=0;i<k.fish.size();i++){ Fish&h=k.fish[i]; if(hunts(h)&&h.fed<=huntAt(h)&&prey(k,h)<0&&prey(tank[other(t)],h)>=0){ tank[other(t)].fish.push_back(h); k.fish.erase(k.fish.begin()+i--); } } // nothing to eat here: try the other side
      double e=left; bool eater=false; for(auto&f:k.fish){ hatch(f); eater|=needsFood(f)&&!hunts(f); } bool auto_=eater&&k.hopper>0; if(auto_)e=std::min(e,k.hopper);
      for(auto&f:k.fish){ double L=life(f); int s=stage(f); if(immortal(f)){ if(s<ADULT)e=std::min(e,(STAGE_AT[s+1]-f.age)*L); } else e=std::min(e,(STAGE_AT[s+1]-f.age)*L); if(s==EGG)continue; if(canSpawn(t,f)&&(immortal(f)||(auto_&&!hunts(f))||f.fed/appetite(f)>=f.coinT))e=std::min(e,std::max(f.coinT,1e-3));
        if(immortal(f))continue; double q=appetite(f); if(hunts(f)){ if(f.fed>huntAt(f)+1e-3)e=std::min(e,(f.fed-huntAt(f))/q); else if(f.fed>0)e=std::min(e,f.fed/q); } else if(!auto_&&f.fed>0)e=std::min(e,f.fed/q); }
      e=std::min(left,std::max(e,1e-3)); std::vector<Fish> born;
      for(auto&f:k.fish){ int s=stage(f); if(s!=EGG){ double run; if(immortal(f)) run=e; else if(auto_&&!hunts(f)){ f.fedMax=belly(f.sp); f.fed=std::max(f.fed,f.fedMax*.9); run=e; } else { run=std::min(e,f.fed/appetite(f)); f.fed=std::max(0.,f.fed-run*appetite(f)); if(f.fed<1e-6)f.fed=0; }
          int cl=coinLevel(f.sp,f.ver,s); double ev=every(f), L=COINS[cl].minutes*60;
          if(run>0&&f.coinT<=run+1e-9&&canSpawn(t,f,born.size())&&std::none_of(born.begin(),born.end(),[&](const Fish&b){return b.sp==f.sp&&b.ver==f.ver;})){ born.push_back(newborn(f)); f.coinT+=ev; }
          if(run>0&&f.coinT<=run){ double n=std::floor((run-f.coinT)/ev+1e-9)+1, first=left-f.coinT; // coins dropped now, and how old the first will be when we are back
            double lost=first<L?0:std::min(n,std::floor((first-L)/ev+1e-9)+1); landed(k,cl,&f,first,ev,n,lost); f.coinT+=n*ev; }
          f.coinT-=run; } f.age+=e/life(f); if(immortal(f))f.age=std::min(f.age,FULL_GROWN); }
      for(auto&b:born)k.fish.push_back(b);
      if(auto_)k.hopper=std::max(0.,k.hopper-e); left-=e;
      for(size_t i=0;i<k.fish.size();){ Fish&f=k.fish[i]; hatch(f); if(!immortal(f)&&f.age+1e-4/life(f)>=1){ int sp=f.sp,ver=f.ver; log.died++; k.fish.erase(k.fish.begin()+i); float x=rng.r(.06f,.94f)*k.W; if(!lv(t,U_MERMAID)&&snailAt(k,x,dt-left)<=dt)snailGets(pearl(sp,ver)); else { dropAway(k,pearl(sp,ver),PEARL,left,x); k.coins.back().sp=sp; k.coins.back().ver=ver; } } else i++; }
    }
    if(int l=lv(t,U_TURTLE)){ int cl=TURTLE_COIN[l]; double L=COINS[cl].minutes*60; if(k.turtleT<=dt){ double n=std::floor((dt-k.turtleT)/TURTLE_EVERY)+1, first=dt-k.turtleT, lost=first<L?0:std::min(n,std::floor((first-L)/TURTLE_EVERY)+1); landed(k,cl,nullptr,first,TURTLE_EVERY,n,lost); k.turtleT+=n*TURTLE_EVERY; } k.turtleT-=dt; }
    crawlEnd(k);
    if(k.buried.size()>100){ std::sort(k.buried.begin(),k.buried.end(),[](const Coin&a,const Coin&b){return a.v>b.v;}); k.buried.resize(100); }
  }
  // A long absence, in slices, so fish and hunters can move between the front and the back
  void longAway(int t,double dt){ if(!paired(t)){ away(t,dt); return; } int o=other(t); dt=std::min(dt,400*86400.); while(dt>0){ double s=std::min(dt,1800.); away(t,s); away(o,s); dt-=s; for(int q=0;q<2;q++){ Tank&a=tank[q?o:t],&b=tank[q?t:o]; for(size_t i=0;i<a.fish.size();i++) if(stage(a.fish[i])!=EGG&&rng.f()<.12f){ b.fish.push_back(a.fish[i]); a.fish.erase(a.fish.begin()+i--); } } } }

  // ---- live: one tank that is on screen
  // The limit is only a safety net: the coin nearest its end counts as missed.
  void drop(Tank&k,float x,float y,double v,int tier){ if(k.coins.size()>=1500){ size_t b=0; double m=1e300; for(size_t i=0;i<k.coins.size();i++){ double l=coinLife(k.coins[i])-k.coins[i].t; if(l<m){m=l;b=i;} } missed(k,k.coins[b]); k.coins.erase(k.coins.begin()+b); } k.coins.push_back({x,y,0,v,tier}); }
  void dropAway(Tank&k,double v,int tier,double age,float x){ drop(k,x,k.floorY-14-((int)(x*7)%30),v,tier); k.coins.back().t=age; }
  void live(int t,float dt,bool mouse,float mx,float my){
    Tank&k=tank[t]; float top=k.H*.1f, bot=k.floorY-60; bool eater=false; int want=0; bool two=paired(t); std::vector<Fish> leaving;
    for(auto&f:k.fish) if(needsFood(f)&&!hunts(f)){ eater=true; want+=f.fed<.5*belly(f.sp); }
    if(k.hopper>0&&eater){ k.hopper=std::max(0.,k.hopper-dt); k.feedT-=dt;
      if(k.feedT<=0&&(int)k.food.size()<want){ k.food.push_back({k.feederX()+rng.r(-12,12),62,0}); k.feedT=.5f; } }
    for(auto&f:k.food){ f.t+=dt; if(f.vy<0){ f.y+=f.vy*dt; f.x=std::clamp(f.x+f.vx*dt,20.f,k.W-20); f.vy+=230*dt; continue; } if(f.y<k.floorY-6){ f.y+=(f.y<30?160:46)*dt; f.x+=std::sin(f.t*2.4f+f.x*.01f)*9*dt; } }
    k.food.erase(std::remove_if(k.food.begin(),k.food.end(),[](const Food&f){return f.t>75;}),k.food.end());
    ageCoins(k,dt); for(auto&f:k.fish) f.scared=false; std::vector<Fish> born;

    for(size_t i=0;i<k.fish.size();){ Fish&f=k.fish[i]; const Spec&s=SPEC[f.sp]; int st=stage(f); f.age+=dt/life(f); if(immortal(f))f.age=std::min(f.age,FULL_GROWN); if(f.gulp>0) f.gulp-=dt;
      if(int got=hatch(f)){ f.gulp=.8f; int q=0; for(int j=0;j<NTRAIT;j++)if(got>>j&1)k.pops.push_back({f.x,f.y-30-26.f*q++,0,-2.-j}); }
      if(st==EGG){ f.y=std::min(f.y+(f.y<0?160:70)*dt,k.floorY-24-(i*13%22)); f.phase+=dt; i++; continue; } // eggs just rest on the sand
      if(f.going>0){ f.z+=dt/2.2f; f.y-=dt*22; f.phase+=dt*6; if(f.z>=1){ f.z=1; f.going=-1; leaving.push_back(f); k.fish.erase(k.fish.begin()+i); } else i++; continue; } // swimming off into the background
      if(f.going<0){ f.z=std::max(0.f,f.z-dt/2.2f); if(f.z<=0)f.going=0; }
      double T=belly(f.sp); bool full=f.fed>0, hun=hunts(f); float len=s.size*grown(f);
      f.phase+=dt*(full?1.f:.55f)*(4+std::hypot(f.vx,f.vy)*.05f);
      if(full){ f.fed=std::max(0.,f.fed-dt*appetite(f)); f.coinT-=dt;
        if(f.coinT<=0&&canSpawn(t,f,born.size())&&std::none_of(born.begin(),born.end(),[&](const Fish&b){return b.sp==f.sp&&b.ver==f.ver;})){ f.coinT+=every(f); born.push_back(newborn(f)); k.pops.push_back({f.x,f.y-20,0,-20}); }
        if(f.coinT<=0){ f.coinT+=every(f); int n=coinsNow(f); int cl=coinLevel(f.sp,f.ver,st); log.coins+=n; log.value+=n*COINS[cl].value; for(int q=0;q<n;q++) drop(k,f.x-f.dir*len*.3f+(q?rng.r(-26,26):0),f.y+len*.12f+(q?rng.r(-16,16):0),COINS[cl].value,cl); } }
      // hunt, or find food, or wander
      float sp=s.speed*(full?1.f:.5f)*(st==OLD?.7f:1.f); int best=-1; float bd=1e18f; bool rush=false; f.hunting=false;
      if(hun){ if(f.fed<=huntAt(f)) for(int j=0;j<(int)k.fish.size();j++){ auto&p=k.fish[j]; if(j==(int)i||!canEat(f,p))continue; float d=std::hypot(p.x-f.x,p.y-f.y); if(d<bd){bd=d;best=j;} }
        if(best>=0){ Fish&p=k.fish[best]; f.hunting=rush=true; f.tx=p.x; f.ty=p.y; sp=std::max(210.f,s.speed*3.2f); if(bd<320)p.scared=true;
          if(bd<len*.32f+SPEC[p.sp].size*grown(p)*.25f){ int psp=p.sp,pv=p.ver; k.pops.push_back({p.x,p.y,0,-1}); meal(f,psp); log.eaten++; k.fish.erase(k.fish.begin()+best); (void)pv; i=0; continue; } }
        else if(two&&f.fed<=huntAt(f)&&f.going==0&&prey(tank[other(t)],f)>=0){ f.going=1; i++; continue; } }
      else { if(needsFood(f)&&f.fed<.72*T) for(int j=0;j<(int)k.food.size();j++){ float d=std::hypot(k.food[j].x-f.x,k.food[j].y-f.y); if(d<bd){bd=d;best=j;} }
        if(best>=0){ rush=true; f.tx=k.food[best].x; f.ty=k.food[best].y; sp=std::max(110.f,s.speed*2.6f); if(bd<len*.3f+12){ k.food.erase(k.food.begin()+best); f.fedMax=T; f.fed=std::min(T,f.fed+.4*T); f.gulp=.35f; } } }
      if(rush) f.think=.5f; else if(two&&f.going==0&&(f.think-dt)<=0&&rng.f()<.07f){ f.going=1; i++; continue; } else if((f.think-=dt)<=0||std::hypot(f.tx-f.x,f.ty-f.y)<30||f.y>bot+20){ f.think=rng.r(5,13); float m=len*.6f;
        f.tx=rng.r(m,std::max(m+1,k.W-m)); f.ty=std::clamp(f.y+rng.r(-170,170),top+m*.5f,bot-m*.4f); if(f.y<top) f.ty=rng.r(top+m*.5f,bot-m*.4f); }
      if(int hl=lv(t,U_HERMIT); hl&&!rush&&k.hermit.set&&std::fabs(f.x-k.hermit.x)<HERMIT_REACH[hl]&&f.y+len*.25f>k.floorY-210){ f.ty=std::min(f.ty,k.floorY-330-len*.2f); f.think=std::max(f.think,2.f); f.vy-=190*dt; }
      if(f.scared) sp=std::min(150.f,sp*2.2f);
      float dx=f.tx-f.x,dy=f.ty-f.y,d=std::max(1.f,std::hypot(dx,dy)),w=rush?1.f:std::min(1.f,d/70);
      float a=std::min(1.f,dt*(rush?3.5f:1.1f)); f.vx+=(dx/d*sp*w-f.vx)*a; f.vy+=(dy/d*sp*w*(rush?1.f:.55f)-f.vy)*a;
      f.x+=f.vx*dt; f.y+=f.vy*dt; if(std::fabs(f.vx)>5) f.dir=f.vx>0?1:-1;
      f.face+=std::clamp(f.dir-f.face,-dt*5,dt*5);
      if(!immortal(f)&&f.age+1e-4/life(f)>=1){ int sp0=f.sp,v0=f.ver; log.died++; k.ghosts.push_back({sp0,v0,f.tr,f.x,f.y,0,(float)f.dir}); drop(k,f.x,f.y,pearl(sp0,v0),PEARL); k.coins.back().sp=sp0; k.coins.back().ver=v0; k.fish.erase(k.fish.begin()+i); continue; }
      i++; }
    for(auto&b:born)k.fish.push_back(b);
    for(auto&l:leaving){ Tank&o=tank[other(t)]; l.x*=o.W/k.W; l.y*=o.floorY/k.floorY; l.tx=l.x; l.ty=l.y; o.fish.push_back(l); }
    helpers(t,dt,mouse,mx,my,want);
    for(auto&g:k.ghosts){ g.t+=dt; g.y-=dt*48; } k.ghosts.erase(std::remove_if(k.ghosts.begin(),k.ghosts.end(),[](const Ghost&g){return g.t>7;}),k.ghosts.end());

    float R=magnet(t); bool pullUp=lv(t,U_MAGNET)>0; bool snail=lv(t,U_SNAIL)>0;
    for(size_t i=0;i<k.coins.size();){ Coin&c=k.coins[i]; float fl=k.floorY-14-((int)(c.x*7)%30); if(c.vy<0){ c.y+=c.vy*dt; c.vy+=300*dt; } else if(c.y<fl&&c.pull<=0) c.y=std::min(fl,c.y+58*dt);
      float md=mouse?std::hypot(c.x-mx,c.y-my):1e9f; bool got=mouse&&md<(pullUp?34.f:R);
      if(pullUp&&!got){ if(mouse&&(md<R||c.pull>0)){ c.pull+=dt; c.vy=0; float s=std::min(md,(380+2600*c.pull)*dt); c.x+=(mx-c.x)/md*s; c.y+=(my-c.y)/md*s; got=md-s<34; } else c.pull=0; } // the magnet: coins fly to the cursor, faster and faster
      if(snail&&!got&&c.y>k.floorY-60){ if(std::fabs(c.x-k.snailX)<26){ got=true; log.snail+=c.v; } }
      if(got){ gain(c.v); if(!k.pops.empty()&&k.pops.back().v>0&&k.pops.back().t<.35f&&std::fabs(k.pops.back().x-c.x)<170&&std::fabs(k.pops.back().y-c.y)<90) k.pops.back().v+=c.v; else k.pops.push_back({c.x,c.y,0,c.v}); k.coins.erase(k.coins.begin()+i); } else i++; }
    if(snail){ k.snailX+=k.snailDir*(double)dt*k.W/(SNAIL_HOURS[lv(t,U_SNAIL)]*3600.); if(k.snailX>=k.W){ k.snailX=k.W; k.snailDir=-1; } if(k.snailX<=0){ k.snailX=0; k.snailDir=1; } } // back and forth, slowly, taking every coin on its way
    if(mouse&&k.chest>=1&&std::fabs(mx-k.chestX())<70&&my>k.floorY-105&&my<k.floorY+20){ gain(k.chest); k.pops.push_back({k.chestX(),k.floorY-90,0,k.chest}); k.chest=0; }
    for(auto&p:k.pops){ p.t+=dt; p.y-=dt*(p.v<=-2?9:42); } k.pops.erase(std::remove_if(k.pops.begin(),k.pops.end(),[](const Pop&p){return p.t>(p.v<=-2?5.f:1.3f);}),k.pops.end());
  }
  // ---- helpers: they work in a tank while it is on screen
  float swim(Helper&h,float dt,float speed,float ease=2.f){ float dx=h.tx-h.x,dy=h.ty-h.y,d=std::hypot(dx,dy),s=speed*std::min(1.f,d/50); float a=std::min(1.f,dt*ease); if(d>1){ h.vx+=(dx/d*s-h.vx)*a; h.vy+=(dy/d*s-h.vy)*a; } else { h.vx*=1-a; h.vy*=1-a; } h.x+=h.vx*dt; h.y+=h.vy*dt; if(std::fabs(h.vx)>4)h.dir=h.vx>0?1:-1; h.face+=std::clamp(h.dir-h.face,-dt*5,dt*5); h.phase+=dt*(2+std::hypot(h.vx,h.vy)*.05f); return d; }
  void roam(Tank&k,Helper&h,float dt,float y0,float y1){ if((h.think-=dt)>0&&std::hypot(h.tx-h.x,h.ty-h.y)>12)return; h.think=rng.r(6,14); h.tx=rng.r(.06f,.94f)*k.W; h.ty=y0>=y1?y0:rng.r(y0,y1); }
  void start(Tank&k,Helper&h,float x,float y,double timer){ if(h.set)return; h.set=true; h.x=h.tx=x*k.W; h.y=h.ty=y; h.timer=timer; h.phase=rng.f()*6; }
  void helpers(int t,float dt,bool mouse,float mx,float my,int want){ Tank&k=tank[t]; float fl=k.floorY;
    if(int l=lv(t,U_TURTLE)){ Helper&h=k.turtle; start(k,h,.3f,fl*.5f,0); roam(k,h,dt,k.H*.18f,fl-170); swim(h,dt,30,1.2f); k.turtleT-=dt; if(k.turtleT<=0){ k.turtleT+=TURTLE_EVERY; int cl=TURTLE_COIN[l]; log.coins++; log.value+=COINS[cl].value; drop(k,h.x-h.dir*40,h.y+20,COINS[cl].value,cl); } }
    if(int l=lv(t,U_HERMIT)){ Helper&h=k.hermit; start(k,h,.6f,fl-24,0); h.y=h.ty=fl-24; float low=-1; for(auto&f:k.fish) if(stage(f)!=EGG&&f.y>fl-210&&(low<0||std::fabs(f.x-h.x)<std::fabs(low-h.x)))low=f.x; if(low>=0){ h.tx=low; h.think=1; } else roam(k,h,dt,fl-24,fl-24); swim(h,dt,30+14.f*l); }
    if(int l=lv(t,U_SEAHORSE)){ Helper&h=k.horse; start(k,h,.2f,fl-190,0); int b=-1; double bl=1e300; if(k.pouchN<HORSE_HOLDS[l]) for(int i=0;i<(int)k.coins.size();i++){ auto&c=k.coins[i]; if(c.tier==PEARL||c.t<coinLife(c)*.3||c.vy<0||c.pull>0)continue; double left=coinLife(c)-c.t; if(left<bl){bl=left;b=i;} }
      if(b>=0){ h.tx=k.coins[b].x; h.ty=k.coins[b].y-34; h.think=.5f; } else roam(k,h,dt,fl-300,fl-150); float d=swim(h,dt,b>=0?90+22.f*l:28); if(b>=0&&d<26){ k.pouch+=k.coins[b].v; log.horse+=k.coins[b].v; k.pouchN++; k.coins.erase(k.coins.begin()+b); }
      if(mouse&&k.pouchN&&std::hypot(mx-h.x,my-h.y)<74){ gain(k.pouch); k.pops.push_back({h.x,h.y-50,0,k.pouch}); k.pouch=0; k.pouchN=0; } }
    if(int l=lv(t,U_CRAB)){ Helper&h=k.crab; start(k,h,.75f,fl-26,CRAB_DIG[l]*.3); h.y=h.ty=fl-26; h.timer-=dt; k.feedT2-=dt;
      if(h.busy>0){ h.tx=h.x; h.busy-=dt; if(h.busy<=0&&!k.buried.empty()){ // out comes the most valuable coin that was missed
          size_t b=0; for(size_t i=1;i<k.buried.size();i++)if(k.buried[i].v>k.buried[b].v)b=i; Coin c=k.buried[b]; k.buried.erase(k.buried.begin()+b); c.x=std::clamp(h.x+h.dir*30,20.f,k.W-20); c.y=fl-30; c.t=0; c.vy=-190; c.inPile=false; k.coins.push_back(c); } }
      else { roam(k,h,dt,fl-26,fl-26); if(h.timer<=0&&!k.buried.empty()){ h.busy=1.3f; h.timer=CRAB_DIG[l]; }
        else if(want>0&&k.feedT2<=0){ k.feedT2=20; for(int q=0;q<CRAB_FOOD[l];q++)k.food.push_back({h.x+rng.r(-10,10),h.y-30,0,-rng.r(330,520),rng.r(-70,70)}); } }
      swim(h,dt,46+8.f*l,4); }
    if(int l=lv(t,U_JELLY)){ Helper&h=k.jelly; start(k,h,.5f,fl*.35f,JELLY_EVERY[l]*.3); h.timer-=dt; if(!k.held.empty()){ h.busy-=dt; h.tx=h.x; h.ty=fl*.5f; Coin&c=k.held[0]; c.x=h.x; c.y=h.y+34; if(h.busy<=0){ c.tier++; c.v=COINS[c.tier].value; c.t=0; c.improved=true; c.inPile=false; k.coins.push_back(c); k.held.clear(); k.pops.push_back({h.x,h.y-10,0,-21}); h.timer=JELLY_EVERY[l]; } swim(h,dt,40,1.5f); }
      else { int b=-1; float bd=1e9f; if(h.timer<=0) for(int i=0;i<(int)k.coins.size();i++){ auto&c=k.coins[i]; if(c.tier>JELLY_UPTO[l]||c.improved||c.vy<0||c.pull>0)continue; float d=std::hypot(c.x-h.x,c.y-h.y); if(d<bd){bd=d;b=i;} } if(b>=0){ h.tx=k.coins[b].x; h.ty=k.coins[b].y-34; h.think=.5f; } else roam(k,h,dt,k.H*.16f,fl-240); float d=swim(h,dt,b>=0?110:24,1.6f); if(b>=0&&d<30){ k.held.push_back(k.coins[b]); k.coins.erase(k.coins.begin()+b); h.busy=4; } } }
    if(int l=lv(t,U_MERMAID)){ Helper&h=k.maid; start(k,h,.7f,fl*.4f,0); int b=-1; float bd=1e9f; for(int i=0;i<(int)k.coins.size();i++){ auto&c=k.coins[i]; if(c.tier!=PEARL||c.sp<0||c.asked||c.vy<0||c.pull>0)continue; float d=std::hypot(c.x-h.x,c.y-h.y); if(d<bd){bd=d;b=i;} }
      if(b>=0){ h.tx=k.coins[b].x+(h.x<k.coins[b].x?-46:46); h.ty=k.coins[b].y-60; h.think=.5f; } else roam(k,h,dt,k.H*.2f,fl-200);
      float d=swim(h,dt,b>=0?120:38,1.6f); if(b>=0&&d<34){ h.dir=k.coins[b].x>h.x?1:-1; if(!h.on){ h.on=true; h.busy=1.8f; } else if((h.busy-=dt)<=0){ h.on=false; Coin c=k.coins[b]; k.coins[b].asked=true; // each pearl gets one try
          if(rng.f()<MAID_CHANCE[l]&&count(t)+space(c.sp)<=room(t)){ k.coins.erase(k.coins.begin()+b); addFish(t,c.sp,c.ver); k.fish.back().x=k.fish.back().tx=c.x; k.fish.back().y=c.y; k.pops.push_back({c.x,c.y-24,0,-22}); } } } else h.on=false; }
    if(clamReady(t)&&mouse&&std::hypot(mx-k.clamX(),my-(fl-34))<56){ clamTaken[t]=clamWeek(t); double v=CLAM_PEARL[lv(t,U_CLAM)]; gain(v); k.pops.push_back({k.clamX(),fl-80,0,v}); } }
  // A tank keeps its layout when shown on a different screen
  void fit(int t,float W,float H,float fl){ Tank&k=tank[t]; float a=W/k.W,b=fl/k.floorY; for(auto&f:k.fish){f.x*=a;f.tx*=a;f.y*=b;f.ty*=b;} for(auto&c:k.coins){c.x*=a;c.y*=b;} for(auto&c:k.food){c.x*=a;c.y*=b;} k.snailX*=a; for(Helper*h:{&k.turtle,&k.hermit,&k.horse,&k.crab,&k.jelly,&k.maid}){ h->x*=a; h->tx*=a; h->y*=b; h->ty*=b; } for(auto&c:k.held){c.x*=a;c.y*=b;} k.W=W;k.H=H;k.floorY=fl; }

  std::string save(double now) const { std::ostringstream o; o.precision(15); o<<"aquarium 7\ntime "<<now<<"\ncash "<<cash<<" "<<earned; for(int a=0;a<NTANK;a++){ o<<"\nlevels "<<a<<" "<<NUP; for(int u:ups[a])o<<" "<<u; o<<"\nclams "<<a<<" "<<clamFrom[a]<<" "<<clamSeed[a]<<" "<<clamTaken[a]<<" "<<clamTaken[a+NTANK]; }
    o<<"\nlight"; for(int v:light)o<<" "<<v;
    auto put=[&](const AwayLog&a){ o<<" "<<a.coins<<" "<<a.value<<" "<<a.chest<<" "<<a.horse<<" "<<a.snail<<" "<<a.hatched<<" "<<a.died<<" "<<a.eaten; };
    o<<"\naway "<<touched<<" "<<awayHours<<" "<<reportFor; put(log); put(report);
    o<<"\nseen "<<NSPEC; for(bool b:seen)o<<" "<<b; o<<"\n";
    for(int i=0;i<NSIDE;i++){ auto&k=tank[i]; o<<"tank "<<i<<" "<<k.owned<<" "<<k.hopper<<" "<<k.chest<<" "<<k.pouch<<" "<<k.pouchN<<" "<<k.turtleT<<"\nsnail "<<i<<" "<<k.snailX/k.W<<" "<<k.snailDir<<"\n";
      for(auto&f:k.fish) o<<"fish "<<i<<" "<<f.sp<<" "<<f.ver<<" "<<f.age<<" "<<f.fed<<" "<<f.fedMax<<" "<<f.coinT<<" "<<f.x/k.W<<" "<<f.y/k.floorY<<" "<<f.tr<<"\n";
      auto coin=[&](const char*w,const Coin&c){ o<<w<<" "<<i<<" "<<c.tier<<" "<<c.v<<" "<<c.t<<" "<<c.x/k.W<<" "<<c.y/k.floorY<<" "<<c.sp<<" "<<c.ver<<" "<<(c.improved?1:0)+(c.asked?2:0)<<"\n"; };
      for(auto&c:k.coins)coin("coin",c); for(auto&c:k.held)coin("coin",c); for(auto&c:k.buried)coin("buried",c); }
    o<<"end\n"; return o.str(); }
  // Returns false and leaves the game untouched if the text is damaged, cut short, or from before version 1.8 (that game starts fresh).
  bool load(const std::string&s,double&time){ std::istringstream in(s); std::string w; int ver; if(!(in>>w>>ver)||w!="aquarium"||ver<4||ver>7)return false;
    // Games from before 1.12 had other timers and more levels of two upgrades. Feeding times are fitted, and levels that are gone are paid back.
    static const double WAS[]={150,200,160,330,600,600,400,3000,5000,25000}; const double wasFood=ver==4?48:ver==5?240:120; double back=0;
    Game g; for(auto&k:g.tank)k.fish.clear(); g.rng=rng; g.clock=clock; bool end=false; time=0; std::string line; std::getline(in,line); g.seen[0]=true;
    while(std::getline(in,line)){ std::istringstream l(line); l>>w; int i;
      if(w=="time")l>>time; else if(w=="cash")l>>g.cash>>g.earned;
      else if(w=="levels"){ int n; l>>i>>n; if(!l||i<0||i>=NTANK)return false; for(int j=0;j<n;j++){ int v=0; l>>v; if(j<NUP&&ver<7&&v<=8)for(int q=UPS[j].max;q<v;q++)back+=std::floor(UPS[j].cost*std::pow(UPS[j].growth,q)); if(j<NUP)g.ups[i][j]=std::clamp(v,0,UPS[j].max); } }
      else if(w=="clams"){ l>>i; if(!l||i<0||i>=NTANK)return false; l>>g.clamFrom[i]>>g.clamSeed[i]>>g.clamTaken[i]>>g.clamTaken[i+NTANK]; }
      else if(w=="away"){ auto get=[&](AwayLog&a){ l>>a.coins>>a.value>>a.chest>>a.horse>>a.snail>>a.hatched>>a.died>>a.eaten; }; int h=4; l>>g.touched>>h>>g.reportFor; get(g.log); get(g.report); bool known=false; for(int q:AWAY_HOURS)known|=q==h; g.awayHours=known?h:4; }
      else if(w=="snail"){ double x=0; int d=1; l>>i>>x>>d; if(!l||i<0||i>=NSIDE||!std::isfinite(x))return false; g.tank[i].snailX=std::clamp(x,0.,1.)*g.tank[i].W; g.tank[i].snailDir=d<0?-1:1; }
      else if(w=="light"){ for(int a=0;a<NTANK;a++){ int v=100; if(l>>v)g.setLight(a,v); } l.clear(); }
      else if(w=="seen"){ l>>i; for(int j=0;j<i&&j<NSPEC;j++){ bool b=false; l>>b; if(b)g.seen[j]=true; } }
      else if(w=="tank"){ l>>i; if(!l||i<0||i>=NSIDE)return false; auto&k=g.tank[i]; l>>k.owned>>k.hopper>>k.chest>>k.pouch>>k.pouchN>>k.turtleT; k.turtleT=std::clamp(k.turtleT,0.,TURTLE_EVERY); }
      else if(w=="coin"||w=="buried"){ l>>i; if(!l||i<0||i>=NSIDE)return false; Coin c; float x,y; int fl=0; l>>c.tier>>c.v>>c.t>>x>>y>>c.sp>>c.ver>>fl; if(!l||c.tier<0||c.tier>PEARL||!std::isfinite(c.v)||c.sp>=NSPEC||c.ver<0||c.ver>2)return false; c.improved=fl&1; c.asked=fl&2; if(c.tier<PEARL)c.v=COINS[c.tier].value; if(c.tier<PEARL&&ver<6)c.t*=ver==4?2.5:.5; auto&k=g.tank[i]; c.x=std::clamp(x,0.f,1.f)*k.W; c.y=std::clamp(y,-.1f,1.f)*k.floorY; (w=="coin"?k.coins:k.buried).push_back(c); }
      else if(w=="fish"){ l>>i; if(!l||i<0||i>=NSIDE)return false; Fish f; float x,y; auto&k=g.tank[i]; l>>f.sp>>f.ver>>f.age>>f.fed>>f.fedMax>>f.coinT>>x>>y>>f.tr; if(!l||f.sp<0||f.sp>=NSPEC||f.ver<0||f.ver>2||!std::isfinite(f.age))return false; f.tr&=63; f.age=std::clamp(f.age,0.,1.); if(ver<7&&std::fabs(f.fedMax-WAS[f.sp]*wasFood)<1){ double q=belly(f.sp)/f.fedMax; f.fed*=q; f.fedMax*=q; } f.fedMax=std::max(1.,f.fedMax); f.fed=std::clamp(f.fed,0.,f.fedMax); f.coinT=std::clamp(f.coinT,0.,every(f));
        f.x=f.tx=std::clamp(x,0.f,1.f)*k.W; f.y=f.ty=std::clamp(y,-.05f,1.f)*k.floorY; f.phase=g.rng.f()*6; f.dir=g.rng.n()&1?1:-1; f.face=(float)f.dir; k.fish.push_back(f); }
      else if(w=="end")end=true; if(!l&&!l.eof())return false; }
    if(!end||!std::isfinite(g.cash))return false; g.cash+=back; g.refund=back; g.tank[0].owned=true; *this=g; return true; }
};
