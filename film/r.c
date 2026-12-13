#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 46
#define W 2.55f
#define E 3.4f
typedef struct{float x,y,z;}v3;
static inline v3 V(float x,float y,float z){v3 r={x,y,z};return r;}
static inline v3 add(v3 a,v3 b){return V(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline v3 mul(v3 a,float s){return V(a.x*s,a.y*s,a.z*s);}
static inline v3 had(v3 a,v3 b){return V(a.x*b.x,a.y*b.y,a.z*b.z);}
static inline float dot(v3 a,v3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline v3 norm(v3 a){return mul(a,1/sqrtf(dot(a,a)));}
static unsigned char G[N*N*N];
static float CO,SI;
static inline v3 toObj(v3 p){return V(CO*p.x-SI*p.z,p.y,SI*p.x+CO*p.z);}
static inline v3 toWorld(v3 p){return V(CO*p.x+SI*p.z,p.y,-SI*p.x+CO*p.z);}
/* walk the voxel grid; k = cube size as a fraction of the cell */
static int trace(v3 ro,v3 rd,float k,float *tout,v3 *nout){
  v3 o=toObj(ro),d=toObj(rd); float oo[3]={o.x,o.y,o.z},dd[3]={d.x,d.y,d.z},inv[3];
  float t0=1e-4f,t1=1e9f;
  for(int a=0;a<3;a++){ if(fabsf(dd[a])<1e-7f) dd[a]=1e-7f; inv[a]=1/dd[a];
    float u=(-1-oo[a])*inv[a],v=(1-oo[a])*inv[a]; if(u>v){float s=u;u=v;v=s;} if(u>t0)t0=u; if(v<t1)t1=v; }
  if(t0>=t1) return 0;
  const float cell=2.f/N; int c[3],st[3]; float tm[3],td[3];
  for(int a=0;a<3;a++){ float p=oo[a]+dd[a]*(t0+1e-5f); c[a]=(int)floorf((p+1)/cell); if(c[a]<0)c[a]=0; if(c[a]>N-1)c[a]=N-1;
    st[a]=dd[a]>0?1:-1; tm[a]=(-1+(c[a]+(dd[a]>0))*cell-oo[a])*inv[a]; td[a]=cell*fabsf(inv[a]); }
  for(;;){
    if(G[(c[0]*N+c[1])*N+c[2]]){
      float n0=-1e9f,n1=1e9f; int ax=0;
      for(int a=0;a<3;a++){ float m=-1+(c[a]+.5f)*cell,h=.5f*cell*k;
        float u=(m-h-oo[a])*inv[a],v=(m+h-oo[a])*inv[a]; if(u>v){float s=u;u=v;v=s;} if(u>n0){n0=u;ax=a;} if(v<n1)n1=v; }
      if(n0<n1 && n0>1e-4f){ if(tout){ *tout=n0; float n[3]={0,0,0}; n[ax]=dd[ax]>0?-1:1; *nout=toWorld(V(n[0],n[1],n[2])); } return 1; }
    }
    int a=tm[0]<tm[1]?(tm[0]<tm[2]?0:2):(tm[1]<tm[2]?1:2);
    if(tm[a]>t1) return 0; c[a]+=st[a]; if(c[a]<0||c[a]>=N) return 0; tm[a]+=td[a];
  }
}
static int planes(v3 ro,v3 rd,float *t,v3 *n,int *id){
  int hit=0; *t=1e9f;
  float o[3]={ro.x,ro.y,ro.z},d[3]={rd.x,rd.y,rd.z};
  for(int a=0;a<3;a++){ if(d[a]>=0) continue; float u=(-W-o[a])/d[a]; if(u<1e-4f||u>=*t) continue;
    int b=(a+1)%3,c=(a+2)%3; float pb=o[b]+d[b]*u,pc=o[c]+d[c]*u;
    if(pb<-W-1e-3f||pb>E||pc<-W-1e-3f||pc>E) continue;
    *t=u; float m[3]={0,0,0}; m[a]=1; *n=V(m[0],m[1],m[2]); *id=a; hit=1; }
  return hit;
}
static float hashf(int x,int y,int z){ unsigned h=x*374761393u+y*668265263u+z*1274126177u; h=(h^(h>>13))*1103515245u; return ((h^(h>>16))&0xffff)/65535.f; }
static float noise(v3 p){ int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z); float fx=p.x-x,fy=p.y-y,fz=p.z-z;
  fx=fx*fx*(3-2*fx); fy=fy*fy*(3-2*fy); fz=fz*fz*(3-2*fz); float r=0;
  for(int i=0;i<8;i++) r+=hashf(x+(i&1),y+(i>>1&1),z+(i>>2))*((i&1)?fx:1-fx)*((i&2)?fy:1-fy)*((i&4)?fz:1-fz);
  return r; }
static float ss(float a,float b,float x){ float t=(x-a)/(b-a); t=t<0?0:t>1?1:t; return t*t*t*(t*(t*6-15)+10); }
int main(int argc,char**argv){
  FILE*f=fopen("vox.bin","rb"); if(!f||fread(G,1,sizeof G,f)!=sizeof G) return 1; fclose(f);
  int first=atoi(argv[1]),last=atoi(argv[2]),S=atoi(argv[3]),SS=atoi(argv[4]);
  unsigned char*img=malloc(S*S*3);
  const v3 LD[3]={{0,0,1},{1,0,0},{0,1,0}};  /* lamp for the back wall, side wall, floor */
  const v3 LC[3]={{1.0f,.92f,.80f},{.97f,.93f,.87f},{1.0f,.94f,.85f}};
  const v3 wallA={.70f,.66f,.58f}, gold={.78f,.44f,.09f};
  const int axisLight[3]={1,2,0};  /* plane axis x,y,z -> its lamp */
  for(int fr=first;fr<last;fr++){
    float t=fr/30.f;
    float th=-4.4f*(1-ss(1.4f,11.5f,t)); CO=cosf(th); SI=sinf(th);
    float I[3]; I[0]=I[1]=.34f+.66f*ss(2.0f,4.2f,t); I[2]=.55f+.45f*ss(.7f,2.6f,t);
    float appear=1, zoom=ss(0,11.5f,t);
    float sc=(138+9*zoom)*S/1080.f, D=18, cy=505.f*S/1080.f, focal=sc*D;
    const float K=.70710678f,ce=.8660254f,se=.5f;
    v3 cd=V(ce*K,se,ce*K), cam=mul(cd,D), right=V(K,0,-K), up=V(-se*K,ce,-se*K), fwd=mul(cd,-1);
    #pragma omp parallel for schedule(dynamic,4)
    for(int py=0;py<S;py++) for(int px=0;px<S;px++){
      v3 acc={0,0,0}; unsigned rs=(unsigned)(px*73856093u^py*19349663u)|1;
      for(int sy=0;sy<SS;sy++) for(int sx=0;sx<SS;sx++){
        float x=px+(sx+.5f)/SS-S*.5f, y=py+(sy+.5f)/SS-cy;
        v3 rd=norm(add(fwd,add(mul(right,x/focal),mul(up,-y/focal))));
        float tc=1e9f,tp; v3 nc,np; int id=0;
        int hc=trace(cam,rd,.82f,&tc,&nc), hp=planes(cam,rd,&tp,&np,&id);
        v3 col;
        v3 ld[3]; for(int l=0;l<3;l++){ rs^=rs<<13; rs^=rs>>17; rs^=rs<<5; float a=(rs&1023)/1023.f*6.2831853f, r=sqrtf((rs>>10&1023)/1023.f)*.0022f;
          v3 u=(l==2)?V(1,0,0):V(0,1,0), w=(l==0)?V(1,0,0):V(0,0,1); ld[l]=norm(add(LD[l],add(mul(u,r*cosf(a)),mul(w,r*sinf(a))))); }
        if(hc && (!hp||tc<tp)){
          v3 p=add(cam,mul(rd,tc)), n=nc, q=add(p,mul(n,.002f));
          col=mul(gold,.030f*appear+.05f*(I[0]+I[1]+I[2])/3);
          for(int l=0;l<3;l++){ float nl=dot(n,ld[l]); if(I[l]<=0||nl<=0) continue; if(trace(q,ld[l],.82f,NULL,NULL)) continue;
            v3 h=norm(add(ld[l],mul(rd,-1))); float sp=powf(fmaxf(0,dot(n,h)),70);
            { const float w[3]={.78f,.30f,.55f}; col=add(col,mul(had(LC[l],gold),I[l]*w[l]*(.62f*nl+1.9f*sp))); } }
          v3 rr=add(rd,mul(n,-2*dot(rd,n))); float tr; v3 nr; int ir;
          if(planes(q,rr,&tr,&nr,&ir)) col=add(col,mul(had(gold,wallA),.26f*I[axisLight[ir]]));
          float edge=powf(1-fmaxf(0,-dot(rd,n)),3);
          col=add(col,mul(gold,edge*(.12f*appear)));
        } else if(hp){
          v3 p=add(cam,mul(rd,tp)), q=add(p,mul(np,.002f)); int l=axisLight[id];
          float tex=.95f+.07f*noise(mul(p,9))+.035f*noise(mul(p,41));
          float lit=(I[l]>0 && !trace(q,ld[l],1.03f,NULL,NULL))?1:0;
          float pp[3]={p.x,p.y,p.z}; float near=fminf(pp[(id+1)%3]+W,pp[(id+2)%3]+W);
          float ao=1-.32f*expf(-near/.45f);
          float u1=pp[(id+1)%3]-.1f, u2=pp[(id+2)%3]-.1f, r2=(u1*u1+u2*u2)/6.2f; float fall=exp(-r2*r2*.9f)*(1.04f-.05f*(u1*u1+u2*u2));
          if(fall<0) fall=0;
          col=add(mul(had(wallA,LC[l]),tex*ao*fall*(.020f*I[l]+lit*I[l]*.52f)), V(.0029f,.0032f,.0042f));
        } else {
          float dx=(px-S*.5f)/S,dy=(py-S*.46f)/S; float g=fmaxf(0,1-1.5f*sqrtf(dx*dx+dy*dy));
          col=mul(V(.009f,.010f,.013f),.35f+g);
        }
        acc=add(acc,col);
      }
      acc=mul(acc,1.f/(SS*SS));
      float dx=(px-S*.5f)/S,dy=(py-S*.5f)/S, vig=1-.35f*(dx*dx+dy*dy);
      float c[3]={acc.x*vig,acc.y*vig,acc.z*vig};
      float grain=(hashf(px,py,fr)-.5f)*2.2f;
      for(int k=0;k<3;k++){ float v=c[k]*.95f; v=(v*(2.51f*v+.03f))/(v*(2.43f*v+.59f)+.14f); v=v<0?0:v>1?1:v;
        float o=powf(v,1/2.2f)*255+grain; img[(py*S+px)*3+k]=o<0?0:o>255?255:(unsigned char)(o+.5f); }
    }
    fwrite(img,1,S*S*3,stdout);
  }
  return 0;
}
