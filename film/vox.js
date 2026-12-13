const fs=require('fs'); globalThis.SIZE=1080;
eval(fs.readFileSync(__dirname+'/shadow.js','utf8')+';globalThis.T=shadowThing;');
let s=34; const t=T(()=>(s=(s*16807)%2147483647)/2147483647), N=t.N, g=Buffer.alloc(N*N*N);
for(const [x,y,z] of t.keep){ const i=v=>Math.round((v+1)*N/2-0.5); g[(i(x)*N+i(y))*N+i(z)]=1; }
fs.writeFileSync('vox.bin',g); console.log(N,t.keep.length,t.missing);
