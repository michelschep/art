/* Numbers as Shadows. One thing made of small cubes, three parallel lights, three shadows:
   41 (the field), 34 (the points of y^2 = x^3 - 3x over it) and 8 (the trace of Frobenius): 34 = 41 + 1 - 8. */
const DIGITS={
  '1':[[[0.18,0.74],[0.55,1],[0.55,0]]],
  '3':[[[0.06,0.86],[0.3,1],[0.7,1],[0.94,0.82],[0.9,0.62],[0.62,0.5],[0.38,0.5]],[[0.62,0.5],[0.94,0.36],[0.94,0.16],[0.7,0],[0.3,0],[0.06,0.14]]],
  '4':[[[0.74,0],[0.74,1],[0.02,0.32],[1,0.32]]],
  '8':[[[0.3,0.52],[0.1,0.66],[0.1,0.86],[0.3,1],[0.7,1],[0.9,0.86],[0.9,0.66],[0.7,0.52],[0.3,0.52],[0.06,0.36],[0.06,0.14],[0.3,0],[0.7,0],[0.94,0.14],[0.94,0.36],[0.7,0.52]]]
};
/* is (u,v), both in [-1,1] with v up, inside the written number? */
function inNumber(text,u,v,{T,H,W1,W2,G}){
  const n=text.length, w=n===1?W1:W2, gap=G, h=H, total=n*w+(n-1)*gap;
  for(let k=0;k<n;k++){
    const x0=-total/2+k*(w+gap);
    for(const line of DIGITS[text[k]]) for(let i=1;i<line.length;i++){
      const ax=x0+line[i-1][0]*w, ay=(line[i-1][1]-0.5)*h, bx=x0+line[i][0]*w, by=(line[i][1]-0.5)*h;
      const t=Math.max(0,Math.min(1,((u-ax)*(bx-ax)+(v-ay)*(by-ay))/((bx-ax)**2+(by-ay)**2)));
      if(Math.hypot(u-ax-t*(bx-ax),v-ay-t*(by-ay))<T) return true;
    }
  }
  return false;
}
function shadowThing(rand){
  const N=46, c=i=>-1+(i+0.5)*2/N;
  /* stroke widths and sizes were searched numerically so that all three shadows come out whole */
  const wall={T:0.151,H:1.532,W1:1.259,W2:0.726,G:0.235}, floor={T:0.166,H:1.105,W1:1.194,W2:0.784,G:0.281};
  const co=Math.cos(-0.31), si=Math.sin(-0.31);
  const A=[],B=[],C=[];  /* A[x][y] back wall, B[z][y] side wall, C[x][z] floor */
  for(let i=0;i<N;i++){ A.push([]); B.push([]); C.push([]);
    for(let j=0;j<N;j++){
      A[i][j]=inNumber('34',c(i),c(j),wall);
      B[i][j]=inNumber('8',-c(i),c(j),wall);
      const x=c(i)-0.048, z=c(j)-0.081;
      C[i][j]=inNumber('41',co*x+si*z,si*x-co*z,floor);
    } }
  const vox=[], na=new Int32Array(N*N), nb=new Int32Array(N*N), nc=new Int32Array(N*N);
  for(let x=0;x<N;x++) for(let y=0;y<N;y++){ if(!A[x][y]) continue;
    for(let z=0;z<N;z++) if(B[z][y]&&C[x][z]){ vox.push([x,y,z,rand()]); na[x*N+y]++; nb[z*N+y]++; nc[x*N+z]++; } }
  const missing=[[A,na],[B,nb],[C,nc]].map(([M,n])=>{ let m=0; for(let i=0;i<N;i++) for(let j=0;j<N;j++) if(M[i][j]&&!n[i*N+j]) m++; return m; });
  /* take away every cube that no shadow needs */
  vox.sort((a,b)=>a[3]-b[3]);
  const keep=[];
  for(const [x,y,z] of vox){ const a=x*N+y, b=z*N+y, d=x*N+z;
    if(na[a]>1&&nb[b]>1&&nc[d]>1){ na[a]--; nb[b]--; nc[d]--; } else keep.push([c(x),c(y),c(z),rand()]); }
  return {N,keep,missing,full:vox.length};
}
function numbersAsShadows(p){
  const thing=shadowThing(()=>p.random()), h=1/thing.N, ctx=p.drawingContext;
  const W=2.55, E=1.45, sc=158, cx=540, cy=470, K=Math.SQRT1_2, ce=Math.cos(Math.PI/6), se=Math.sin(Math.PI/6);
  const scr=(x,y,z)=>[cx+sc*(x-z)*K, cy+sc*((x+z)*K*se-y*ce)];
  const poly=(pts,fill)=>{ ctx.beginPath(); pts.forEach((q,i)=>i?ctx.lineTo(q[0],q[1]):ctx.moveTo(q[0],q[1])); ctx.closePath(); if(fill){ ctx.fillStyle=fill; ctx.fill(); } };
  const hull=q=>{ q.sort((a,b)=>a[0]-b[0]||a[1]-b[1]); const cr=(o,a,b)=>(a[0]-o[0])*(b[1]-o[1])-(a[1]-o[1])*(b[0]-o[0]);
    const half=l=>{ const r=[]; for(const v of l){ while(r.length>1&&cr(r[r.length-2],r[r.length-1],v)<=0) r.pop(); r.push(v); } r.pop(); return r; };
    return half(q).concat(half(q.slice().reverse())); };
  const HOLD=90, TURN=420; let f=0;
  const draw=th=>{
    const co=Math.cos(th), si=Math.sin(th), rot=(x,y,z)=>[co*x+si*z, y, -si*x+co*z];
    ctx.fillStyle='#0d0e11'; ctx.fillRect(0,0,SIZE,SIZE);
    const planes=[
      {quad:[[-W,-W,-W],[E,-W,-W],[E,E,-W],[-W,E,-W]], cast:(x,y,z)=>scr(x,y,-W), tone:['#d9d3c5','#b9b3a6']},
      {quad:[[-W,-W,-W],[-W,-W,E],[-W,E,E],[-W,E,-W]], cast:(x,y,z)=>scr(-W,y,z), tone:['#c6c0b2','#a39e92']},
      {quad:[[-W,-W,-W],[E,-W,-W],[E,-W,E],[-W,-W,E]], cast:(x,y,z)=>scr(x,-W,z), tone:['#aca697','#8e897d']}];
    /* corners of every cube after turning */
    const cubes=thing.keep.map(([x,y,z,t])=>{ const full=[];
      for(let m=0;m<8;m++) full.push(rot(x+(m&1?h:-h), y+(m&2?h:-h), z+(m&4?h:-h)));
      return {p:rot(x,y,z), full, t}; });
    for(const pl of planes){
      const q=pl.quad.map(v=>scr(...v)), g=ctx.createLinearGradient(q[2][0],q[2][1],q[0][0],q[0][1]);
      g.addColorStop(0,pl.tone[0]); g.addColorStop(1,pl.tone[1]); poly(q,g);
      ctx.beginPath();
      for(const cu of cubes){ const s=hull(cu.full.map(v=>pl.cast(...v))); s.forEach((v,i)=>i?ctx.lineTo(v[0],v[1]):ctx.moveTo(v[0],v[1])); ctx.closePath(); }
      ctx.fillStyle='#17181c'; ctx.fill('nonzero'); ctx.strokeStyle='#17181c'; ctx.lineWidth=0.8; ctx.stroke();
    }
    /* the thing itself */
    const k=0.8*h;
    cubes.sort((a,b)=>(a.p[0]+a.p[2])*K*ce+a.p[1]*se-((b.p[0]+b.p[2])*K*ce+b.p[1]*se));
    const axes=[[co,0,-si],[0,1,0],[si,0,co]], view=[K*ce,se,K*ce], light=[0.25,0.85,0.55];
    for(const cu of cubes){
      for(let a=0;a<3;a++){
        const n=axes[a], sign=n[0]*view[0]+n[1]*view[1]+n[2]*view[2]>0?1:-1, u=axes[(a+1)%3], v=axes[(a+2)%3];
        const dif=Math.max(0,sign*(n[0]*light[0]+n[1]*light[1]+n[2]*light[2])), l=0.34+0.72*dif+(cu.t-0.5)*0.22;
        const face=[[1,1],[-1,1],[-1,-1],[1,-1]].map(([i,j])=>scr(cu.p[0]+k*(sign*n[0]+i*u[0]+j*v[0]), cu.p[1]+k*(sign*n[1]+i*u[1]+j*v[1]), cu.p[2]+k*(sign*n[2]+i*u[2]+j*v[2])));
        poly(face,'rgb('+Math.min(255,222*l|0)+','+Math.min(255,162*l|0)+','+Math.min(255,66*l|0)+')');
      }
    }
  };
  /* one full turn: the two walls only read 34 and 8 when the thing faces its lights */
  return ()=>{ f++; const t=Math.min(1,f/TURN), e=t*t*(3-2*t); draw(Math.PI*2*e); return f>=TURN+HOLD; };
}
