import numpy as np, wave
sr=48000; dur=15.5; t=np.arange(int(sr*dur))/sr
def ss(a,b,x):
    u=np.clip((x-a)/(b-a),0,1); return u*u*u*(u*(u*6-15)+10)
left=1-ss(1.4,11.5,t)            # how far the thing still has to turn
rng=np.random.default_rng(34)
L=np.zeros_like(t); R=np.zeros_like(t)
# three tones in the ratio 8 : 34 : 41, smeared while the thing is turned away, pure when it arrives
for f,amp,on in ((8*8,0.30,ss(0.7,2.6,t)),(34*8,0.11,ss(2.0,4.2,t)),(41*8,0.08,ss(2.0,4.2,t))):
    for v in range(7):
        det=(v-3)/3*0.035+rng.uniform(-0.006,0.006)
        ph=2*np.pi*np.cumsum(f*(1+det*left))/sr+rng.uniform(0,6.28)
        s=amp/4*np.sin(ph)*on
        pan=0.5+(v-3)/8*(0.3+0.7*left)
        L+=s*(1-pan); R+=s*pan
# a soft bell when the numbers appear
k=np.clip(t-11.3,0,None)
bell=sum(a*np.sin(2*np.pi*f*k)*np.exp(-k*d) for f,a,d in ((544,0.09,1.1),(656,0.06,1.4),(1088,0.03,2.2)))*(t>=11.3)*np.clip(k/0.01,0,1)
L+=bell; R+=bell
fade=ss(0,0.4,t)*(1-ss(13.6,15.45,t))
x=np.stack([L*fade,R*fade],1); x*=0.6/np.abs(x).max()
w=wave.open('s.wav','wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x*32767).astype('<i2').tobytes()); w.close()
