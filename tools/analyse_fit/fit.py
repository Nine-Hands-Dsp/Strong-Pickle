import numpy as np, ctypes, json, cma, sys, time
lib=ctypes.CDLL('./m.so'); NP=lib.np(); N='HP1F HP1Q HP2F LP1F LP1Q G1 N1 HP3F LP2F LP2Q G2 N2 TA TLF TLQ TB THF TILTL TILTLF TILTH TILTHF SLP G3 N3 BIAS P1F P1Q P1G P2F P2Q P2G P3F P3Q P3G HSF HSG OHF OUT HP2Q HP3Q LP3F PPF PZF POF POQ'.split(); assert len(N)==NP; I={n:i for i,n in enumerate(N)}
dp=ctypes.POINTER(ctypes.c_double); fp=ctypes.POINTER(ctypes.c_float)
def meas(P,full=0):
    P=np.ascontiguousarray(P,float); O=np.zeros((len(P),38)); lib.meas(P.ctypes.data_as(dp),len(P),O.ctypes.data_as(dp),full); return O
def rend(P,x):
    P=np.ascontiguousarray(P,float); x=np.ascontiguousarray(x,np.float32); y=np.zeros((len(P),len(x)),np.float32); lib.rend(P.ctypes.data_as(dp),len(P),x.ctypes.data_as(fp),y.ctypes.data_as(fp),len(x)); return y
L=json.load(open('valid.json'))
D=[];seen=set()
for kd,n,p,d0,thd,hk,b,g in L:
    if p[11]<.79 or abs(p[21]-.35)<.02 and hk[0]>-44: continue
    k=tuple(p[:7])+(p[10],)
    if k in seen: continue
    seen.add(k); D.append(dict(k=np.array(p[:7]),ing=(p[10]-.5)*24,out=9 if p[11]>.95 else (-9.4 if p[11]<.85 else 0),d0=d0,thd=thd,hk=hk,b=b))
for d in D:   # niveau ramene a Loudness 5 / OUT 0 dB
    if d['k'][5]==1: d['d0']=-3.2
def tgt(ds): return np.array([d['b']+d['hk']+[0,d['d0'],d['thd']] for d in ds])
W=np.ones(38)*0; W[5:29]=1; W[4]=.3; W[31]=.25; W[32]=2.5; W[33]=.25; W[34]=1.2; W[36]=3; W[37]=2.5
def err(O,T):
    a=O.copy();b=T.copy(); a[:,:31]=np.maximum(a[:,:31],-50);b[:,:31]=np.maximum(b[:,:31],-50); a[:,31]=np.maximum(a[:,31],-50);b[:,31]=np.maximum(b[:,31],-50);a[:,33]=np.maximum(a[:,33],-50);b[:,33]=np.maximum(b[:,33],-50);a[:,34]=np.maximum(a[:,34],-30);b[:,34]=np.maximum(b[:,34],-30)
    e=(a-b)*W; w=np.where((np.minimum(a,b)[:,:31]<-25),.5,1.); e[:,:31]*=w; return e
def loss(O,T):
    e=np.abs(err(O,T)); return np.mean(np.where(e<3,e*e,6*e-9))   # Huber
def run(f,x0,s,it,pop=None,ver=''):
    es=cma.CMAEvolutionStrategy(x0,s,{'maxiter':it,'verbose':-9,'popsize':pop or 4+int(3*np.log(len(x0))),'seed':3}); t=time.time()
    while not es.stop():
        X=es.ask(); es.tell(X,f(X))
    print(ver,'loss %.4f -> it %d %.0fs'%(es.result.fbest,es.countiter,time.time()-t),flush=True); return es.result.xbest
