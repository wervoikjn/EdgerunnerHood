// Livelier faces. Works on the finished pose of every person whose face the game itself moves in detail (= close enough to see), after the game's own animation.
// 1 the game's own expressions get bigger  2 irregular blinks  3 tiny eye movements  4 brows and head join in when a word is stressed  5 small, slow changes while listening
#include "facetab.h"
enum{BIN,BOL,BOR,FROWN,SML,SMR,SQ,NCH};
static volatile struct{char mark[16];u32 on;float gain[4],life,talk,blink,look,nod;float force[NCH],fblink,feye[2];float every,most;u64 calls,did,err,twice,far_;u32 slots;float jaw,env,talkv;u8*who;u64 asleep;float lock,lip,lipoff;u64 locked;u8*fa;u32 fsize,fnum,listeners;float head,listen,hold;u32 reacts;}FC={"EdgerunnerFace1",1,{2.3f,2.1f,1.f,1.f},4.8f,3.6f,1.f,1.6f,1.f,{0},0,{0},3.4f,.02f,.lock=1,.head=1,.listen=1,.hold=.85f};
typedef struct{u8*S,*R;u64 last;u8*ent;int ok;u16 head,b[NROW],par[NROW];short pr[NROW];u16 jaw,lid[2],eye[2];float age;Bone n[NROW];u8 have[NROW];
 V sig[2];int nsig;u32 seed;float ch[NCH],mid[NCH],to[NCH],acc[NCH],tacc;float tidle,tblink,bt,bdur,bdeep;int bon,twiceb;float ex,ey,tox,toy,teye;float env,taccent,nod,nodm,nodto,tnod;float ac[NCH],am[NCH];Bone L[NROW],H[NROW],Hr[NROW];u64 q0;float jaw_a;V was[4];float still,alive;float tgl,gl,gx,gy,gmx,gmy,gox,goy,ghx,ghy;float say,quiet;V wp,wf,old;float moving,tscan,lis,tre,tn;int near_,nn;u32 speaks;Bone G[NROW];float hx,hy,hz,hmx,hmy,hmz,htx,hty,htz,thead;float talk;}Face;
#define NFACE 96
static Face FA[NFACE]; static const u32 FROOT=0x0c496108,JAW=0x51b5189c,LID[2]={0x5b22f458,0xebe4d4f4},EYE[2]={0x0f3ec056,0xf531fd35};
static float rnd(Face*f){f->seed=f->seed*1664525u+1013904223u;return (f->seed>>8)*(1.f/16777216.f);} static float rr(Face*f,float a,float b){return a+(b-a)*rnd(f);}
static V tov(V q){if(q.w<0){q.x=-q.x;q.y=-q.y;q.z=-q.z;q.w=-q.w;}float s=sq(q.x*q.x+q.y*q.y+q.z*q.z);if(s<1e-7f)return v3(2*q.x,2*q.y,2*q.z);
 float x=s/(q.w+1e-6f),h; // half angle = atan(x)
 {int inv=x>1;float y=inv?1/x:x;h=y*(.99997f+y*y*(-.3326f+y*y*(.1934f+y*y*(-.1163f+y*y*.0409f))));if(inv)h=1.5707963f-h;}return sc(v3(q.x,q.y,q.z),2*h/s);}
static V fromv(V v){float a=len(v);if(a<1e-6f){V r={v.x/2,v.y/2,v.z/2,1};return nq(r);}return axis(sc(v,1/a),a);}
static float ap(float dt,float tau){float x=dt/tau;return 1-1/(1+x+.48f*x*x+.235f*x*x*x);} // 1-exp(-x)
static int isnum(float v){return v>-1e4f&&v<1e4f;}
static int fmap(Face*f,u8*R){f->R=R;f->ok=0;u32 n=*(u16*)(R+0x2030)&0x3fff;u8*in=*(u8**)(R+0x2034);u32 h=find(R,HEAD);if(!in||!h||h>=n)return 0;f->head=(u16)h;u32 jr=0;
 for(int i=0;i<NROW;i++){u32 b=find(R,ROW[i].id);if(!b||b>=n)return 0;f->b[i]=(u16)b;u32 p=*(u16*)(in+10*b);if(p>=n)return 0;f->par[i]=(u16)p;f->pr[i]=-1;for(int k=0;k<i;k++)if(f->b[k]==p)f->pr[i]=(short)k;if(f->pr[i]<0&&p!=h)return 0;
  if(ROW[i].id==JAW)jr=i+1,f->jaw=(u16)i;for(int s=0;s<2;s++){if(ROW[i].id==LID[s])f->lid[s]=(u16)i;if(ROW[i].id==EYE[s])f->eye[s]=(u16)i;}}if(!jr)return 0;f->ok=1;return 1;}
static Face*slotof(u8*S,u8*R){u64 now=GetTickCount64();Face*old=0;for(int i=0;i<NFACE;i++)if(FA[i].S==S){Face*f=&FA[i];if(f->R!=R||now-f->last>3000){f->age=0;f->nsig=0;memset(f->have,0,sizeof f->have);if(f->R!=R)fmap(f,R);}f->last=now;return f;}
 for(int i=0;i<NFACE;i++){Face*f=&FA[i];u8*w=f->S;if(w&&now-f->last<4000)continue;if(__atomic_compare_exchange_n(&f->S,&w,S,0,__ATOMIC_SEQ_CST,__ATOMIC_SEQ_CST)){f->last=now;old=f;break;}}
 if(!old)return 0;u8*s=old->S;u64 l=old->last;memset(old,0,sizeof*old);old->S=s;old->last=l;old->seed=(u32)((u64)S>>4)^(u32)l*2654435761u;old->tblink=1;fmap(old,R);FC.slots++;return old;}

static void turnall(u8*in,u32 n,Bone*g,u32 b,V d){u32 k=*(u16*)(in+10*b+4)&0x7ff;V o=g[b].p;for(u32 i=b;i<=b+k&&i<n;i++){float w=g[i].p.w;g[i].p=add(o,rot(d,sub(g[i].p,o)));g[i].p.w=w;g[i].r=nq(mul(d,g[i].r));}}
static float bump(float t){const float c=.075f,h=.03f,o=.18f;if(t<=0||t>=c+h+o)return 0;if(t<c)return ease(t/c);if(t<c+h)return 1;return 1-ease((t-c-h)/o);} // a blink: shuts fast, opens slower
static void place(Face*f,float dt){float*m=(float*)(f->ent+0x20);f->wf=v3(m[4],m[5],m[6]);f->wp=v3(m[12],m[13],m[14]);V d=sub(f->wp,f->old);d.z=0;float v=dt>0?len(d)/dt:0;f->old=f->wp;if(v>5)v=5;f->moving+=(v-f->moving)*ap(dt,.35f);}
static int faces(Face*a,Face*b){V d=sub(b->wp,a->wp);if(d.z>1||d.z<-1)return 0;d.z=0;float l=len(d);return l>.25f&&l<2.7f&&dot(a->wf,d)>.60f*l;} // a looks towards b, close by
static void listen(Face*f,float dt){ // is somebody standing right in front of this person and speaking to them?
 f->tscan-=dt;if(f->tscan<=0){f->tscan=.15f;u64 now=GetTickCount64();int best=-1;float bd=9;if(f->say<.3f&&f->moving<.5f)for(int i=0;i<NFACE;i++){Face*o=&FA[i];if(o==f||!o->S||!o->ok||now-o->last>300||o->say<.6f||o->moving>.5f)continue;V d=sub(o->wp,f->wp);float l=len(d);if(l<bd&&faces(f,o)&&faces(o,f)){bd=l;best=i;}}f->near_=best+1;}
 float to=f->near_?1.f:0.f;f->lis+=(to-f->lis)*ap(dt,to>f->lis?.30f:.50f);if(f->near_&&f->lis>.5f)FC.listeners++;}
static void plan(Face*f,float dt,float cl){ // what this person feels like doing next; every person has their own dice
 // speaking? the speed of the jaw tells
 float a=len(tov(mul(f->L[f->jaw].r,con(f->n[f->jaw].r))));float v=dt>0?(a>f->jaw_a?a-f->jaw_a:f->jaw_a-a)/dt:0;int rising=a>f->jaw_a;f->jaw_a=a;f->env+=(v-f->env)*ap(dt,v>f->env?.04f:.30f);float tt=f->env>.22f?1.f:0.f;f->talk+=(tt-f->talk)*ap(dt,tt>f->talk?.10f:.45f);
 // the lips belong to the game while this person speaks: noticed at once, let go only after a real pause
 if(f->env>.15f)f->quiet=0;else if(f->env<.10f)f->quiet+=dt;{float w=f->quiet<.8f?1.f:0.f;f->say+=(w-f->say)*ap(dt,w>f->say?.035f:.40f);if(w>.5f&&f->say>.985f)f->say=1;}
 listen(f,dt);
 // listening: nods (one to three), brows, a smile, a doubtful look; sooner when the other one just stressed a word
 {int on=f->near_&&f->lis>.6f&&FC.listen>0;if(on){Face*o=&FA[f->near_-1];if(o->speaks!=f->speaks){f->speaks=o->speaks;if(rnd(f)<.45f&&f->tre>.35f)f->tre=.35f;}}else if(f->tre<.7f)f->tre=.7f;
  f->tre-=dt;if(on&&f->tre<=0){f->tre=rr(f,1.5f,3.4f);FC.reacts++;for(int k=0;k<NCH;k++)f->acc[k]=0;float r=rnd(f);if(r<.52f){f->nn=1+(int)(rnd(f)*2.6f);f->tn=0;if(rnd(f)<.5f){f->acc[BIN]=.35f;f->acc[BOL]=f->acc[BOR]=.4f;f->tacc=.5f;}}
   else if(r<.68f){f->acc[BIN]=.5f;f->acc[BOL]=f->acc[BOR]=.65f;f->tacc=rr(f,.5f,.9f);}else if(r<.86f){f->acc[SML]=rr(f,.26f,.42f);f->acc[SMR]=rr(f,.26f,.42f);f->acc[SQ]=.3f;f->tacc=rr(f,1.0f,1.8f);}else{f->acc[FROWN]=.6f;f->acc[SQ]=.45f;f->tacc=rr(f,.7f,1.3f);f->thead=0;}}
  if(f->nn>0){f->tn-=dt;if(f->tn<=0){f->tn=rr(f,.34f,.46f);f->nn--;f->nodto=rr(f,.065f,.115f)*FC.listen;f->tnod=.19f;}}}
 // a stressed word: frown, narrowed eyes, brows; the head joins in
 f->taccent-=dt;f->tacc-=dt;f->tnod-=dt;if(f->talk>.45f&&rising&&f->env>.48f&&f->taccent<=0){f->taccent=rr(f,.55f,1.7f);f->tacc=rr(f,.16f,.38f);for(int k=0;k<NCH;k++)f->acc[k]=0;float r=rnd(f),m=rr(f,.45f,1.f);
  f->speaks++;if(r<.24f){f->acc[BIN]=m*.8f;f->acc[BOL]=m;f->acc[BOR]=m*rr(f,.7f,1);}else if(r<.42f){int q=rnd(f)<.5f;f->acc[q?BOL:BOR]=m;f->acc[q?BOR:BOL]=-.15f;f->acc[SQ]=.35f;}else if(r<.70f){f->acc[FROWN]=m;f->acc[SQ]=m*.6f;}else if(r<.84f){f->acc[SQ]=m*.8f;f->acc[BOL]=f->acc[BOR]=m*.25f;}else{f->acc[BIN]=m*.95f;f->acc[FROWN]=m*.2f;}
  if(rnd(f)<.45f)f->thead=0;
  if(rnd(f)<.72f){f->nodto=rr(f,.055f,.125f);f->tnod=rr(f,.14f,.26f);}}
 if(f->tacc<=0)for(int k=0;k<NCH;k++)f->acc[k]=0;if(f->tnod<=0)f->nodto=0;
 // calm changes in between
 f->tidle-=dt;if(f->tidle<=0){f->tidle=rr(f,.8f,2.7f);for(int k=0;k<NCH;k++)f->to[k]=0;float r=rnd(f);if(r<.18f){f->to[FROWN]=rr(f,.12f,.36f);}else if(r<.50f){float m=rr(f,.15f,.45f);f->to[BIN]=m*rr(f,.5f,1);f->to[BOL]=m*rr(f,.3f,1);f->to[BOR]=m*rr(f,.3f,1);}else if(r<.82f){float m=rr(f,.12f,.34f);f->to[SML]=m*rr(f,.5f,1);f->to[SMR]=m*rr(f,.5f,1);if(rnd(f)<.4f)f->to[BOL]=f->to[BOR]=m*.5f;}if(rnd(f)<.45f)f->to[SQ]=rr(f,.12f,.45f);}
 float s1=ap(dt,.22f),s2=ap(dt,.055f);for(int k=0;k<NCH;k++){f->mid[k]+=(f->to[k]-f->mid[k])*s1;f->ch[k]+=(f->mid[k]-f->ch[k])*s1;f->am[k]+=(f->acc[k]-f->am[k])*s2;f->ac[k]+=(f->am[k]-f->ac[k])*s2;}
 // head: never quite still
 f->thead-=dt;{int sp=f->talk>.4f,li=f->lis>.6f;if(f->thead<=0){f->thead=sp?rr(f,.55f,1.7f):li?rr(f,1.3f,3.4f):rr(f,1.1f,3.8f);float X=sp?.105f:li?.045f:.035f,Y=sp?.075f:li?.085f:.026f,Z=sp?.050f:li?.030f:.022f;f->htx=rr(f,-X,X);f->hty=rr(f,-Y,Y);f->htz=rr(f,-Z,Z);
  if(sp||li){if(f->htx*f->hmx>0&&rnd(f)<.6f)f->htx=-f->htx;if(f->hty*f->hmy>0&&rnd(f)<.6f)f->hty=-f->hty;}}} // rather change sides than stay
 float h=ap(dt,f->talk>.4f?.17f:f->lis>.6f?.26f:.38f);
 f->hmx+=(f->htx-f->hmx)*h;f->hmy+=(f->hty-f->hmy)*h;f->hmz+=(f->htz-f->hmz)*h;f->hx+=(f->hmx-f->hx)*h;f->hy+=(f->hmy-f->hy)*h;f->hz+=(f->hmz-f->hz)*h;float n=ap(dt,.06f);f->nodm+=(f->nodto-f->nodm)*n;f->nod+=(f->nodm-f->nod)*n;
 // eyes: hold, small jump, hold
 f->teye-=dt;if(f->teye<=0){f->teye=rr(f,.30f,1.8f);if(rnd(f)<.25f)f->tox=f->toy=0;else{f->tox=rr(f,-1,1);f->toy=rr(f,-.45f,.45f);}}float e=ap(dt,.014f);f->ex+=(f->tox-f->ex)*e;f->ey+=(f->toy-f->ey)*e;
 // now and then a short look away while not speaking, the head follows a little; often with a blink
 f->tgl-=dt;f->gl-=dt;if(f->talk>.25f){if(f->tgl<=0){f->gl=rr(f,.35f,.85f);f->tgl=f->gl+rr(f,1.1f,3.0f);f->gox=rr(f,.17f,.33f)*(rnd(f)<.5f?-1:1);f->goy=rr(f,-.14f,.10f);if(rnd(f)<.35f&&!f->bon)f->tblink=.02f;}}else if(f->lis>.5f){f->gl=0;if(f->tgl<2.f)f->tgl=2.f;}else if(f->tgl<=0){f->gl=rr(f,.45f,1.25f);f->tgl=f->gl+rr(f,1.9f,5.2f);f->gox=rr(f,.17f,.34f)*(rnd(f)<.5f?-1:1);f->goy=rr(f,-.11f,.06f);if(rnd(f)<.45f&&!f->bon)f->tblink=.02f;}
 {float x=f->gl>0?f->gox:0,y=f->gl>0?f->goy:0,q=ap(dt,.022f),w=ap(dt,.16f);f->gx+=(x-f->gx)*q;f->gy+=(y-f->gy)*q;f->gmx+=(x*.38f-f->gmx)*w;f->gmy+=(y*.35f-f->gmy)*w;f->ghx+=(f->gmx-f->ghx)*w;f->ghy+=(f->gmy-f->ghy)*w;}
 // blinks: irregular, sometimes two; never on top of one of the game's
 if(cl>.3f&&!f->bon){float m=rr(f,.9f,FC.every);if(f->tblink<m)f->tblink=m;}
 if(f->bon){f->bt+=dt/f->bdur;if(f->bt>.285f){f->bon=0;if(!f->twiceb&&rnd(f)<.15f){f->tblink=rr(f,.05f,.18f);f->twiceb=1;}else{f->twiceb=0;f->tblink=.7f+(rnd(f)+rnd(f))*FC.every*(f->talk>.4f?.65f:.95f);}}}
 else{f->tblink-=dt;if(f->tblink<=0){f->bon=1;f->bt=0;f->bdur=rr(f,.88f,1.25f);f->bdeep=rnd(f)<.18f?rr(f,.55f,.8f):rr(f,.93f,1);}}}
static void face(u8*ent){FC.calls++;u8*S=skel(ent);if(!S)return;u8*R=*(u8**)(S+0x248),*Q=*(u8**)(S+0x260);if(!R||!Q||*(u8**)(Q+0xc0)!=R||(*(u16*)(R+0x2030)&0x3fff)<300)return;Bone*g=*(Bone**)(Q+0xd8);if(!g)return;
 Face*f=slotof(S,R);if(!f||!f->ok)return;f->ent=ent;FC.fa=(u8*)FA;FC.fsize=sizeof(Face);FC.fnum=NFACE;u8*in=*(u8**)(R+0x2034);u32 nb=*(u16*)(R+0x2030)&0x3fff;V js=g[f->b[f->jaw]].p;for(int k=0;k<2;k++)if(js.x==f->sig[k].x&&js.y==f->sig[k].y&&js.z==f->sig[k].z){FC.twice++;return;}
 for(int i=0;i<NROW;i++){Bone*a=&g[f->b[i]],*p=&g[f->par[i]];V c=con(p->r);f->L[i].p=rot(c,sub(a->p,p->p));f->L[i].r=mul(c,a->r);V v=f->L[i].p;float n=a->r.x*a->r.x+a->r.y*a->r.y+a->r.z*a->r.z+a->r.w*a->r.w;
  if(!(v.x>-.25f&&v.x<.25f&&v.y>-.25f&&v.y<.25f&&v.z>-.25f&&v.z<.25f&&n>.9f&&n<1.1f)){FC.far_++;f->age=0;return;}} // the game does not move this face in detail: leave it alone
 u64 now;QueryPerformanceCounter(&now);float dt=f->q0?(float)((double)(now-f->q0)*tick):0;f->q0=now;if(!(dt>=0))dt=0;if(dt>.1f)dt=.1f;
 if(f->age==0)for(int i=0;i<NROW;i++)f->n[i]=f->L[i];
 float cl[2];for(int s=0;s<2;s++)cl[s]=len(tov(mul(f->L[f->lid[s]].r,con(f->n[f->lid[s]].r))));float c=cl[0]>cl[1]?cl[0]:cl[1];
 // the relaxed face is learned by watching: quickly at first, then slowly; not while speaking or blinking
 if(c<.3f||f->age>6){f->age+=dt;float w=f->age<2?dt/(f->age+dt+1e-4f):dt/(f->talk>.3f?70.f:14.f);if(c>=.3f)w=dt/60;for(int i=0;i<NROW;i++){Bone*n=&f->n[i];n->p=mix(n->p,f->L[i].p,w);n->r=slerp(n->r,f->L[i].r,w);}}
 {static const u8 dummy=0;(void)dummy;float mv=0;V x[4]={f->L[f->jaw].r,f->L[f->lid[0]].r,f->L[f->eye[0]].r,f->L[NROW/2].r};for(int k=0;k<4;k++){V d=x[k],o=f->was[k];float e=(d.x-o.x)*(d.x-o.x)+(d.y-o.y)*(d.y-o.y)+(d.z-o.z)*(d.z-o.z);mv+=e;f->was[k]=x[k];}
  f->still=mv>1e-12f?0:f->still+dt;V up=rot(g[f->head].r,v3(1,0,0));float to=f->still<1.5f&&up.z>.35f?1.f:0.f;f->alive+=(to-f->alive)*ap(dt,to>f->alive?.5f:.12f);if(to<f->alive&&f->alive<.02f)f->alive=0;if(f->alive<.5f)FC.asleep++;}
 place(f,dt);plan(f,dt,c);if(f->env>FC.env||FC.who==S){FC.env=f->env;FC.jaw=f->jaw_a;FC.talkv=f->talk;FC.who=S;}
 float sure=f->age/2.5f;if(sure>1)sure=1;sure*=f->alive;float k3[4];for(int i=0;i<4;i++)k3[i]=1+(FC.gain[i]-1)*sure;
 for(int i=0;i<NROW;i++){Bone*l=&f->L[i],*q=&f->G[i];if(f->pr[i]<0)*q=*l;else{Bone*p=&f->G[f->pr[i]];q->p=add(p->p,rot(p->r,l->p));q->r=mul(p->r,l->r);}}
 float bl=FC.blink*(f->bon?bump(f->bt)*f->bdeep:0)*sure+FC.fblink;float gk=FC.life>0?1.f:0.f,hk=FC.head*gk;V hv=v3(f->hx*hk*sure,f->hy*hk*sure,(f->hz*hk+FC.nod*f->nod*hk)*sure);V look=v3((FC.look*f->ex*FC.most+gk*(f->gx-f->ghx)+FC.feye[0])*sure-FC.hold*hv.x,0,(FC.look*f->ey*FC.most+gk*(f->gy-f->ghy)+FC.feye[1])*sure-FC.hold*hv.z);
 for(int i=0;i<NROW;i++){const Row*w=&ROW[i];Bone*l=&f->L[i];if(w->reg<3&&(k3[w->reg]>1.001f||k3[w->reg]<.999f)){float k=k3[w->reg]-1;Bone*n=&f->n[i];V d=sc(sub(l->p,n->p),k);float m=len(d);if(m>.006f)d=sc(d,.006f/m);l->p=add(l->p,d);V r=sc(tov(mul(l->r,con(n->r))),k);m=len(r);if(m>.25f)r=sc(r,.25f/m);l->r=nq(mul(fromv(r),l->r));}
  if(w->eye){int s=w->eye-1;float b=bl-cl[s];if(b>0){l->p=add(l->p,sc(v3(w->bs[0],w->bs[1],w->bs[2]),b));l->r=nq(mul(fromv(sc(v3(w->bv[0],w->bv[1],w->bv[2]),b)),l->r));}}}
 for(int s=0;s<2;s++){Bone*l=&f->L[f->eye[s]];l->r=nq(mul(fromv(look),l->r));}
 float t[NCH];for(int k=0;k<NCH;k++){float x=(FC.life*f->ch[k]+FC.talk*f->ac[k])*sure;x=x/sq(1+x*x*(k<=BOR?.30f:k==FROWN?.20f:.14f));t[k]=x+FC.force[k];} // soft limit: never more than a real face can do
 {float b=t[BIN]-t[FROWN]*.5f;if(b<t[BIN]&&t[BIN]>0)t[BIN]=b>0?b:0;}
 for(int i=0;i<NROW;i++){Bone*l=&f->L[i],*h=&f->H[i];if(f->pr[i]<0)*h=*l;else{Bone*p=&f->Hr[f->pr[i]];h->p=add(p->p,rot(p->r,l->p));h->r=mul(p->r,l->r);}f->Hr[i]=*h;const Row*w=&ROW[i];V d=v3(0,0,0);for(int k=0;k<NCH;k++){d.x+=w->d[k][0]*t[k];d.y+=w->d[k][1]*t[k];d.z+=w->d[k][2]*t[k];}h->p=add(h->p,d);
  // mouth, jaw and the skin around them (all of it below the nose): exactly the game's while speaking
  if(!w->eye){float m=(.026f-f->G[i].p.x)*50.f;m=w->reg==2||m>1?1:m<0?0:m;m*=f->say*FC.lock;if(m>0){h->p=mix(h->p,f->G[i].p,m);h->r=slerp(h->r,f->G[i].r,m);f->Hr[i].p=mix(f->Hr[i].p,f->G[i].p,m);f->Hr[i].r=h->r;}
   if(w->reg==2&&f->say>=1){float o=len(sub(h->p,f->G[i].p));if(o>FC.lipoff)FC.lipoff=o;}}}
 if(f->say>=1)FC.locked++;if(FC.who==S)FC.lip=f->say;
 {V v=v3(hv.x+gk*f->ghx*sure,hv.y,hv.z+gk*f->ghy*sure);u32 nk=*(u16*)(in+10*f->head);if(nk<f->head&&nk>0){V q=g[f->head].r;turnall(in,nb,g,nk,nq(mul(mul(q,fromv(sc(v,.38f))),con(q))));v=sc(v,.62f);}V hq=g[f->head].r;turnall(in,nb,g,f->head,nq(mul(mul(hq,fromv(v)),con(hq))));}
 V hp=g[f->head].p,hr=g[f->head].r;for(int i=0;i<NROW;i++){Bone*a=&g[f->b[i]];V p=add(hp,rot(hr,f->H[i].p));p.w=a->p.w;V r=nq(mul(hr,f->H[i].r));if(!isnum(p.x+p.y+p.z)||!isnum(r.x+r.y+r.z+r.w))continue;a->p=p;a->r=r;}
 f->sig[f->nsig&1]=g[f->b[f->jaw]].p;f->nsig++;FC.did++;}
// Faces=Off | Soft | On | Strong
static void face_level(char c,char d){FC.on=!(c=='0'||((c|32)=='o'&&(d|32)=='f'));} // Faces=On or Off
