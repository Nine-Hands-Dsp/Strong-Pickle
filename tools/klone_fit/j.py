# calage conjoint (Levenberg-Marquardt) sur les deux analyses Klone
import os,pickle
from fit import *; import c2 as C, a as A
from new import ND
for d in D: d['src']=0
for d in ND: d['src']=1
KB=np.array([.5,.5,1,.5,1,0,1]); LN=['Loud','Sust','Filt','Scoop','Crunch','Voice','Clip']
def pch(x,y,t):
    x=np.asarray(x,float);y=np.asarray(y,float);n=len(x)
    if t<=x[0]: return y[0]
    if t>=x[-1]: return y[-1]
    i=min(int(np.searchsorted(x,t,side='left'))-1,n-2); h=np.diff(x);d=np.diff(y)/h
    def m(k):
        if k==0:return d[0]
        if k==n-1:return d[-1]
        a,b=d[k-1],d[k]
        if a*b<=0:return 0.
        w1=2*h[k]+h[k-1];w2=h[k]+2*h[k-1];return (w1+w2)/(w1/a+w2/b)
    H=h[i];s=(t-x[i])/H
    return y[i]*(2*s**3-3*s*s+1)+H*m(i)*(s**3-2*s*s+s)+y[i+1]*(3*s*s-2*s**3)+H*m(i+1)*(s**3-s*s)
LOGP={'HP1F','HP1Q','HP2F','HP2Q','HP3F','HP3Q','LP1F','LP1Q','LP2F','LP2Q','LP3F','N1','N2','N3','TLF','THF','SLP','PPF','PZF','P1F','P1Q','P2F','P2Q','P3F','P3Q','HSF','TLQ','POF','POQ','TILTLF','TILTHF'}
# modele : M['base'][nom] ; M['k'][i]={'x':[...],'y':{nom:[...]}}  (log ou dB)
def row(M,k,ing):
    p=np.zeros(NP)
    for n,v in M['base'].items(): p[I[n]]=v
    slp=0.
    for i,K in M['k'].items():
        for n,y in K['y'].items():
            v=pch(K['x'],y,k[i])
            if n=='SLP': slp=min(slp,v); continue   # deux passe-bas raides : le plus bas l'emporte
            if n in LOGP: p[I[n]]*=np.exp(v)
            else: p[I[n]]+=v
    p[I['G1']]+=ing; p[I['SLP']]*=np.exp(slp)
    for n in('N1','N2','N3'): p[I[n]]=min(30,max(1,p[I[n]]))
    p[I['SLP']]=min(22000,max(300,p[I['SLP']]))
    p[I['LP1Q']]=min(2.,p[I['LP1Q']]);p[I['LP2Q']]=min(2.,p[I['LP2Q']])
    for n in('POF','LP1F','LP2F','TLF','LP3F'): p[I[n]]=min(22000,max(20,p[I[n]]))
    return p
WB=np.array([0,0,0,.35,.6]+[1]*21+[.8,.7,.6,.5,.3])
def resid(O,T):
    a,b=O[:,:31],T[:,:31]; fl=-55; a=np.maximum(a,fl);b=np.maximum(b,fl); lv=np.minimum(a,b); w=WB*np.clip((lv+60)/35,.08,1)
    R=[(a-b)*w]
    for h,wt,f in ((31,.3,-50),(32,2.5,-50),(33,.3,-50),(34,1.2,-32)): R.append((np.maximum(O[:,h],f)-np.maximum(T[:,h],f))[:,None]*wt)
    R.append((O[:,36]-T[:,36])[:,None]*3); R.append((np.maximum(O[:,37],-40)-np.maximum(T[:,37],-40))[:,None]*1.5)
    r=np.hstack(R); return np.sign(r)*np.where(abs(r)<4,abs(r),np.sqrt(np.maximum(8*abs(r)-16,0)))  # Huber
RG=C.RS
def diR(P):
    Y=rend(P,C.xin); return np.array([np.r_[np.clip(C.sp3(C.cut(y))-RG,-6,6)*1.5,18*np.sqrt(np.maximum(1-C.cohv(y,C.di.RG),1e-4))*C.WT] for y in Y])
class Fit:
    def __init__(s,M,data,pars,di=False,reg=.05,smooth=.15):
        s.M=M;s.d=data;s.T=tgt(data);s.p=pars;s.di=di;s.reg=reg;s.sm=smooth
        s.x0=np.array([s.get(q) for q in pars]); s.sc=np.array([s.scale(q) for q in pars])
    def scale(s,q): n=q[-1] if q[0]=='b' else q[2]; return .15 if n in LOGP else (.02 if n=='BIAS' else 1.)
    def get(s,q):
        if q[0]=='b': v=s.M['base'][q[1]]; return np.log(v) if q[1] in LOGP else v
        return s.M['k'][q[1]]['y'][q[2]][q[3]]
    def put(s,x):
        import copy; M=copy.deepcopy(s.M)
        for q,v in zip(s.p,x):
            if q[0]=='b': M['base'][q[1]]=float(np.exp(v) if q[1] in LOGP else v)
            else: M['k'][q[1]]['y'][q[2]][q[3]]=float(v)
        return M
    def rows(s,x): M=s.put(x); return np.array([row(M,d['k'],d['ing']) for d in s.d]),row(M,KB,0)
    def pri(s,x):
        r=[s.reg*(x-s.x0)/s.sc]; idx={q:i for i,q in enumerate(s.p)}; e=[]
        for q,i in idx.items():      # douceur des courbes de potard
            if q[0]=='k':
                K=s.M['k'][q[1]]; g=lambda j:x[idx[('k',q[1],q[2],j)]] if ('k',q[1],q[2],j) in idx else K['y'][q[2]][j]
                j=q[3]
                if 0<j<len(K['x'])-1:
                    X=K['x'];a=(g(j)-g(j-1))/(X[j]-X[j-1]);b=(g(j+1)-g(j))/(X[j+1]-X[j]); e.append(s.sm*(b-a)*.1/s.sc[i])
        return np.r_[r[0],e]
    def run(s,it=6,ver=''):
        x=s.x0.copy();lam=.05;P,PB=s.rows(x);O=meas(P);R=resid(O,s.T);Dv=diR([PB])[0] if s.di else np.zeros(0)
        cost=lambda R,Dv,x:np.sum(R**2)+np.sum(Dv**2)+np.sum(s.pri(x)**2)
        c=cost(R,Dv,x); print(ver,'n',len(s.p),'data',len(s.d),'depart %.1f'%c,flush=True); t=time.time()
        for k in range(it):
            n=len(x);J=np.zeros((R.size+Dv.size,n));PP=[];ref=[];PD=[]
            for j in range(n):
                xx=x.copy();h=.15*s.sc[j];xx[j]+=h;Pj,Bj=s.rows(xx);ch=np.where(np.any(abs(Pj-P)>1e-12,1))[0]
                PP+=list(Pj[ch]);ref+=[(j,i,h) for i in ch];PD.append(Bj)
            OO=meas(np.array(PP)); m=R.shape[1]; RR=resid(OO,s.T[[r[1] for r in ref]])
            for (j,i,h),r in zip(ref,RR): J[i*m:i*m+m,j]=(r-R[i])/h
            if s.di:
                DD=diR(np.array(PD))
                for j in range(n): J[R.size:,j]=(DD[j]-Dv)/(.15*s.sc[j])
            p0=s.pri(x);Jp=np.zeros((len(p0),n))
            for j in range(n): xx=x.copy();xx[j]+=1e-4*s.sc[j];Jp[:,j]=(s.pri(xx)-p0)/(1e-4*s.sc[j])
            JJ=np.vstack([J,Jp])*s.sc; r=np.r_[R.ravel(),Dv,p0]; H=JJ.T@JJ;g=JJ.T@r; ok=False
            for _ in range(5):
                dx=-np.linalg.solve(H+lam*np.diag(np.diag(H)+1e-3),g); dx=np.clip(dx,-2.5,2.5); xn=x+dx*s.sc
                P2,PB2=s.rows(xn);R2=resid(meas(P2),s.T);D2=diR([PB2])[0] if s.di else Dv;c2=cost(R2,D2,xn)
                if c2<c: ok=True;break
                lam*=4
            if not ok: break
            gain=(c-c2)/c; x,P,R,Dv,c=xn,P2,R2,D2,c2;lam=max(1e-4,lam/3); print('  it',k,'%.1f'%c,'par essai %.2f'%(np.sum(R**2)/len(s.d)),'%.0fs'%(time.time()-t),flush=True)
            if gain<.003: break
        s.M=s.put(x);s.R=R;s.O=meas(s.rows(x)[0]);return s.M
def load(f): M=json.load(open(f)); M['k']={int(k):v for k,v in M['k'].items()}; return M
def save(M,f): json.dump(M,open(f,'w'),indent=1)
def rep(M,ds,full=1):
    O=meas(np.array([row(M,d['k'],d['ing']) for d in ds]),full);T=tgt(ds);out=[]
    for o,t,d in zip(O,T,ds):
        e=np.maximum(o[3:30],-45)-np.maximum(t[3:30],-45); out.append((np.sqrt(np.mean(e**2)),np.max(abs(e[4:21])),o[36]-t[36],o[32],t[32],np.round(e).astype(int)))
    return out
def at(ip): return [d for d in D+ND if d['k'][0]==.5 and d['ing']==0 and all(abs(d['k'][j]-KB[j])<1e-6 for j in range(7) if j not in(1,ip))]
