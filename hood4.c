// EdgerunnerHood.asi: one key puts Naoe's hood up or down while playing Assassin's Creed Shadows, and controllers get PlayStation button pictures.
// It asks the game's own "Hide Gear / Show Gear" (the one from the inventory) to do it. Nothing on disk is changed.
// Made for one build of the game only (BUILD); with any other build it writes that into its log and does nothing.
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef void* P;
#define API __declspec(dllimport)
#define BUILD 1786581854u
API P CreateThread(P,u64,P,P,u32,u32*); API void Sleep(u32); API P GetModuleHandleA(const char*); API int VirtualProtect(P,u64,u32,u32*); API u64 VirtualQuery(P,P,u64);
API int ReadProcessMemory(P,P,P,u64,u64*); API int WriteProcessMemory(P,P,const void*,u64,u64*); API P CreateFileA(const char*,u32,u32,P,u32,u32,P); API int WriteFile(P,const void*,u32,u32*,P); API int ReadFile(P,P,u32,u32*,P); API int CloseHandle(P);
API u32 GetModuleFileNameA(P,char*,u32); API u32 GetCurrentProcessId(void); API u64 GetTickCount64(void); API P VirtualAlloc(P,u64,u32,u32);
API P LoadLibraryA(const char*); API P GetProcAddress(P,const char*); API short GetAsyncKeyState(int); API P GetForegroundWindow(void); API u32 GetWindowThreadProcessId(P,u32*); API int wsprintfA(char*,const char*,...);
API P SetWindowsHookExA(int,P,P,u32); API int UnhookWindowsHookEx(P); API long long CallNextHookEx(P,int,u64,long long); API u32 GetRawInputData(P,u32,P,u32*,u32);
#define ME ((P)-1)
void* memcpy(void*d,const void*s,u64 n){u8*a=d;const u8*b=s;while(n--)*a++=*b++;return d;} void* memset(void*d,int c,u64 n){u8*a=d;while(n--)*a++=(u8)c;return d;}
static u8*B; static char dir[600]; static P logf=ME; static volatile long pending; static u64 slot; static int broken; static int pics=-1; static u32 keys[8],nkeys;
#include "arms_f.h"
#include "face.h"
static void face_init(void){face_err=&FC.err;face_on=&FC.on;}
#define SITE 0x2fc9f41u   // comes by once per picture, in the same job that handles the buttons of the inventory
static void say(const char*f,u64 a,u64 b,u64 c){char t[400];u32 n=wsprintfA(t,"%u.%03u  ",(u32)(GetTickCount64()/1000),(u32)(GetTickCount64()%1000));n+=wsprintfA(t+n,f,a,b,c);t[n++]='\r';t[n++]='\n';if(logf!=ME)WriteFile(logf,t,n,&n,0);}
typedef struct{void*vt;u64*ent;P a;u32 id;u32 pad;P b;u64 more[4];}Ref;
#define F(r,t,...) ((t(*)(__VA_ARGS__))(B+(r)))
// the same steps the inventory takes; vis 0 = hide, 1 = show; -1 = no character there
static int who(u8**out){u64 empty=(u64)(B+0xab31898);P mgr=*(P*)(B+0xa7b45c0);if(!mgr)return -1;P e=F(0x58b3750,P,P,P)(mgr,B+0xaa283c0);if(!e)return -2;P c=F(0x5c58750,P,P,P)(e,B+0xaa3ea68);if(!c)return -3;
 u8*p=F(0x696ee60,P,P)(c);if(!p)return -4;if(*(u64*)(p+0x68)==empty)return -5;*out=p;return 1;}
static int gear(int vis){u64 empty=(u64)(B+0xab31898);u8*p;int w0=who(&p);if(w0<0)return w0;P w=F(0x5de2d00,P,void)();Ref r;memset(&r,0,sizeof r);F(0x914100,P,Ref*,P,P,u32)(&r,p+0x68,w,*(u32*)(p+0x98));
 int ok=F(0x11be70,u8,Ref*,u64*,u32)(&r,&slot,(u32)vis);if((u64)r.ent!=empty&&r.ent)__atomic_fetch_add(r.ent+1,0xffffffff00000000ull,__ATOMIC_SEQ_CST);return ok;}
// The smooth way: the hood stays on, only its "hidden" mark is set, with the game's own function for that. Nothing is rebuilt, so cape and pose go on.
// Under a hood Naoe wears a short fringe and her full hair is marked hidden; both are always there, so they are swapped along.
#define PIECE 0x90cd048u
#define SETHIDDEN F(0x3fa3750,void,u8*,u32)
static const u64 HOODS[]={0x25d0a17a042ull,0x25d0a17a051ull,0x23885a1a63dull,0x23885a1d9f7ull,0x242ea0cbab8ull,0x242ea0cd227ull,0x25d0a1900b0ull}; enum{FRINGE=0,FULL=1};
static const u64 HAIR[3]={0x2031fe438f6ull,0x20263ffa09full,0x25a8f70fe3full}; // the last one is the fringe under Edward's hood
#define SLIM 0x25d0a17a8a0ull
static int lowered(u64 id){return id==0x25d0a17a800ull||id==0x25d0a17a820ull||id==0x25d0a17a840ull||id==0x25d0a17a860ull||id==0x25d0a17a880ull||id==0x25d0a190300ull;} // own pieces: the hood lying on her shoulders (Edward, white, black; white and black once more for other robes), worn together with the raised one
// the hood on its way over her head: seven own pieces, shown one after the other while her hands pull (Edward's hood, and the wide one in white and in black)
#define STEPS 19
static const u64 WAYS[4]={0x25d0a17a900ull,0x25d0a17ac00ull,0x25d0a17b000ull,0x25d0a190400ull}; // Edward's, white, black, Altair's
static int onway(u64 id){for(int f=0;f<4;f++){u64 k=id-WAYS[f];if(k<0x20*STEPS&&!(k&31))return (int)(k>>5)+f*STEPS;}return -1;}
typedef struct{u8*hood[4];int n;u8*low;u8*hair[2];u8*ent;u8*mid[STEPS];int mids,kind;u8*slim;}Parts; // slim: own copy of the fringe for the wide hood, drawn in at the back, so nothing comes through the cloth when she moves
static int parts(Parts*o){memset(o,0,sizeof*o);u8*p;if(who(&p)<0)return 0;u8**h=*(u8***)(p+0x88);if(!h)return 0;u8*ent=*h;if(!ent||*(u64*)ent!=(u64)(B+0x8f7eed8))return 0;o->ent=ent;u8*g=*(u8**)(ent+0x198);if(!g)return 0;
 u32 n=g[0x150];u8**c=(u8**)(g+0x1c0)+n;for(u32 i=0;i<n;i++){u8*q=c[i];if(!q||*(u64*)q!=(u64)(B+0x90cd048)||!*(P*)(q+0xd0))continue;u8*f=*(u8**)(q+0xc8);if(!f)continue;u64 id=*(u64*)(f+0x10);
  for(u32 k=0;k<sizeof HOODS/8;k++)if(id==HOODS[k]&&o->n<4)o->hood[o->n++]=q;if(lowered(id))o->low=q;if(id==SLIM)o->slim=q;int w=onway(id);if(w>=0){int f=w/STEPS;w%=STEPS;if(!o->mid[w]){o->mid[w]=q;o->mids++;o->kind=f==3?2:f?1:0;}}for(int k=0;k<3;k++)if(id==HAIR[k])o->hair[k==2?FRINGE:k]=q;}return 1;}
#define MARK(q) (*(u32*)((q)+0xe8))
static u8*slept; // the game's own fringe, put to sleep because the slim one is worn instead
static void fringe(Parts*o,int on){u8*s=o->hair[FRINGE];if(o->slim){SETHIDDEN(o->slim,(u32)!on);if(s){SETHIDDEN(s,1);slept=s;}}else if(s)SETHIDDEN(s,(u32)!on);}
static void smooth(Parts*o,int hide){for(int i=0;i<o->n;i++)SETHIDDEN(o->hood[i],(u32)hide);if(o->low)SETHIDDEN(o->low,(u32)!hide);u8*s=o->hair[FRINGE],*f=o->hair[FULL];if(!f||(s&&MARK(s)&1))return;
 if(MARK(f)&1)MARK(f)=(MARK(f)&~1u)|2;fringe(o,!hide);SETHIDDEN(f,(u32)!hide);}
static void see(u8*q,int on){if(q&&((MARK(q)&2)!=0)==(on!=0))SETHIDDEN(q,(u32)!on);}
// place 0 = lying on her shoulders, 1..STEPS = on its way, STEPS+1 = up. The steps have extra room for her full hair, so it changes only when the hood is over her forehead
static volatile struct{char mark[16];float at[STEPS+2];int hair[3];u32 shown[STEPS+2];}WAY={"EdgerunnerWayT1",{0.0769f,0.1538f,0.2069f,0.2600f,0.3131f,0.3662f,0.4192f,0.4731f,0.5262f,0.5792f,0.6323f,0.6808f,0.7192f,0.7538f,0.7885f,0.8231f,0.8577f,0.8923f,0.9269f,0.9615f,1.0000f},{11,11,11},{0}};
// running or riding blows her long hair back, right through any hood: then it changes as soon as the hood hides it from behind. Standing or walking it waits until the hood is over her forehead
static volatile struct{char mark[16];int hair[3];float from,speed;float was[2];}RUN={"EdgerunnerRunsT1",{7,7,7},2.6f,0,{0,0}};
// black and white hood: where the camera is. From behind the hair changes as soon as the hood covers it (else wind blows it through the cloth), from the front only when the hood is over her forehead. Edward's hood keeps its own rule
static volatile struct{char mark[16];int hair;float from;int behind;}VIEW={"EdgerunnerViewT1",4,-.15f,0};
static int behind(u8*ent){float*c=(float*)(B+0xb0a3520),*p=(float*)(ent+0x50),*f=(float*)(ent+0x30);float x=c[0]-p[0],y=c[1]-p[1],d=x*x+y*y;if(!(d>.09f&&d<400.f))return 0;V q={x,y,0};return (x*f[0]+y*f[1])/len(q)<VIEW.from;}
static int way_fast; static void run_start(u8*ent){RUN.was[0]=*(float*)(ent+0x50);RUN.was[1]=*(float*)(ent+0x54);}
static void run_look(u8*ent){float t=clock_(),x=*(float*)(ent+0x50)-RUN.was[0],y=*(float*)(ent+0x54)-RUN.was[1],v=0;if(t>.1f&&t<3){V d={x,y,0};v=len(d)/t;}RUN.speed=v;way_fast=v>RUN.from&&v<40;VIEW.behind=behind(ent);}
static int hair_at(Parts*o){int h=way_fast&&!T.mode?RUN.hair[o->kind]:WAY.hair[o->kind];if(T.mode)VIEW.behind=behind(o->ent);return o->kind&&VIEW.behind&&VIEW.hair<h?VIEW.hair:h;}
static void stage(Parts*o,int k){see(k==0?o->low:k>STEPS?o->hood[0]:o->mid[k-1],1);see(o->low,k==0);for(int i=0;i<STEPS;i++)see(o->mid[i],k==i+1);for(int i=0;i<o->n;i++)see(o->hood[i],k>STEPS);WAY.shown[k]++;
 u8*s=o->hair[FRINGE],*f=o->hair[FULL];int full=k<hair_at(o);if(!f||(s&&MARK(s)&1))return;if(MARK(f)&1)MARK(f)=(MARK(f)&~1u)|2;if(o->slim){see(o->slim,!full);if(s){see(s,0);slept=s;}}else see(s,!full);see(f,full);}
static int place_at(float t,int up){const volatile float*k=up?T.up:T.down;float c=cloth_c(t,up);(void)k;int b=0;float d=9;for(int i=0;i<STEPS+2;i++){float x=c-WAY.at[i];if(x<0)x=-x;if(x<d){d=x;b=i;}}return b;}
static int way_on,way_up,way_test;
static int filter(P x){say("stopped: the game reported an error (%x) inside the hood change",(u64)**(u32**)x,0,0);return 1;}
static volatile int hid; static u64 gone;
static void toggle(void){__try{Parts o;if(parts(&o)&&o.n){hid=!(MARK(o.hood[0])&2);smooth(&o,hid);say("key: hood %s (%u)",(u64)(hid?"down":"up"),T.st,0);return;}
 int a=gear(0),b=9;if(a==0)b=gear(1);if(o.hair[FULL])hid=0;say("key, old way: hide %d show %d",(u64)a,(u64)b,0);}__except(filter(_exception_info())){broken=1;}}
// Changing clothes: once the new pieces are loaded the game shows them ALL, also the own ones that have to stay hidden (lowered hood, slim fringe, the steps on the way),
// on the Naoe being played and on the one in the inventory. So every Naoe is remembered when her pieces are made, and the own ones are hidden again as soon as the game has shown them.
#define FIGS 8
static u8*volatile figs[FIGS]; static volatile u32 fign; // every Naoe seen so far (world, inventory, menus)
static int ours(u64 id){return lowered(id)||id==SLIM||onway(id)>=0;}
static int naoes(u64 id){for(u32 k=0;k<sizeof HOODS/8;k++)if(id==HOODS[k])return 1;return ours(id)||id==HAIR[0]||id==HAIR[1]||id==HAIR[2];}
static void remember(u8*e){if(!e||*(u64*)e!=(u64)(B+0x8f7eed8))return;for(int i=0;i<FIGS;i++)if(figs[i]==e)return;__atomic_store_n(&figs[__atomic_fetch_add(&fign,1,__ATOMIC_SEQ_CST)%FIGS],e,__ATOMIC_SEQ_CST);}
static int peek(u64 a,void*o,u64 n){u64 g=0;return a>0x10000&&ReadProcessMemory(ME,(P)a,o,n,&g)&&g==n;}
// one figure that is not the one being played: none of the own pieces may be seen there. Every read is checked, the figure can be gone any time. -1 = gone
static int tidy(u8*e){static u64 list[255];u64 v=0,g=0;u8 n=0;int again=0;if(!peek((u64)e,&v,8)||v!=(u64)(B+0x8f7eed8))return -1;if(!peek((u64)e+0x198,&g,8)||!g||!peek(g+0x150,&n,1)||!n||!peek(g+0x1c0+8*(u64)n,list,8*(u64)n))return 0;
 for(u32 i=0;i<n;i++){u8 b[0xec];u64 id=0;if(!list[i]||!peek(list[i],b,sizeof b)||*(u64*)b!=(u64)(B+PIECE)||!*(u64*)(b+0xd0)||(*(u32*)(b+0xe8)&2))continue;if(!peek(*(u64*)(b+0xc8)+0x10,&id,8)||!ours(id))continue;SETHIDDEN((u8*)list[i],1);again++;}return again;}
static void guard(void){__try{Parts o;int ok=parts(&o),again=0;
 for(int i=0;i<FIGS;i++){u8*e=figs[i];if(!e||(ok&&e==o.ent))continue;int k=tidy(e);if(k<0)figs[i]=0;else again+=k;}
 if(ok&&o.n&&!way_on&&!way_test&&!T.mode){for(int i=0;i<STEPS;i++)if(o.mid[i]&&!(MARK(o.mid[i])&3)){SETHIDDEN(o.mid[i],1);again++;}
  u8*c=o.slim?o.slim:o.hair[FRINGE],*f=o.hair[FULL];if(!hid&&o.low&&c&&f&&!(MARK(o.hood[0])&3)&&!(MARK(c)&3)&&!(MARK(f)&3)){SETHIDDEN(f,1);again++;}} // her full hair does not belong under the hood either
 if(again)say("%u own pieces were shown by the game, hidden again",(u64)again,0,0);}__except(filter(_exception_info())){broken=1;}}
// the game puts Naoe together anew after loading or changing clothes: take the hood down again if it was down
static void keep(void){__try{Parts o;if(!parts(&o)||!o.hair[FULL]){gone=0;return;}{u8*s=o.hair[FRINGE];if(s&&s==slept&&!o.slim){slept=0;if(MARK(o.hair[FULL])&3)see(s,1);}
 if(o.slim&&s&&!hid&&o.n&&!(MARK(o.hood[0])&3)&&!(MARK(s)&1)&&((MARK(o.slim)&2)||!(MARK(s)&2)))fringe(&o,1);}if(o.low&&o.n&&!hid){if(!(MARK(o.low)&3))SETHIDDEN(o.low,1);return;}if(!hid)return;if(o.low&&(MARK(o.low)&3)){smooth(&o,1);return;}if(!o.n){u64 t=GetTickCount64();if(!gone)gone=t;else if(t-gone>3000){hid=0;gone=0;}return;}gone=0;u8*s=o.hair[FRINGE];if(!(MARK(o.hood[0])&2)||(MARK(o.hair[FULL])&3)||(s&&!(MARK(s)&3)))smooth(&o,1);}__except(filter(_exception_info())){broken=1;}}
// the key: hands first, the hood changes under them; with busy hands (weapon, climbing, swimming) nothing happens. Arms=Off: the hood just switches, always
static int arms_wish=1; static u32 look;
// twice a second: which Naoe is the one being played? Her hands are then watched
static void whois(void){__try{Parts o;u8*e=parts(&o)?o.ent:0;if(e!=A.seen)T.busy=0;A.seen=e;}__except(filter(_exception_info())){A.seen=0;}}
static int still(void){__try{if(A.ent&&taken(A.ent)){A.stop=1;return -1;}}__except(filter(_exception_info())){}return 1;} // a weapon drawn while the arms were on their way
static int way_ready(void);
static void begin(void){int go=0;if(!arms_idle()){if(!A.want||clock_()>.3f)A.again=1;return;}if(!arms_wish){toggle();return;}__try{Parts o;int ok=parts(&o);if(o.ent&&taken(o.ent)){go=1;say("key: hands busy, nothing changed (%u)",T.st,0,0);}else if(ok&&o.n){go=1;run_start(o.ent);if(!arms_start(o.ent,(MARK(o.hood[0])&2)!=0))say("key: her arms cannot be moved now, nothing changed",0,0,0);else A.grab=way_ready();}else if(o.ent&&T.busy&&A.seen==o.ent){go=1;say("key: hands busy, nothing changed (%u)",T.st,0,0);}}__except(filter(_exception_info())){go=0;}if(!go)toggle();}
static int way_ready(void){__try{Parts o;if(!(parts(&o)&&o.n&&o.low&&o.mids==STEPS&&o.hair[FULL]))return 0;KIND=o.kind;return 1;}__except(filter(_exception_info())){}return 0;}
static void way_begin(void){__try{if(A.ent)run_look(A.ent);}__except(filter(_exception_info())){way_fast=0;}way_on=1;A.c=cloth_c(clock_(),A.up);A.live=1;way_up=A.up;hid=!A.up;say("key: hood goes %s (%u), speed %u cm a second",(u64)(hid?"down":"up"),T.st,(u64)(RUN.speed*100));}
static void way_go(void){__try{Parts o;if(!parts(&o)||!o.n||!o.low||o.mids!=STEPS){way_on=way_test=0;return;}if(T.mode){way_test=1;stage(&o,place_at(T.at,T.mode==1));return;}if(way_test){way_test=0;stage(&o,hid?0:STEPS+1);return;}
 float t=clock_();A.c=cloth_c(t,way_up);if(t>=way_to(way_up)){way_on=0;stage(&o,hid?0:STEPS+1);}else stage(&o,place_at(t,way_up));}__except(filter(_exception_info())){broken=1;way_on=0;}}
static void (*leave)(P);
static void hook(P cs){int now=0,k=0,k2=0,atsite=0;{u32 r=(u32)((u8*)__builtin_return_address(0)-B);if(r==SITE&&!broken){now=__atomic_exchange_n(&pending,0,__ATOMIC_SEQ_CST);k=1;atsite=1;}}
 leave(cs);if(atsite)guard();if(atsite&&look){look=0;whois();}if(now&&now!=2)begin();else if(now==2)toggle();else if(A.want&&atsite&&(k2=arms_flip(way_ready()))){if(k2>0)k2=still();if(k2>0&&way_ready())way_begin();else if(k2>0)toggle();else say("key: hands busy, nothing changed (%u)",T.st,0,0);}else if(atsite&&A.again&&arms_idle()){A.again=0;begin();}else if(atsite&&(way_on||way_test||T.mode))way_go();else if(k)keep();}
// looks for the entry of the headgear slot (number 0x1ffe3f58b3b) in the game's list of loaded things
static int slotok(u64 s){u64 v[3];u64 g;return s&&ReadProcessMemory(ME,(P)s,v,24,&g)&&g==24&&v[2]==0x1ffe3f58b3bull&&v[0]>0x10000&&(v[1]&0x80000000u);}
static int findslot(void){if(slotok(slot))return 1;static u8*buf;if(!buf)buf=VirtualAlloc(0,1<<20,0x3000,4);u64 a=0x10000,m[6];u64 t=GetTickCount64();while(VirtualQuery((P)a,m,48)==48){u64 b=m[0],n=m[3];u32 st=(u32)m[4],pr=(u32)(m[4]>>32),ty=(u32)m[5];
  if(st==0x1000&&pr==4&&ty==0x20000&&(u8*)b!=buf)for(u64 o=0;o<n;o+=1<<20){u64 k=n-o<(1<<20)?n-o:1<<20,g=0;if(!ReadProcessMemory(ME,(P)(b+o),buf,k,&g))continue;for(u64 i=16;i+8<=g;i+=8)if(*(u64*)(buf+i)==0x1ffe3f58b3bull&&slotok(b+o+i-16)){slot=b+o+i-16;say("hood slot found after %u ms",GetTickCount64()-t,0,0);return 1;}}
  if(b+n<=a)break;a=b+n;}say("hood slot not there (%u ms)",GetTickCount64()-t,0,0);return 0;}
static int mine(void){u32 p=0;GetWindowThreadProcessId(GetForegroundWindow(),&p);return p==GetCurrentProcessId();}
static u32 num(const char*s){u32 v=0;if(s[0]=='0'&&(s[1]|32)=='x'){for(s+=2;;s++){u32 c=*s|32;if(c>='0'&&c<='9')v=v*16+c-'0';else if(c>='a'&&c<='f')v=v*16+c-'a'+10;else return v;}}while(*s>='0'&&*s<='9')v=v*10+*s++-'0';return v;}
static int taps=0; // DoubleTap=R3 in the .ini
static void config(void){char f[700],t[2048];u32 n=0;wsprintfA(f,"%sEdgerunnerHood.ini",dir);P h=CreateFileA(f,0x80000000,3,0,3,0,0);if(h!=ME){ReadFile(h,t,2047,&n,0);CloseHandle(h);}t[n]=0;nkeys=0;
 for(char*s=t;*s;){if(s[0]=='K'&&s[1]=='e'&&s[2]=='y'){while(*s&&*s!='='&&*s!='\n')s++;if(*s=='=')s++;while(*s==' ')s++;if(nkeys<8&&(*s>='0'&&*s<='9'))keys[nkeys++]=num(s);else if(nkeys<8&&(*s|32)>='a'&&(*s|32)<='z'&&(u8)s[1]<=' ')keys[nkeys++]=(u32)(*s&~32);}else if(s[0]=='D'&&s[1]=='o'&&s[2]=='u'){while(*s&&*s!='='&&*s!='\n')s++;if(*s=='=')s++;while(*s==' ')s++;taps=(s[0]|32)=='r'&&s[1]=='3';}else if(s[0]=='A'&&s[1]=='r'&&s[2]=='m'){while(*s&&*s!='='&&*s!='\n')s++;if(*s=='=')s++;while(*s==' ')s++;arms_wish=!(s[0]=='0'||((s[0]|32)=='o'&&(s[1]|32)=='f'));}else if(s[0]=='F'&&s[1]=='a'&&s[2]=='c'){while(*s&&*s!='='&&*s!='\n')s++;if(*s=='=')s++;while(*s==' ')s++;face_level(s[0],s[1]);}else if(s[0]=='B'&&s[1]=='u'&&s[2]=='t'){while(*s&&*s!='='&&*s!='\n')s++;if(*s=='=')s++;while(*s==' ')s++;pics=(s[0]=='P'&&s[1]=='S')?(s[2]=='4'?1:6):s[0]=='X'?0:-1;}while(*s&&*s!='\n')s++;if(*s)s++;}
 if(!nkeys){keys[0]=0x69;keys[1]=0x21;nkeys=2;}}
// button pictures while a controller is in use: 6 PS5, 1 PS4, 0 Xbox, -1 as the game wants
static void pictures(void){static int told;u64 o=0,g;int now;if(pics<0)return;if(!ReadProcessMemory(ME,B+0xb451ec8,&o,8,&g)||o<0x10000)return;if(!ReadProcessMemory(ME,(P)(o+0x2d4),&now,4,&g)||now==pics)return;
 if(now<-1||now>8){if(!told)say("button pictures: unexpected number %u, left alone",(u32)now,0,0);told=1;pics=-1;return;}if(!WriteProcessMemory(ME,(P)(o+0x2d4),&pics,4,&g))return;if(!told)say("button pictures: %u (6 PS5, 1 PS4, 0 Xbox)",(u32)pics,0,0);told=1;}
// the drawn controller in Options > Controls: list "controller type -> drawing" (1 Xbox, 2 PlayStation); type 0 is what Steam pretends to be
static void drawing(void){if(pics!=6&&pics!=1)return;u32 t[2]={0x91c11c4,0x91c11dc};for(int i=0;i<2;i++){int*p=(int*)(B+t[i]);u32 old;if(p[0]==1&&p[1]==2&&p[4]==2&&VirtualProtect(p,4,4,&old)){p[0]=2;VirtualProtect(p,4,old,&old);}else say("drawn controller: list %u is different, left alone",(u64)i,0,0);}}
// the hood key belongs to the hood only: its messages are emptied before the game reads them. Otherwise every press flips the game from controller to keyboard.
typedef struct{P win;u32 msg;u64 w;long long l;u32 time;int x,y;}Msg; static volatile u32 ate_win,ate_raw; static P eye; static u32 eye_on;
// letters belong to the hood only while the world runs: in menus (T = Store) and where text is typed they stay the game's
static int world(void){return GetTickCount64()-world_beat<250;}
static int letter(u32 k){return k>='A'&&k<='Z';}
static u8 held[256]; // what was taken from the game when it went down is also taken when it comes up, never half a key press
static int isours(u32 vk,int up){vk&=255;for(u32 i=0;i<nkeys;i++)if(keys[i]==vk){if(!letter(vk))return 1;if(up)return held[vk];return held[vk]=(u8)world();}return 0;}
static long long __stdcall blind(int code,u64 w,Msg*m){if(code==0&&m){if(m->msg>=0x100&&m->msg<=0x105&&m->msg!=0x102&&m->msg!=0x103){if(isours((u32)m->w&255,m->msg==0x101||m->msg==0x105)){m->msg=0;m->w=0;m->l=0;ate_win++;}}
  else if(m->msg==0xff){u8 r[256];u32 n=sizeof r;u32 g=GetRawInputData((P)m->l,0x10000003,r,&n,24);if(g!=(u32)-1&&g>=40&&*(u32*)r==1&&isours(*(u16*)(r+30),*(u16*)(r+26)&1)){m->msg=0;m->w=0;m->l=0;ate_raw++;}}}
 return CallNextHookEx(eye,code,w,(long long)m);}
static void watch_keys(void){u32 p=0,t;P f=GetForegroundWindow();if(!f)return;t=GetWindowThreadProcessId(f,&p);if(p!=GetCurrentProcessId()||t==eye_on)return;P n=SetWindowsHookExA(3,(P)blind,0,t);if(!n){static int told;if(!told)say("hood key: could not hide it from the game",0,0,0);told=1;return;}if(eye)UnhookWindowsHookEx(eye);eye=n;eye_on=t;say("hood key: the game does not see it any more (thread %u)",t,0,0);}
// two short taps on the right stick (R3). Tap and hold stays Eagle Vision, together with L3 it stays Photo Mode
typedef u32 (*FX)(u32,P); static FX xget;
static int r3(void){static u32 miss[4],t;t++;int r=0;for(u32 i=0;i<4;i++){if(miss[i]&&(t+i*61)%250)continue;u32 s[4];if(xget(i,s)){miss[i]=1;continue;}miss[i]=0;u32 b=s[1]&0xffff;if(b&0x80)r|=(b&~0x80u)?2:1;else if(b&0x40)r|=2;}return r;} // 1 = R3 alone, 2 = with other buttons
static int tapped(void){static int down,n,bad;static u64 at,up;if(!xget)return 0;int r=r3();u64 t=GetTickCount64();if(r&2)bad=1;
 if((r&1)&&!down){down=1;if(t-up>300)n=0;at=t;}
 else if(!r&&down){down=0;up=t;if(bad||t-at>250||!world())n=0;else n++;bad=0;if(n==2){n=0;return 1;}}
 else if(!r)bad=0;return 0;}
static int saved;
static void state(int write){char f[700],c='0';u32 n;wsprintfA(f,"%sEdgerunnerHood.state",dir);P h=CreateFileA(f,write?0x40000000:0x80000000,3,0,write?2:3,0,0);if(h==ME)return;if(write){saved=hid;c=(char)('0'+saved);WriteFile(h,&c,1,&n,0);}else{ReadFile(h,&c,1,&n,0);saved=hid=c=='1';}CloseHandle(h);}
// every new piece of clothing passes entry 60 of its class once it is complete and has an owner; the lowered hood starts hidden there,
// so figures this plugin does not reach (inventory, menus) never wear both hoods. keep() shows it on the Naoe being played.
static u64 (*ready_)(u8*,u64,u64,u64);
static void newpiece(u8*q){__try{u8*f=*(u8**)(q+0xc8);if((u64)f<=0x100000)return;u64 id=*(u64*)(f+0x10);if(!naoes(id))return;if(ours(id)&&!(MARK(q)&2))SETHIDDEN(q,1);remember(*(u8**)(q+0x18));}__except(1){}}
static u64 ready60(u8*q,u64 a,u64 b,u64 c){if(q&&!broken)newpiece(q);return ready_(q,a,b,c);}
static void start_hidden(void){u64*t=(u64*)(B+PIECE)+60;u32 old;if(*t!=(u64)(B+0x574c660)){say("parts class: entry 60 is different, left alone",0,0,0);return;}ready_=(void*)*t;if(!VirtualProtect(t,8,4,&old))return;__atomic_store_n(t,(u64)ready60,__ATOMIC_SEQ_CST);VirtualProtect(t,8,old,&old);}
#ifdef SPY
// measuring only: numpad 0 writes all blocks of the played Naoe into spy-N.bin (class, address, 0x800 bytes each)
static void spyall(void){static int n;u8*e=A.seen;if(!e)return;char f[700];wsprintfA(f,"%sspy-%d.bin",dir,n++);P h=CreateFileA(f,0x40000000,3,0,2,0,0);if(h==ME)return;static u8 b[0x810];u64 g;u8**c=0;u16 k=0;u32 w;
 ReadProcessMemory(ME,e+0x13c,&c,8,&g);ReadProcessMemory(ME,e+0x144,&k,2,&g);k&=0x3fff;if(k>200)k=200;for(u32 i=0;i<k;i++){u8*p=0;if(!ReadProcessMemory(ME,c+i,&p,8,&g)||!p)continue;for(u32 j=0;j<0x810;j++)b[j]=0;
  for(u32 o=0;o<0x800;o+=0x100)if(!ReadProcessMemory(ME,p+o,b+16+o,0x100,&g))break;*(u64*)b=*(u64*)(b+16)-(u64)B;*(u64*)(b+8)=(u64)p;WriteFile(h,b,0x810,&w,0);}CloseHandle(h);say("spy %d: %d blocks",n-1,k,0);}
#endif
static u32 __stdcall work(P x){(void)x;u32 pe=*(u32*)(B+0x3c);u32 st=*(u32*)(B+pe+8);if(st!=BUILD){say("other game version (%u), made for %u: does nothing",st,BUILD,0);return 0;}
 state(0);Sleep(6000);P*iat=(P*)(B+0x9e871e0);u32 old;leave=(void(*)(P))*iat;if(!leave)return 0;if(!VirtualProtect(iat,8,4,&old)){say("not allowed",0,0,0);return 0;}__atomic_store_n(iat,(P)hook,__ATOMIC_SEQ_CST);VirtualProtect(iat,8,old,&old);say("ready, %u keys, first %x",nkeys,keys[0],0);
 if(taps){P xi=LoadLibraryA("xinput1_4.dll");xget=xi?(FX)GetProcAddress(xi,"XInputGetState"):0;say(xget?"double tap on R3: on":"double tap on R3: controller cannot be read",0,0,0);}
 start_hidden();if(!arms_on())say("arms: not possible with this game version",0,0,0);else if(hook_bad)say("arms: rider step looks different, only the late repair",0,0,0);drawing();int was=1;u64 last=0;u32 tick=0;for(;;){Sleep(8);
#ifdef TRACE
 if(!A.run&&tr_n)tr_dump();
#endif
#ifdef MEASURE
 if(!A.run&&mz_n){say("AB start %d repaired in time %d, repaired late %d",T.starts,upd_n+post_n,late_n);say("AB   in the update %d, before the drawing %d, riding %d",upd_n,post_n,A.one);upd_n=post_n=late_n=0;mz_dump();}
#endif
#ifdef SPY
 {static int z;int y=((GetAsyncKeyState(0x60)|GetAsyncKeyState(0x2d)|GetAsyncKeyState(0x78))&0x8000)!=0;if(y&&!z)spyall();z=y;}
#endif
 if(!(tick++&63)){look=1;pictures();watch_keys();if(hid!=saved)state(1);}int d=0;for(u32 i=0;i<nkeys;i++)if((GetAsyncKeyState((int)keys[i])&0x8000)&&(was||!letter(keys[i])||world()))d=1;int two=taps&&tapped();if(((d&&!was)||two)&&!broken&&mine()&&GetTickCount64()-last>120){last=GetTickCount64();if(findslot()){__atomic_store_n(&pending,1,__ATOMIC_SEQ_CST);for(int i=0;i<125&&pending;i++)Sleep(8);if(__atomic_exchange_n(&pending,0,__ATOMIC_SEQ_CST))say("key: no good moment within a second",0,0,0);}}was=d;}}
int __stdcall DllMain(P h,u32 why,P r){(void)r;if(why!=1)return 1;B=(u8*)GetModuleHandleA(0);u32 n=GetModuleFileNameA(h,dir,599);while(n&&dir[n-1]!='\\')n--;dir[n]=0;char f[700];wsprintfA(f,"%sEdgerunnerHood.log",dir);logf=CreateFileA(f,0x40000000,3,0,2,0,0);config();CreateThread(0,0,(P)work,0,0,0);return 1;}
