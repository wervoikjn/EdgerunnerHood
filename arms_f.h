// Naoe's arms: for about a second both hands go to the hood, slide along the head and come back down.
// Only the finished pose of the current picture is changed, right after the game's own "UpdateIK"; the game's animation goes on underneath.
int _fltused=1; typedef struct{float x,y,z,w;}V; typedef struct{V p,r;}Bone;
API int QueryPerformanceCounter(u64*); API int QueryPerformanceFrequency(u64*);
static float sq(float v){__asm__("sqrtss %1,%0":"=x"(v):"x"(v));return v;}
static double fn1(int cosine,double x){double x2=x*x;return cosine?1-x2/2*(1-x2/12*(1-x2/30*(1-x2/56))):x*(1-x2/6*(1-x2/20*(1-x2/42*(1-x2/72))));} // small angles only (below 90 degrees)
static V v3(float x,float y,float z){V r={x,y,z,0};return r;}
static V add(V a,V b){return v3(a.x+b.x,a.y+b.y,a.z+b.z);} static V sub(V a,V b){return v3(a.x-b.x,a.y-b.y,a.z-b.z);} static V sc(V a,float k){return v3(a.x*k,a.y*k,a.z*k);}
static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} static V cross(V a,V b){return v3(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static float len(V a){return sq(dot(a,a));} static V unit(V a){float l=len(a);return l>1e-6f?sc(a,1/l):a;} static V mix(V a,V b,float t){return add(a,sc(sub(b,a),t));}
static V mul(V a,V b){V r={a.w*b.x+a.x*b.w+a.y*b.z-a.z*b.y,a.w*b.y-a.x*b.z+a.y*b.w+a.z*b.x,a.w*b.z+a.x*b.y-a.y*b.x+a.z*b.w,a.w*b.w-a.x*b.x-a.y*b.y-a.z*b.z};return r;}
static V con(V q){V r={-q.x,-q.y,-q.z,q.w};return r;}
static V nq(V q){float l=1/sq(q.x*q.x+q.y*q.y+q.z*q.z+q.w*q.w);V r={q.x*l,q.y*l,q.z*l,q.w*l};return r;}
static V rot(V q,V p){V a=v3(q.x,q.y,q.z);V t=sc(cross(a,p),2);return add(add(p,sc(t,q.w)),cross(a,t));}
static V slerp(V a,V b,float t){float d=a.x*b.x+a.y*b.y+a.z*b.z+a.w*b.w,s=d<0?-1:1;V r={a.x+(b.x*s-a.x)*t,a.y+(b.y*s-a.y)*t,a.z+(b.z*s-a.z)*t,a.w+(b.w*s-a.w)*t};
 // even speed: a small correction to the straight mix
 (void)d;return nq(r);}
static V axis(V a,float rad){float h=rad/2;float s=(float)fn1(0,h);V r={a.x*s,a.y*s,a.z*s,(float)fn1(1,h)};return r;}
static V frame(V x,V y,V z){float m00=x.x,m11=y.y,m22=z.z,t=m00+m11+m22;V q;if(t>0){float s=sq(t+1)*2;q.w=s/4;q.x=(y.z-z.y)/s;q.y=(z.x-x.z)/s;q.z=(x.y-y.x)/s;}
 else if(m00>m11&&m00>m22){float s=sq(1+m00-m11-m22)*2;q.w=(y.z-z.y)/s;q.x=s/4;q.y=(y.x+x.y)/s;q.z=(z.x+x.z)/s;}
 else if(m11>m22){float s=sq(1+m11-m00-m22)*2;q.w=(z.x-x.z)/s;q.x=(y.x+x.y)/s;q.y=s/4;q.z=(z.y+y.z)/s;}
 else{float s=sq(1+m22-m00-m11)*2;q.w=(x.y-y.x)/s;q.x=(z.x+x.z)/s;q.y=(z.y+y.z)/s;q.z=s/4;}return nq(q);}
static float ease(float t){if(t<=0)return 0;if(t>=1)return 1;return t*t*t*(t*(t*6-15)+10);}
// ---- all numbers of the movement; can be changed from outside while testing. Points in the head's own directions: x up, y forward, z out to the side
enum{BRIM,NAPE,OVER};
static volatile struct{char mark[16];u32 mode;float at;float up[6],down[6]; // times: hands arrive, start sliding, end of sliding, start leaving, back, hood changes
 V tip[3],fin[2],palm[2],pole[2];float clav,nod,late,grip,open,bulgef,bulgeo,tipx,tipy;u64 frames,err,starts;u8*ent;float now;float fist,high,flat;float m[4];u32 busy,instant;float hold,since[3];u32 watched;u32 one,blocked,st;float onez,onex,oney,air;}T={"EdgerunnerArmsT4",0,0,
 {.62f,.66f,1.03f,1.15f,1.65f,.84f},{.51f,.52f,.82f,.66f,1.25f,.64f},
 {{.145f,.13f,.06f},{-.035f,-.10f,.095f},{.165f,.03f,.14f}},{{.80f,-.05f,-.55f},{-.05f,-.80f,-.55f}},{{-.45f,-.70f,-.55f},{-.10f,.50f,-.85f}},{{-.6f,.4f,.7f},{-.6f,.35f,.8f}},
 .24f,.10f,.035f,.75f,.20f,.15f,.14f,.145f,.03f,0,0,0,0,0,2.1f,-.17f,.35f,{0},0,0,.6f,{0},0,0,0,0,.35f,.02f,0,0};
static struct{u8*ent;u64 t0;int run,up,want,again;u64 now,w0;u8*seen;float sf[2],sh,sd;u32 fresh;float fade,last,air;int stop,one,riding;float pt,pf;int pu,on;V mine;volatile int live,grab;volatile float c;float pc;}A; static double tick;
static float clock_(void){u64 n;QueryPerformanceCounter(&n);return (float)((double)(n-A.t0)*tick);}
enum{CLAV,UPPER,FORE,HAND,TW1,TW2,TW3,TW4,TW5,ELB,F1,F2,F3,F4,F5,F6,F7,F8,F9,F10,F11,F12,TH2,TH3,SIDE};
static const u32 ID[2][SIDE]={{0xb898b609,0xeb830ada,0x89b93a80,0xb675f36c,0xe04c5852,0xb0f6de42,0x794509e8,0x29ff8ff8,0x580a37d9,0xf09b51fa,0x1e679ed0,0x876ecf6a,0xf069fffc,0x911fbacf,0x0816eb75,0x7f11dbe3,0xd34048cf,0x4a491975,0x3d4e29e3,0xf4a6edbc,0x6dafbc06,0x1aa88c90,0xe1fdb016,0x96fa8080},
 {0x63d89144,0x6bb3f727,0x7257a1aa,0x75f94d30,0x2cc1cd06,0,0xb5c89cbc,0,0,0x239551d1,0xfebac1b3,0x67b39009,0x10b4a09f,0x45445772,0xdc4d06c8,0xab4a365e,0xdbf635c5,0x42ff647f,0x35f854e9,0x147bb2df,0x8d72e365,0xfa75d3f3,0x0120ef75,0x07627dfe3}};
static const u32 HEAD=0x07c159a2; static const float SHARE[5]={.5f,.5f,.25f,.25f,.9f};
static u32 find(u8*R,u32 id){if(!id)return 0;u8*t=*(u8**)(R+0x14);u32 n=*(u32*)(R+0x1c)&0x3fffffff;if(!t||!n||n&(n-1))return 0;u32 h=(id>>16^id)*0x85ebca6bu;h=(h>>13^h)*0xc2b2ae35u;h=(h>>16^h)&(n-1);
 for(u32 k=0;k<n;k++,h=(h+1)&(n-1)){u32 v=*(u32*)(t+8*h);if(v==id)return *(u16*)(t+8*h+4);if(v==~0u)return 0;}return 0;}
typedef struct{u8*R;u32 n;u8*info;u32 head,b[2][SIDE];}Map; static Map M; static u8*skel(u8*ent){u32 k=ent[0x179];u8**c=*(u8***)(ent+0x13c);return k==0xff||!c?0:c[k];}
static int map(u8*S){u8*R=*(u8**)(S+0x248);if(!R)return 0;if(M.R==R)return M.n!=0;Map m;memset(&m,0,sizeof m);m.R=R;m.info=*(u8**)(R+0x2034);u32 n=*(u16*)(R+0x2030)&0x3fff;m.head=find(R,HEAD);int ok=m.info&&m.head&&m.head<n;
 for(int s=0;s<2;s++)for(int i=0;i<SIDE;i++){u32 b=find(R,ID[s][i]);if(b>=n)b=0;m.b[s][i]=b;if(i<=HAND&&!b)ok=0;}m.n=ok?n:0;M=m;return ok;}
// a bone gets a new direction; everything that hangs on it comes along (children follow their parent in the list)
static void aim(Bone*g,u32 b,V q){if(!b)return;u32 k=*(u16*)(M.info+10*b+4)&0x7ff;V d=nq(mul(q,con(g[b].r))),o=g[b].p;for(u32 i=b;i<=b+k&&i<M.n;i++){float w=g[i].p.w;g[i].p=add(o,rot(d,sub(g[i].p,o)));g[i].p.w=w;g[i].r=nq(mul(d,g[i].r));}}
static V side(V v,int s){if(s)v.z=-v.z;return v;}
static float twist(V q){return q.w<0?-q.x:q.x;} // of a turn that is mostly about x
#include "grip.h"
#ifndef GFAM
#define GFAM 0
#endif
static volatile int KIND=GFAM; // which hood she wears: 0 Edward's, 1 the wide one of the white and the black outfit
// HOLD: her fingers hold the edge of the hood. c = how far the hood is (0 = on her shoulders, 1 = up). tip: place of the pinch seen from the hand; fin/palm: direction of fingers and palm at nape, over the ear, forehead
static volatile struct{char mark[16];u32 on;float c;float tip[4];float fin[3][4];float palm[3][4];float curl,thumb,out;u32 n;float last[2][3];float ufin[3][4];float upalm[3][4];float utip[4];float uout;float el[2][3][4];float fold;float front;float way[4][4];float drop,drift;}HO={"EdgerunnerHoldT1",1,0,{.108f,.035f,0,0},{{-0.65f,-0.09f,-0.75f},{0.42f,-0.26f,-0.87f},{0.55f,0.00f,-0.83f}},{{-0.71f,0.39f,-0.58f},{-0.01f,-0.53f,-0.85f},{-0.45f,-0.65f,-0.45f}},.75f,.0f,-.006f,0,{{0}},{{-0.43f,-0.33f,-0.84f},{0.09f,-0.34f,-0.94f},{0.62f,-0.25f,-0.74f}},{{-0.63f,-0.10f,-0.77f},{-0.19f,-0.34f,-0.92f},{-0.30f,-0.80f,-0.35f}},{.108f,.035f,0,0},-.006f,{{{-0.15f,0.42f,0.89f},{-0.25f,0.40f,0.88f},{-0.45f,0.33f,0.83f}},{{-0.13f,0.38f,0.92f},{-0.45f,0.47f,0.76f},{-0.81f,0.37f,0.45f}}},.165f,.55f,{{.0f,.25f,-.05f},{.80f,-.10f,-.45f},{-.10f,-.60f,-.75f},{-.90f,-.30f,.20f}},.5f,.04f};
static float slope(float x){if(x<=0)return 0;if(x>=1)return 1;return x*x*(3-2*x);}
// taking it off: at HO.drop of the way she lets go and the hood falls the rest by itself, landing a little harder than it would in her hands
// the road of the hood: 0..1 the rim comes over her head, up to WAYEND the cloth is drawn snug (or, taking it off, loosened first). Places are given divided by WAYEND, like the steps and the edge table
#define WAYEND 1.30f
#define SNUGUP .42f
#define LOOSE .05f
static float way_from(int up){return up?T.up[1]:T.down[1]-LOOSE;}
static float rim(float n){float x=n*WAYEND,h;if(x<=.85f)return x;h=(x-.85f)/.30f;if(h>1)h=1;return .85f+.15f*(2*h-h*h);}
static float road(float t,int up);
static float cloth_c(float t,int up){return road(t,up)/WAYEND;}
static float road_old(float t,int up){const volatile float*k=up?T.up:T.down;float x=(t-k[1])/(k[2]-k[1]),o=HO.drop;if(up)return slope(x);if(x<=o||o>=1)return 1-slope(x);if(x>=1)return 0;
 float u=(x-o)/(1-o),u2=u*u,u3=u2*u,a=slope(o),m=6*o*(1-o)*(1-o);return 1-((2*u3-3*u2+1)*a+(u3-2*u2+u)*m+(3*u2-2*u3)+(u3-u2)*.3f);}
// where her hands are on that way: with the cloth until she lets go, then they only drift on a little; loose: how far the fingers have opened
static float way_to(int up){return up?T.up[1]+(T.up[2]-T.up[1])*.7133f+SNUGUP:T.down[2];}
static float road(float t,int up){if(!up){float x=road_old(t,0);return x+(WAYEND-1)*(1-slope((t-way_from(0))/(3*LOOSE)));}
 float l=T.up[2]-T.up[1],a=.7133f,t0=T.up[1]+a*l,v=slope(a),m=6*a*(1-a)/l*SNUGUP,u=(t-t0)/SNUGUP;if(u<=0)return road_old(t,1);if(u>=1)return WAYEND;float u2=u*u,u3=u2*u;return (2*u3-3*u2+1)*v+(u3-2*u2+u)*m+(3*u2-2*u3)*WAYEND;}
static float hand_c(float t,int up,float c,float*loose){const volatile float*k=T.down;float o=HO.drop,l=k[2]-k[1],r=t-(k[1]+o*l);*loose=0;if(up||o>=1||r<=0)return c;float q=r/.10f;*loose=slope(q);float h=1-slope(o)-6*o*(1-o)/l*r/(1+r/HO.drift);h/=WAYEND;return h>c?h:c;}
static V vk(const volatile float*f){return v3(f[0],f[1],f[2]);}
static V bend(const volatile float(*f)[4],float c){return c<.5f?mix(vk(f[0]),vk(f[1]),c*2):mix(vk(f[1]),vk(f[2]),c*2-1);}
static int edge1(Bone*g,int d,int k,int s,V*o){const volatile Edge*e=&GR.e[KIND][d][k][s];float sum=0;V a=v3(0,0,0);for(int i=0;i<6;i++){float w=e->w[i];if(w<.02f)continue;u32 b=find(M.R,e->id[i]);if(!b||b>=M.n)continue;a=add(a,sc(add(g[b].p,rot(g[b].r,vk(e->p[i]))),w));sum+=w;}if(sum<.3f)return 0;*o=sc(a,1/sum);return 1;}
static int edge(Bone*g,int d,float c,int s,V*o){int k=0;while(k<STAGES-2&&GR.e[0][0][k+1][0].c<c)k++;float a=GR.e[0][0][k][0].c,b=GR.e[0][0][k+1][0].c,t=(c-a)/(b-a);if(t<0)t=0;if(t>1)t=1;V x,y;if(!edge1(g,d,k,s,&x)||!edge1(g,d,k+1,s,&y))return 0;*o=mix(x,y,t);return 1;}
// even turn from a to b, also for big angles
static V turn(V a,V b,float t){V m=slerp(a,b,.5f);return t<.5f?slerp(a,m,t*2):slerp(m,b,t*2-1);}
// her chest: x up, y forward, z to her first side; taken from hips and shoulders, so it does not follow her eyes
static V chest(Bone*g){V a=g[M.b[0][UPPER]].p,b=g[M.b[1][UPPER]].p;V x=unit(sub(sc(add(a,b),.5f),g[1].p)),z=sub(a,b);z=unit(sub(z,sc(x,dot(x,z))));return frame(x,cross(z,x),z);}
static V CH; // chest in this picture, before the collarbones move
// the hand that holds the hood: the finished posture is worked out, then shoulder, elbow and wrist turn there evenly from the game's own pose
static void helpers(Bone*g,u32*b,float in,float cu){V rel=mul(con(g[b[FORE]].r),g[b[HAND]].r);if(rel.w<0){rel.x=-rel.x;rel.y=-rel.y;rel.z=-rel.z;rel.w=-rel.w;}V tw={rel.x,0,0,rel.w};
 if(rel.x*rel.x+rel.w*rel.w>1e-4f){tw=nq(tw);V no={0,0,0,1};for(int i=0;i<5;i++)if(b[TW1+i])aim(g,b[TW1+i],slerp(g[b[TW1+i]].r,mul(g[b[FORE]].r,slerp(no,tw,SHARE[i])),in));}
 if(cu>1)cu=1;if(b[ELB]){float h=sq((1+cu)/2);V half={0,0,sq((1-h)/2),sq((1+h)/2)};aim(g,b[ELB],slerp(g[b[ELB]].r,mul(g[b[FORE]].r,half),in));}}
static void solve(V S,V H,V pl,float a,float f,V*uq,V*fq){ V d=sub(H,S);float D=len(d);V dn=D>1e-3f?sc(d,1/D):rot(CH,v3(1,0,0));float lo=HO.fold,hi=(a+f)*.985f,k=.05f; // never folded or stretched further than a real arm, with a soft limit
 if(D<lo+k){float u=D-(lo-k);D=u<=0?lo:lo+u*u/(4*k);}if(D>hi)D=hi;H=add(S,sc(dn,D));
 pl=unit(sub(pl,sc(dn,dot(pl,dn))));float ca=(a*a+D*D-f*f)/(2*a*D);if(ca>.999f)ca=.999f;if(ca<-.999f)ca=-.999f;V E=add(S,add(sc(dn,a*ca),sc(pl,a*sq(1-ca*ca))));
 V ux=unit(sub(E,S)),fx=unit(sub(H,E));V uy=unit(sub(sc(ux,dot(ux,fx)),fx));V z=cross(ux,uy);*uq=frame(ux,uy,z);*fq=frame(fx,cross(z,fx),z);}
// from a to b, pulled towards m on the way
static V arc(V a,V m,V b,float t){return turn(turn(a,m,t),turn(m,b,t),t);}
static void holdarm(Bone*g,int s,float w,float c,V at,int put_on,float loose){u32*b=M.b[s];if(w<=0)return;V hr=slerp(CH,g[M.head].r,c); // the lowered hood belongs to her chest, the raised one to her head
 V S=g[b[UPPER]].p;float a=len(sub(g[b[FORE]].p,S)),f=len(sub(g[b[HAND]].p,g[b[FORE]].p));
 V x=unit(side(bend(put_on?HO.ufin:HO.fin,c),s)),y=side(bend(put_on?HO.upalm:HO.palm,c),s);const volatile float*tp=put_on?HO.utip:HO.tip;y=unit(sub(y,sc(x,dot(x,y))));V hq=nq(mul(hr,frame(x,y,cross(x,y))));
 V out=rot(hr,side(v3(0,0,1),s));V H=sub(add(at,sc(out,put_on?HO.uout:HO.out)),rot(hq,side(vk(tp),s)));
 V uq,fq;solve(S,H,rot(CH,side(bend(HO.el[put_on?1:0],c),s)),a,f,&uq,&fq);
 V u0=g[b[UPPER]].r,f0=g[b[FORE]].r,h0=g[b[HAND]].r;// on the way: hand in front of the shoulder, elbow low, so the arm stays close to her body
 V mx=unit(side(vk(HO.way[1]),s)),my=side(vk(HO.way[2]),s);my=unit(sub(my,sc(mx,dot(mx,my))));V hm=nq(mul(CH,frame(mx,my,cross(mx,my)))),um,fm;solve(S,add(S,rot(CH,side(vk(HO.way[0]),s))),rot(CH,side(vk(HO.way[3]),s)),a,f,&um,&fm);
 V u1=arc(u0,um,uq,w),f1=nq(mul(u1,arc(mul(con(u0),f0),mul(con(um),fm),mul(con(uq),fq),w))),h1=nq(mul(f1,arc(mul(con(f0),h0),mul(con(fm),hm),mul(con(fq),hq),w)));
 aim(g,b[UPPER],u1);aim(g,b[FORE],f1);aim(g,b[HAND],h1);helpers(g,b,ease(w*2),dot(rot(u1,v3(1,0,0)),rot(f1,v3(1,0,0))));
 float gr=T.open+(HO.curl-T.open)*ease((w-.75f)*4)*(1-loose);for(int i=0;i<12;i++){u32 k=b[F1+i];if(!k)continue;u32 par=*(u16*)(M.info+10*k);V l=mul(con(g[par].r),g[k].r);V to=axis(v3(0,0,1),gr*(i%3==0?.55f:1.f));aim(g,k,mul(g[par].r,slerp(l,to,w)));}}
// w: how far the hands have left the game's own pose (0..1); s: 0 = at the brim, 1 = behind the head
static void arm(Bone*g,int s,float w,float sl,int one,V*hold,int put_on){u32*b=M.b[s];V hp=g[M.head].p,hr=g[M.head].r;if(w<=0)return;
 V foldH=g[b[HAND]].p,foldR=g[b[HAND]].r,oE=g[b[FORE]].p,oS=g[b[UPPER]].p;V orel=mul(con(g[b[FORE]].r),foldR);
 V up=rot(hr,v3(1,0,0)),fw=rot(hr,v3(0,1,0)),out=rot(hr,side(v3(0,0,1),s));
 // collarbone up a little
 V S=g[b[UPPER]].p;float a=len(sub(g[b[FORE]].p,S)),f=len(sub(g[b[HAND]].p,g[b[FORE]].p));
 // where the fingertips and the palm should be
 V p0=T.tip[BRIM],p1=T.tip[NAPE],pm=T.tip[OVER];V tip=add(add(sc(p0,(1-sl)*(1-sl)),sc(pm,2*sl*(1-sl))),sc(p1,sl*sl));if(one){tip.z*=T.onez;tip.x+=T.onex;tip.y+=T.oney*(1-sl);}V q[2];
 for(int i=0;i<2;i++){V x=unit(side(T.fin[i],s)),y=side(T.palm[i],s);y=unit(sub(y,sc(x,dot(x,y))));q[i]=frame(x,y,cross(x,y));}
 V hq=nq(mul(hr,slerp(q[0],q[1],sl)));V H=sub(add(hp,rot(hr,side(tip,s))),rot(hq,v3(T.tipx,T.tipy,0)));
 if(hold){V x=unit(side(bend(put_on?HO.ufin:HO.fin,1-sl),s)),y=side(bend(put_on?HO.upalm:HO.palm,1-sl),s);const volatile float*tp=put_on?HO.utip:HO.tip;y=unit(sub(y,sc(x,dot(x,y))));hq=nq(mul(hr,frame(x,y,cross(x,y))));H=sub(add(*hold,sc(out,put_on?HO.uout:HO.out)),rot(hq,side(vk(tp),s)));}
 float hill=4*w*(1-w);H=add(mix(foldH,H,w),add(sc(fw,T.bulgef*hill),sc(out,T.bulgeo*hill)));hq=slerp(foldR,hq,w);
 // two-bone reach: shoulder and elbow follow
 V d=sub(H,S);float D=len(d),lim=(a+f)*.995f;if(D>lim){d=sc(d,lim/D);D=lim;H=add(S,d);}if(D<.05f)return;V dn=sc(d,1/D);
 V o0=sub(oE,oS);V od=unit(sub(foldH,oS));o0=unit(sub(o0,sc(od,dot(o0,od))));V o1=rot(hr,side(mix(T.pole[0],T.pole[1],sl),s));V pl=mix(o0,unit(o1),w);pl=unit(sub(pl,sc(dn,dot(pl,dn))));
 float ca=(a*a+D*D-f*f)/(2*a*D);if(ca>1)ca=1;if(ca<-1)ca=-1;V E=add(S,add(sc(dn,a*ca),sc(pl,a*sq(1-ca*ca))));
 V ux=unit(sub(E,S)),fx=unit(sub(H,E));V uy=sub(sc(ux,dot(ux,fx)),fx);if(len(uy)<.02f)return;uy=unit(uy);V z=cross(ux,uy);V uq=frame(ux,uy,z),fq=frame(fx,cross(z,fx),z);float in=ease(w*6);
 uq=slerp(g[b[UPPER]].r,uq,in);aim(g,b[UPPER],uq);fq=slerp(g[b[FORE]].r,fq,in);aim(g,b[FORE],fq);aim(g,b[HAND],hq);
 // the helper bones in the sleeve take their share of the wrist's turn
 V rel=mul(con(g[b[FORE]].r),g[b[HAND]].r);if(rel.w<0){rel.x=-rel.x;rel.y=-rel.y;rel.z=-rel.z;rel.w=-rel.w;}V tw={rel.x,0,0,rel.w};if(rel.x*rel.x+rel.w*rel.w>1e-4f){tw=nq(tw);V no={0,0,0,1};(void)orel;for(int i=0;i<5;i++)if(b[TW1+i])aim(g,b[TW1+i],mul(g[b[FORE]].r,slerp(no,tw,SHARE[i])));}
 float cu=dot(ux,fx);if(cu>1)cu=1;if(b[ELB]){float h=sq((1+cu)/2);V half={0,0,sq((1-h)/2),sq((1+h)/2)};aim(g,b[ELB],slerp(g[b[ELB]].r,mul(g[b[FORE]].r,half),in));}
 // fingers: open while reaching, closed around the cloth
 float gr=T.open+((hold?HO.curl:T.grip)-T.open)*ease((w-.75f)*4);for(int i=0;i<12;i++){u32 k=b[F1+i];if(!k)continue;u32 par=*(u16*)(M.info+10*k);V l=mul(con(g[par].r),g[k].r);V to=axis(v3(0,0,1),gr*(i%3==0?.55f:1.f));aim(g,k,mul(g[par].r,slerp(l,to,w)));}}
// Are her hands busy? Looked at in the game's own pose, before anything is changed: fists (weapon, reins, ledge), a hand above the shoulders (climbing), body lying flat (swimming, crawling)
static float curl(Bone*g,u32*b){float sum=0;int n=0;for(int f=1;f<4;f++)for(int i=1;i<3;i++){u32 k=b[F1+3*f+i];if(!k)continue;u32 p=*(u16*)(M.info+10*k);V l=mul(con(g[p].r),g[k].r);if(l.w<0){l.z=-l.z;l.w=-l.w;}
 float h=l.z/sq(l.z*l.z+l.w*l.w+1e-9f);sum+=2*h*(1+h*h/6);n++;}return n?sum*2/n:0;} // about the bend of the two outer joints together, in radians
// What she is doing, as the game itself notes it. Movement block +268: 02 feet on the ground, 04 sliding, 00 in the air or hanging, 10 swimming or diving; +274: 2 on a horse. Hand block +f8: the weapon she holds.
static u8*block(u8*ent,u32 kind){u8**c=*(u8***)(ent+0x13c);u32 n=*(u16*)(ent+0x144)&0x3fff;if(!c||n>200)return 0;for(u32 i=0;i<n;i++)if(c[i]&&*(u64*)c[i]==(u64)(B+kind))return c[i];return 0;}
enum{GROUND=1,WATER=2,HORSE=4,WEAPON=8,KNOWN=16};
// an entry of the game that points to a thing: the shared empty one has no thing in it
static int full(u8*h){u8*e=*(u8**)h;return (u64)e>0x100000&&*(u64*)e!=0;}
static u32 doing(u8*ent){u8*m=block(ent,0x8bcacb0),*h=block(ent,0x8d1c410);if(!m||!h)return 0;u32 s=m[0x268],r=KNOWN;if(s&6)r|=GROUND;if(s&0x10)r|=WATER;if(m[0x274]==2)r|=HORSE;if(*(u64*)(h+0xf8)||full(h+0xd8)||full(h+0xd0))r|=WEAPON;return r;}
// asked at the key press itself: true also when the game has not worked out her pose lately (camera squeezed, she is out of the picture)
static int taken(u8*ent){u32 st=ent?doing(ent):0;T.st=st;return (st&(WEAPON|WATER))!=0;}
static int busy(Bone*g,u8*ent){float a=curl(g,M.b[0]),c=curl(g,M.b[1]);float up[2];for(int s=0;s<2;s++)up[s]=g[M.b[s][HAND]].p.z-g[M.b[s][UPPER]].p.z;
 V mid=sc(add(g[M.b[0][UPPER]].p,g[M.b[1][UPPER]].p),.5f),d=unit(sub(mid,g[1].p));T.m[0]=a;T.m[1]=c;T.m[2]=up[0]>up[1]?up[0]:up[1];T.m[3]=d.z;u32 st=doing(ent);T.st=st;A.riding=(st&HORSE)!=0;
 u64 n;QueryPerformanceCounter(&n);float dt=(float)((double)(n-A.w0)*tick);A.w0=n;if(dt<0||dt>.5f){A.sf[0]=A.sf[1]=A.sh=A.sd=A.air=0;A.fresh=0;dt=0;}
 int fist=a>T.fist||c>T.fist,high=T.m[2]>T.high,flat=d.z<T.flat,air=!(st&(GROUND|HORSE|WATER)),reach=T.m[2]>T.high+.12f;
 A.sf[0]=fist?A.sf[0]+dt:0;A.sh=high?A.sh+dt:0;A.sf[1]=reach?A.sf[1]+dt:0;A.sd=flat?A.sd+dt:0;A.air=air?A.air+dt:0;A.fresh++;T.watched++;T.since[0]=A.sf[0];T.since[1]=A.sh;T.since[2]=A.sd;T.air=A.air;
 int young=A.fresh<20;if(!(st&KNOWN))return young?fist||high||flat:A.sf[0]>T.hold||A.sh>.15f||A.sd>.15f; // should not happen: then only the look of her hands decides
 if(st&(WEAPON|WATER))return 1;if(st&HORSE)return 0;
 if(st&GROUND)return young?flat||reach:A.sd>.15f||A.sf[1]>.3f;          // fists mean nothing here: she clenches them while running and wading
 return young?fist||high||flat:A.air>.9f||A.sf[0]>.15f||A.sh>.15f||A.sd>.15f;} // a jump is fine, hanging on a wall is not
static void watch(u8*ent){u8*S=skel(ent);if(!S||!map(S))return;u8*Q=*(u8**)(S+0x260);if(!Q||*(u8**)(Q+0xc0)!=M.R)return;Bone*g=*(Bone**)(Q+0xd8);if(g)T.busy=(u32)busy(g,ent);}
#define ONE 1 // the hand that lets go of the reins
static void put(Bone*g){float t=A.pt,fd=A.pf;int up=A.pu;const volatile float*k=up?T.up:T.down;
 float nod=fd*T.nod*ease(t/k[0])*(1-ease((t-k[3])/(k[4]-k[3])));if(nod>0.001f){V ax=rot(g[M.head].r,v3(0,0,1));V q=mul(axis(ax,nod),g[M.head].r);aim(g,M.head,q);}
 CH=chest(g);if(!A.one&&HO.on&&(A.grab||T.mode)){float q=HO.front*ease(t/k[0])*(1-ease((t-k[3])/(k[4]-k[3])))*fd;V fw=rot(con(CH),rot(g[M.head].r,v3(0,1,0)));fw.x=0;if(q>.001f&&len(fw)>.3f){fw=unit(fw);if(fw.y>-.5f){V no={0,0,0,1},tq={-fw.z,0,0,1+fw.y};aim(g,M.head,mul(mul(mul(CH,slerp(no,nq(tq),q)),con(CH)),g[M.head].r));}}} // she looks more to the front while both hands hold the hood
 float W[2];V E[2];int h[2]={0,0};for(int s=0;s<2;s++){W[s]=0;if(A.one&&s!=ONE)continue;float u=t-(s||A.one?0:T.late);W[s]=ease(u/k[0])*(1-ease((u-k[3])/(k[4]-k[3])))*fd;
  u32*b=M.b[s];V c=unit(sub(g[b[UPPER]].p,g[b[CLAV]].p));V ax=unit(cross(c,rot(g[M.head].r,v3(1,0,0))));if(W[s]>0)aim(g,b[CLAV],mul(axis(ax,T.clav*W[s]),g[b[CLAV]].r));} // collarbones up a little
 int d=up&&!A.one; // putting it on: at the sides, like Edward; one hand on the horse and taking it off: further up
 float loose,c=hand_c(t,up,A.live&&!T.mode?A.pc:cloth_c(t,up),&loose);if(HO.on&&(A.grab||T.mode))for(int s=0;s<2;s++)if(W[s]>0){h[s]=edge(g,d,c,s,&E[s]);if(h[s])HO.n++;}HO.c=c;
 for(int s=0;s<2;s++){if(W[s]<=0)continue;float u=t-(s||A.one?0:T.late);float sl=ease((u-k[1])/(k[2]-k[1]));if(h[s]){holdarm(g,s,W[s],rim(c),E[s],d,loose);V q=rot(con(g[M.head].r),sub(E[s],g[M.head].p));HO.last[s][0]=q.x;HO.last[s][1]=q.y;HO.last[s][2]=q.z;}else arm(g,s,W[s],up?1-sl:sl,A.one,0,0);}
 A.mine=g[M.b[ONE][HAND]].p;A.on=1;}
// Everything put() turns, seen from the bone it hangs on: base = the game's own turn, ours = what was put there. A step of the game may put some of them back, move the whole body, or both:
// what still is "ours" gets its base again, everything else is a new base. So the movement is never put on top of itself, however often the game comes by in one picture.
#define TURNS (1+2*F12+2)
static struct{u32 b[TURNS];V base[TURNS],ours[TURNS];int n;}L;
static V local(Bone*g,u32 b){u32 p=*(u16*)(M.info+10*b);return p<M.n?mul(con(g[p].r),g[b].r):g[b].r;}
static int same(V a,V b){float d=a.x*b.x+a.y*b.y+a.z*b.z+a.w*b.w;if(d<0)d=-d;return d>1-1e-6f;}
static void list(void){int n=0;L.b[n++]=M.head;for(int s=0;s<2;s++)for(int i=0;i<=F12;i++)if(M.b[s][i]&&n<TURNS)L.b[n++]=M.b[s][i];L.n=n;}
static void put_first(Bone*g){list();for(int i=0;i<L.n;i++)L.base[i]=local(g,L.b[i]);put(g);for(int i=0;i<L.n;i++)L.ours[i]=local(g,L.b[i]);}
static int put_again(Bone*g){int fresh=0;for(int i=0;i<L.n;i++){V l=local(g,L.b[i]);if(!same(l,L.ours[i])){L.base[i]=l;fresh++;}}
 V d=sub(g[M.b[ONE][HAND]].p,A.mine);if(!fresh&&dot(d,d)<1e-10f)return 0;
 for(int i=0;i<L.n;i++){u32 b=L.b[i],p=*(u16*)(M.info+10*b);if(p<M.n)aim(g,b,mul(g[p].r,L.base[i]));}
 put(g);for(int i=0;i<L.n;i++)L.ours[i]=local(g,L.b[i]);return 1+fresh;}
#ifdef MEASURE
static void say(const char*f,u64 a,u64 b,u64 c);
static struct{float t;short q[3],w[3],last[3];u8 calls,did,fresh,moved;}MZ[1200]; static volatile int mz_n; static struct{int calls,did,fresh,moved;short last[3];}MC;
static void rel(Bone*g,short*o){V c=chest(g),v=rot(con(c),sub(g[M.b[ONE][HAND]].p,g[M.b[ONE][UPPER]].p));o[0]=(short)(v.x*2000);o[1]=(short)(v.y*2000);o[2]=(short)(v.z*2000);} // half millimetres
static void mz_look(u8*ent){if(!A.on||mz_n>=1200)return;u8*S=skel(ent);if(!S||!map(S))return;u8*Q=*(u8**)(S+0x260),*W=*(u8**)(S+0x268);Bone*g=Q?*(Bone**)(Q+0xd8):0,*h=W?*(Bone**)(W+0xd8):0;int n=mz_n;MZ[n].t=A.pt;if(g)rel(g,MZ[n].q);if(h)rel(h,MZ[n].w);for(int i=0;i<3;i++)MZ[n].last[i]=MC.last[i];MZ[n].calls=(u8)MC.calls;MZ[n].did=(u8)MC.did;MZ[n].fresh=(u8)MC.fresh;MZ[n].moved=(u8)MC.moved;mz_n=n+1;MC.calls=MC.did=MC.fresh=MC.moved=0;}
static void mz_dump(void){int n=mz_n;for(int i=0;i<n;i++){say("M t %d calls %d did %d",(u64)(MZ[i].t*1000),MZ[i].calls,MZ[i].did);say("  fresh %d moved %d last %d",MZ[i].fresh,MZ[i].moved,(u64)(long long)MZ[i].last[0]);say("  l %d %d q %d",(u64)(long long)MZ[i].last[1],(u64)(long long)MZ[i].last[2],(u64)(long long)MZ[i].q[0]);say("  q %d %d w %d",(u64)(long long)MZ[i].q[1],(u64)(long long)MZ[i].q[2],(u64)(long long)MZ[i].w[0]);say("  w %d %d up %d",(u64)(long long)MZ[i].w[1],(u64)(long long)MZ[i].w[2],(u64)A.pu);}say("M end",0,0,0);mz_n=0;}
#endif
static void pose(u8*ent){A.on=0;u8*S=skel(ent);if(!S||!map(S))return;u8*Q=*(u8**)(S+0x260);if(!Q||*(u8**)(Q+0xc0)!=M.R)return;Bone*g=*(Bone**)(Q+0xd8);if(!g)return;
 int bz=busy(g,ent);T.busy=(u32)bz;int m=T.mode;float t=m?T.at:clock_();int up=m?m==1:A.up;const volatile float*k=up?T.up:T.down;float e=k[4]+T.late;
 if(!m){if(T.frames==A.now){if(bz){A.stop=1;A.run=0;return;}A.one=A.riding;A.last=t;}else if(bz||A.riding!=A.one)A.stop=1;float dt=t-A.last;A.last=t;if(dt<0)dt=0;if(A.stop)A.fade-=dt*8;if(A.fade<=0){A.run=0;return;}}else{A.fade=1;A.one=T.one;}float fd=ease(A.fade);
 A.pt=t;A.pf=fd;A.pu=up;A.pc=A.c;put_first(g);
 T.now=t;T.frames++;if(!m&&t>e)A.run=0;}
static void face(u8*ent); static void face_init(void); static volatile u32*face_on; static volatile u64*face_err;
#ifdef TRACE
static void say(const char*f,u64 a,u64 b,u64 c); __declspec(dllimport) u32 GetCurrentThreadId(void);
static struct{int us;u8 k,fl,f1,f2,q;u32 th;short a,b;int fr;}TR[6000]; static volatile u32 tr_n; static u8*two[2]; static double tr0;
static int hz2(u8*Q){Bone*g=Q?*(Bone**)(Q+0xd8):0;if(!g)return -9999;return (int)((g[M.b[ONE][HAND]].p.z-g[M.b[ONE][UPPER]].p.z)*1000);}
static void tr(int k){if(!A.on||!A.run)return;__try{u8*S=skel(A.ent);if(!S)return;u8*Q=*(u8**)(S+0x260);if(Q!=two[0]&&Q!=two[1]){if(!two[0])two[0]=Q;else if(!two[1])two[1]=Q;else{two[0]=Q;two[1]=0;}}
 u32 n=__atomic_fetch_add(&tr_n,1,__ATOMIC_SEQ_CST);if(n>=6000)return;u64 c;QueryPerformanceCounter(&c);TR[n].us=(int)((double)(c-A.t0)*tick*1e6);TR[n].k=(u8)k;TR[n].fl=S[0x2cc];TR[n].f1=S[0x71e];TR[n].f2=S[0x71f];TR[n].q=Q==two[0]?0:Q==two[1]?1:2;TR[n].th=GetCurrentThreadId();TR[n].a=(short)hz2(two[0]);TR[n].b=(short)hz2(two[1]);TR[n].fr=(int)T.frames;}__except(1){}}
static void tr_dump(void){u32 n=tr_n>6000?6000:tr_n;say("TRACE start %d events %d",T.starts,n,0);for(u32 i=0;i<n;i++){say("E %d %d %d",TR[i].us,TR[i].k|TR[i].q<<8|TR[i].fl<<16,TR[i].f1|TR[i].f2<<8|(TR[i].th&0xffff)<<16);say("e %d %d %d",(u64)(long long)TR[i].a,(u64)(long long)TR[i].b,TR[i].fr);}tr_n=0;}
#define TRC(k) tr(k)
#else
#define TRC(k)
#endif
static volatile u64 world_beat; // when the game last moved the Naoe being played: stands still in menus
static void (*step)(P,P); static void mystep(P item,P ctx){
#ifdef MEASURE
 {u8*me=*(u8**)((u8*)item+0x18);if(me&&A.run&&me==A.ent)__try{mz_look(me);}__except(1){T.err++;}}
#endif
 step(item,ctx);u8*me=*(u8**)((u8*)item+0x18);if(!me)return;if(me==A.seen)world_beat=GetTickCount64();if(*face_on){__try{face(me);}__except(1){(*face_err)++;}}if(me==A.seen&&!((A.run||T.mode)&&me==A.ent)){__try{watch(me);}__except(1){T.err++;A.seen=0;}}if((A.run||T.mode)&&A.ent&&me==A.ent){TRC(1);__try{pose(A.ent);}__except(1){T.err++;A.run=0;A.stop=1;T.mode=0;}TRC(2);}}
// On a horse the game works out her pose twice more in later steps (in and after "AfterPhysicUpdate", so that she sits on the moving horse). Her arm is then moved again, each time only if it was put back.
static volatile u32 again_n; static volatile long lock_;
static void later(void){u8*e=A.ent;if(!A.on||!e||!(A.run||T.mode))return;while(__atomic_exchange_n(&lock_,1,__ATOMIC_ACQUIRE))__asm__("pause");
 __try{u8*S=skel(e);u8*Q=S&&map(S)?*(u8**)(S+0x260):0;Bone*g=Q&&*(u8**)(Q+0xc0)==M.R?*(Bone**)(Q+0xd8):0;if(g&&A.on){
#ifdef MEASURE
 MC.calls++;{V d=sub(g[M.b[ONE][HAND]].p,A.mine);int f=0;for(int i=0;i<L.n;i++)if(!same(local(g,L.b[i]),L.ours[i]))f++;if(f>MC.fresh)MC.fresh=f;if(dot(d,d)>1e-10f){MC.did++;if(!f)MC.moved++;}}
#endif
#ifdef OLDWAY
 V d=sub(g[M.b[ONE][HAND]].p,A.mine);if(dot(d,d)>1e-10f){put(g);for(int i=0;i<L.n;i++)L.ours[i]=local(g,L.b[i]);again_n++;}
#else
 if(put_again(g))again_n++;
#endif
#ifdef MEASURE
 rel(g,MC.last);
#endif
 }}__except(1){T.err++;A.on=0;}
 __atomic_store_n(&lock_,0,__ATOMIC_RELEASE);}
#ifdef SPY
static void item_log(u8*c,void(*f)(P));
#endif
// the last two steps before clothes and drawing take the pose: "ComponentAfterSkeletonUpdate" and "ComponentUpdateWrinkles"
static volatile u32 late_n;
static void lastcall(u8*j){if(A.on){u8*n=*(u8**)(j+0x180);if(n==B+0x9d772e2||n==B+0x9d54335){TRC(3);u32 k=again_n;later();late_n+=again_n-k;TRC(4);}}((void(*)(u8*))(B+0x2245860))(j);}
static const u32 LAST[2]={0x8e5c728,0x8e7e2e0};
static void (*range)(u8*,u8***,int); static void myrange(u8*j,u8***l,int n){if(*(u8**)(j+0x180)!=B+0x9d77721||!A.on){range(j,l,n);return;}
 void(*f)(P)=*(void(**)(P))(j+0x1c0);u8**a=*l;for(int i=n-1;i>=0;i--){u8*c=a[i];
#ifdef SPY
  item_log(c,f);
#else
  f(c);
#endif
  if(c&&*(u8**)(c+0x18)==A.ent){TRC(5);later();TRC(6);}}}
static void (*job)(u8*);
#ifdef SPY
static volatile struct{char mark[16];u32 on,n;struct{u32 f,seq;float a,b,c,d;u64 q,q2;}e[4000];u32 nf,pad;struct{u32 f,cnt;}l[200];}SP={"EdgerunnerSpyT01",0,0};
static void hz(float*a,float*b,u64*q,u64*q2){*a=*b=9;*q=*q2=0;u8*e=A.seen;if(!e)return;u8*S=skel(e);if(!S||!map(S))return;u8*Q=*(u8**)(S+0x260),*W=*(u8**)(S+0x268);*q=(u64)Q;*q2=(u64)W;Bone*g=Q?*(Bone**)(Q+0xd8):0,*h=W?*(Bone**)(W+0xd8):0;u32 k=M.b[1][HAND];if(g)*a=g[k].p.z-g[M.head].p.z;if(h)*b=h[k].p.z-h[M.head].p.z;}
static volatile struct{char mark[16];u32 n[8];}LN={"EdgerunnerLateT1",{0}};
static void spy(u8*j,void(*o)(u8*)){if(A.on){u32 r=(u32)(*(u8**)(j+0x180)-B);for(int i=0;i<8;i++)if(LN.n[i]&&LN.n[i]==r)later();}if(!SP.on){o(j);return;}u32 r=(u32)(*(u8**)(j+0x180)-B);float a=9,b=9,c=9,d=9;u64 q,w;__try{hz(&a,&b,&q,&w);}__except(1){}o(j);__try{hz(&c,&d,&q,&w);}__except(1){}
 u32 n=__atomic_fetch_add(&SP.n,1,__ATOMIC_SEQ_CST);if(n>=4000){SP.on=0;return;}SP.e[n].f=r;SP.e[n].seq=(u32)T.frames;SP.e[n].a=a;SP.e[n].b=b;SP.e[n].c=c;SP.e[n].d=d;SP.e[n].q=q;SP.e[n].q2=w;}
static void item_log(u8*c,void(*f)(P)){if(!SP.on){f(c);return;}float a=9,b=9,d=9,e=9;u64 q,w;__try{hz(&a,&b,&q,&w);}__except(1){}u8*v=0;u8*ent=0;__try{v=*(u8**)c;ent=*(u8**)(c+0x18);}__except(1){}f(c);__try{hz(&d,&e,&q,&w);}__except(1){}
 u32 n=__atomic_fetch_add(&SP.n,1,__ATOMIC_SEQ_CST);if(n>=4000){SP.on=0;return;}SP.e[n].f=(u32)(v-B)|0x80000000u;SP.e[n].seq=(u32)T.frames;SP.e[n].a=a;SP.e[n].b=ent==A.ent?1.f:0.f;SP.e[n].c=d;SP.e[n].d=e;SP.e[n].q=q;SP.e[n].q2=w;}
static void myjob(u8*j){P*f=(P*)(j+0x1a0);if(*f==(P)(B+0x4964c20))*f=(P)mystep;spy(j,job);}
static void w1(u8*j){spy(j,(void(*)(u8*))(B+0x2245860));} static void w2(u8*j){spy(j,(void(*)(u8*))(B+0x602d960));}
static const u32 CL[]={0x8e023a0,0x8e089a8,0x8e2f0e0,0x8e5c728,0x8e5d798,0x8e67dc8,0x8e77cd0,0x8e7e2e0,0x8e95ce0,0x8ebf320,0x8e4e0b0,0x8f3d148,0x8e7d868};
static void spy_on(void){SP.nf=1;for(u32 i=0;i<sizeof CL/4;i++){P*t=(P*)(B+CL[i]+0x48);P n=*t==(P)(B+0x2245860)?(P)w1:*t==(P)(B+0x602d960)?(P)w2:0;u32 old;if(n&&VirtualProtect(t,8,4,&old)){*t=n;VirtualProtect(t,8,old,&old);}}}
#else
static void myjob(u8*j){P*f=(P*)(j+0x1a0);if(*f==(P)(B+0x4964c20))*f=(P)mystep;job(j);}
#endif
// On a horse the game writes her whole pose three times a picture: "UpdateIK" (mystep), the physics step (myrange) and last "SkeletonUpdate"; right after that "SkeletonPostUpdate" takes the pose for drawing.
// "SkeletonPostUpdate" works the pose out once more inside itself when something marked it as changed (S+0x2cc bit 8), so it is repaired before AND directly after that step.
// The last one was repaired only by a later step running beside it. In about one picture out of thirty the drawing was quicker: her arm was down for a single picture, the flicker the user saw.
// So the arm goes up again inside those two steps themselves. Both get the skeleton as their first argument.
static volatile u32 hook_bad,upd_n,post_n; static void (*bones)(u8*);
static int hers(u8*S){int r=0;if(A.on&&(A.run||T.mode)){__try{u8*e=A.ent;r=e&&S==skel(e);}__except(1){r=0;}}
#ifdef AB
 if(T.starts&1)r=0;
#endif
 return r;}
static void myupdate(P S,P x){int h=hers(S);if(h)TRC(7);((void(*)(P,P))(B+0x4916e50))(S,x);if(h){TRC(8);u32 n=again_n;later();upd_n+=again_n-n;TRC(9);}}
static void mypost(P S,P x){int h=hers(S);if(h){TRC(10);u32 n=again_n;later();post_n+=again_n-n;TRC(11);}((void(*)(P,P))(B+0x4916e70))(S,x);if(h){TRC(12);u32 n=again_n;later();post_n+=again_n-n;TRC(13);}}
static void mybones(u8*j){P*f=*(P**)(j+0x1a8);if(f){if(*f==(P)(B+0x4916e50))*f=(P)myupdate;else if(*f==(P)(B+0x4916e70))*f=(P)mypost;}bones(j);}
static int arms_on(void){face_init();
#ifdef SPY
 spy_on();
#endif
 u64 f;QueryPerformanceFrequency(&f);tick=1.0/(double)f;step=(void(*)(P,P))(B+0x4964c20);P*t=(P*)(B+0x8d77d78);u32 old;if(*t!=(P)(B+0x6019620))return 0;job=(void(*)(u8*))*t;if(!VirtualProtect(t,8,4,&old))return 0;*t=(P)myjob;VirtualProtect(t,8,old,&old);
 t=(P*)(B+0x8e5c728+0x88);if(*t==(P)(B+0x126ac0)){range=(void(*)(u8*,u8***,int))*t;if(VirtualProtect(t,8,4,&old)){*t=(P)myrange;VirtualProtect(t,8,old,&old);}}
 t=(P*)(B+0x8d74010+0x48);if(*t==(P)(B+0x5c46980)&&VirtualProtect(t,8,4,&old)){bones=(void(*)(u8*))*t;*t=(P)mybones;VirtualProtect(t,8,old,&old);}else hook_bad=1;
 for(int i=0;i<2;i++){t=(P*)(B+LAST[i]+0x48);if(*t==(P)(B+0x2245860)&&VirtualProtect(t,8,4,&old)){*t=(P)lastcall;VirtualProtect(t,8,old,&old);}}return 1;}
static int arms_start(u8*ent,int up){if(!ent||!job)return 0;u8*S=skel(ent);if(!S||!map(S))return 0;A.ent=ent;A.seen=ent;A.up=up;A.live=A.grab=0;A.stop=0;A.want=1;A.now=T.frames;A.fade=1;A.last=0;QueryPerformanceCounter(&A.t0);A.run=1;T.starts++;T.ent=ent;return 1;}
static int arms_idle(void){if(A.run&&clock_()>2)A.run=0;return !A.run&&!A.want;}
// way: the hood is one that moves, it leaves when the hands start sliding. 1 = the hood changes now, -1 = her hands got busy (or she is not drawn): it stays as it is
static int arms_flip(int way){if(!A.want)return 0;if(A.stop){A.want=0;T.blocked++;return -1;}if(clock_()<(way?way_from(A.up):(A.up?T.up:T.down)[5]))return 0;A.want=0;if(T.frames==A.now){A.run=0;T.blocked++;return -1;}return 1;}
