from fit import *; import c2 as C, time
E=ctypes.CDLL('./eng.so')
def eng(k,x,gate=0,oct=0,sr=48000):
    k=np.array(k,np.float32); x=np.ascontiguousarray(x,np.float32); y=np.zeros_like(x); E.eng(k.ctypes.data_as(fp),gate,oct,x.ctypes.data_as(fp),y.ctypes.data_as(fp),len(x),ctypes.c_double(sr)); return y
if __name__=='__main__':
    lib.essext.argtypes=[fp,dp]; n=48000*3; sig=np.zeros(n,np.float32); lib.esssig(sig.ctypes.data_as(fp)); pre=np.zeros(9600,np.float32)
    lab=['Loud','Sust','Filt','Scoop','Crunch','Voice','Clip']; b=[.5,.5,1,.5,1,0,1]; rows=[]; bd=[]
    for d in D:
        g=10**(d['ing']/20); y=eng(d['k'],np.r_[pre,sig*g])[9600:]; o=np.zeros(38); y=np.ascontiguousarray(y); lib.essext(y.ctypes.data_as(fp),o.ctypes.data_as(dp))
        t=np.arange(24000)/48000; s=eng(d['k'],.125*g*np.sin(2*np.pi*440*t))[-9600:]; d0=20*np.log10(np.std(s)/(.125/2**.5))
        e=np.maximum(o[3:30],-45)-np.maximum(np.array(d['b'])[3:30],-45); eq=np.sqrt(np.mean(e**2)); rows.append(eq)
        ch=[lab[i]+' %.2f'%d['k'][i] for i in range(7) if abs(d['k'][i]-b[i])>1e-6] or ['base %+.0f dB'%d['ing']]
        dd=d0-d['d0']; bd.append(abs(dd)); print('%-14s eqDiff %.2f dB  max(100-4k) %.1f  niveau %+.1f  H3 %+.1f'%(ch[0],eq,np.max(np.abs(e[4:21])),dd,o[32]-d['hk'][1]))
    print('MOYENNE eqDiff %.2f dB (tolerance Klone 12 = note 0), niveau %.2f dB'%(np.mean(rows),np.mean(bd)))
    old=json.load(open(C.di.B+'cible/paired.json'))['results']; P=json.load(open(C.di.B+'reference/plan.json'))
    H=[(70000,60000),(200000,60000),(270000,50000)]
    for nm,ref,k in (('base',C.di.RG,[.5,.5,1,.5,1,0,1]),('Voice 10',C.di.RV,[.5,.5,1,.5,1,1,1])):
        x=np.concatenate([C.di.di[a-2000:a+n] for a,n in H]); y=eng(k,x); C.NF=131072
        print('GUITARE HORS CALAGE',nm,C.cohv(y,ref,H).round(2)); yy=np.concatenate([y[i*62000+2000 if i<2 else 126000:][:H[i][1]] for i in range(3)])
        rr=np.concatenate([ref[a:a+n] for a,n in H]); print('  ecart spectre',np.round(C.sp3(yy)-C.sp3(rr),1),'niveau %.2f dB'%(20*np.log10(np.std(yy)/np.std(rr))))
    x=C.di.CI; print('1.9.2 idem',C.cohv(np.concatenate([x[a-2000:a+n] for a,n in H]),C.di.RG,H).round(2))
    x=C.di.di[:240000]; rng=np.random.default_rng(0); mx=0
    for i in range(60):
        for sr in ((44100,48000,96000,192000)[i%4],): y=eng(rng.choice([0,.02,.1,.3,.5,.55,.8,1],7),x[:48000]*rng.choice([.01,1,8]),int(i%4),int(i%3),sr); assert np.isfinite(y).all(); mx=max(mx,abs(y).max())
    print('stable, crete max %.2f'%mx)
    for oc in (0,1,2): y=eng([.5,.5,.5,.5,.5,0,1],x,1,oc); print('octave',oc,'%.1f dB'%(20*np.log10(np.std(y))))
    for L in (0,.5,1): print('loud',L,'%.1f'%(20*np.log10(np.std(eng([L,.5,.5,.5,.5,0,1],x))+1e-9)),end=' ')
    z=eng([.5,1,1,.5,1,0,1],np.zeros(96000)); print('\nbruit silence',abs(z[48000:]).max())
    t=time.time(); eng([.5]*7,np.tile(x,2)); print('CPU mono %.1f %%'%(100*(time.time()-t)/10))
