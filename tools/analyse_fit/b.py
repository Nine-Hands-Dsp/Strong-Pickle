from fit import *; import a as A, di
from scipy.fft import rfft,irfft
SB=[d for d in A.SA if not any(abs(d['k'][1]-z)<.002 for z in(.4125,.675)) and all(abs(d['ing']-z)>.1 for z in(-11.4,-2.4,4.8))]
T=tgt(SB); BK=dict(k=[.5,.5,1,.5,1,0,1],ing=0)
SEG=[(20000,40000),(150000,40000),(330000,40000)]
np.set_printoptions(precision=3,suppress=True)
NF=131072; xin=np.concatenate([np.r_[di.di[a-2000:a+n]] for a,n in SEG])
def corr(y,ref=di.RG):
    out=[];o=0
    for a,n in SEG:
        yy=y[o+2000:o+2000+n]; o+=n+2000; r=ref[a:a+n]
        c=irfft(rfft(r,NF)*np.conj(rfft(yy,NF)),NF); w=np.concatenate([c[:120],c[-60:]]); k=np.argmax(np.abs(w)); m=np.abs(w[k]); 
        if 0<k<119: a0,b0,c0=np.abs(w[k-1:k+2]); m=b0+(a0-c0)**2/(8*(2*b0-a0-c0)+1e-12)
        out.append(m/np.sqrt((r@r)*(yy@yy)+1e-12))
    return np.array(out)
from scipy.signal import welch
FB=[80,100,125,160,200,250,315,400,500,630,800,1000,1250,1600,2000,2500,3150,4000]
def sp3(y):
    f,P=welch(y,48000,nperseg=4096); return np.array([10*np.log10(P[(f>=c/1.13)&(f<c*1.13)].mean()+1e-20) for c in FB])
def cut(y):
    o=0;z=[]
    for a,n in SEG: z.append(y[o+2000:o+2000+n]); o+=n+2000
    return np.concatenate(z)
RS=sp3(np.concatenate([di.RG[a:a+n] for a,n in SEG]))
def sl(y): e=sp3(cut(y))-RS; return np.mean(np.minimum(e*e,36))
def F(names,init,lam=25):
    def f(X):
        qs=[A.dec(x) for x in X]; n=len(SB); O=meas(np.concatenate([A.full(q,SB) for q in qs])); Y=rend(np.concatenate([A.full(q,[BK]) for q in qs]),xin)
        return [loss(O[i*n:i*n+n],T)+lam*(1-corr(Y[i]).mean())+.35*sl(Y[i])+1e-4*np.sum(np.square(X[i])) for i in range(len(X))]
    return f
if __name__=='__main__':
    q=json.load(open(sys.argv[1])); A.init.update(q)
    # recentrage
    f=F(A.names,A.init); print('depart',f([np.zeros(len(A.names))]),corr(rend(A.full(q,[BK]),xin)[0]))
    es=cma.CMAEvolutionStrategy(np.zeros(len(A.names)),float(sys.argv[4]),{'verbose':-9,'popsize':18,'seed':int(sys.argv[5])}); t=time.time()
    while time.time()-t<float(sys.argv[3]):
        X=es.ask(); es.tell(X,f(X))
        if es.countiter%40==0:
            q=A.dec(es.result.xbest); O=meas(A.full(q,SB)); print(es.countiter,'%.0fs'%(time.time()-t),'tot %.3f mes %.3f corr'%(es.result.fbest,loss(O,T)),corr(rend(A.full(q,[BK]),xin)[0])+0,'sp %.2f'%sl(rend(A.full(q,[BK]),xin)[0]),flush=True); json.dump({k:float(v) for k,v in q.items()},open(sys.argv[2],'w'),indent=1)
    print({k:round(v,3) for k,v in q.items()})
