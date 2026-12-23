import b as Bm; from b import *
from scipy.fft import rfft as RF
NP2=2048; win=np.hanning(NP2); FBC=[100,125,160,200,250,315,400,500,630,800,1000,1250,1600,2000,2500,3150,4000]; fq=np.fft.rfftfreq(NP2,1/48000); MK=[(fq>=c/1.13)&(fq<c*1.13) for c in FBC]; WT=np.r_[np.ones(13),.7,.6,.5,.4]
def frames(x): return np.lib.stride_tricks.sliding_window_view(x,NP2)[::512]*win
def cohv(y,ref,SEG=SEG):
    o=0;cs=[]
    # retard global par correlation
    ys=[];rs=[]
    for a,n in SEG: ys.append(y[o+2000:o+2000+n]); rs.append(ref[a:a+n]); o+=n+2000
    c=sum(irfft(RF(r,NF)*np.conj(RF(yy,NF)),NF) for r,yy in zip(rs,ys)); k=int(np.argmax(np.abs(np.r_[c[:120],c[-60:]]))); k=k if k<120 else k-180
    Y=np.concatenate([RF(frames(np.roll(yy,k))) for yy in ys]); R=np.concatenate([RF(frames(r)) for r in rs])
    S=(R*np.conj(Y)).sum(0); a=(np.abs(Y)**2).sum(0); b=(np.abs(R)**2).sum(0)
    # coherence raie par raie, ponderee par l'energie
    g=np.abs(S)**2/(a*b+1e-20); return np.array([np.sum(g[m]*b[m])/np.sum(b[m]) for m in MK])
def F2(T,SB,lam=40):
    def f(X):
        qs=[A.dec(x) for x in X]; n=len(SB); O=meas(np.concatenate([A.full(q,SB) for q in qs])); Y=rend(np.concatenate([A.full(q,[BK]) for q in qs]),xin)
        return [loss(O[i*n:i*n+n],T)+.35*sl(Y[i])+lam*(1-np.average(cohv(Y[i],di.RG),weights=WT))+1e-4*np.sum(np.square(X[i])) for i in range(len(X))]
    return f
if __name__=='__main__':
    q=json.load(open(sys.argv[1])); A.init.update(q); A.hi.update(HP1Q=3,HP2Q=3,HP3Q=3); A.sc.update({n:.2 for n in A.logn}); A.sc.update(TB=1e-3,TA=6)
    ci=np.concatenate([di.CI[a-2000:a+n] for a,n in SEG]); print('1.9.2  coh',cohv(ci,di.RG).round(2),'sp',np.round(sp3(cut(ci))-RS,1))
    f=F2(T,SB); print('depart',f([np.zeros(len(A.names))]))
    es=cma.CMAEvolutionStrategy(np.zeros(len(A.names)),float(sys.argv[4]),{'verbose':-9,'popsize':18,'seed':int(sys.argv[5])}); t=time.time()
    while time.time()-t<float(sys.argv[3]):
        X=es.ask(); es.tell(X,f(X))
        if es.countiter%40==0:
            q=A.dec(es.result.xbest); y=rend(A.full(q,[BK]),xin)[0]; print(es.countiter,'%.0fs'%(time.time()-t),'tot %.3f mes %.3f sp %.2f coh'%(es.result.fbest,loss(meas(A.full(q,SB)),T),sl(y)),cohv(y,di.RG).round(2),flush=True); json.dump({k:float(v) for k,v in q.items()},open(sys.argv[2],'w'),indent=1)
    print({k:round(float(v),3) for k,v in q.items()}); print(np.round(sp3(cut(y))-RS,1))
