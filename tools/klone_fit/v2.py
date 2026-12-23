from p import *; import c2 as C
v=[d for d in D if d['k'][5]==1][0]; T=tgt([v]); G.update(json.load(open('d.json')))
fr={'G1':('a',4),'G2':('a',4),'G3':('a',4),'HP1F':('m',.3),'HP2F':('m',.3),'HP3F':('m',.3),'LP1F':('m',.4),'LP2F':('m',.4),'N1':('m',.3),'N2':('m',.3),'THF':('m',.6),'TLF':('m',.4),'TA':('a',4),'TILTL':('a',3),'TILTH':('a',3),'PPF':('m',.4),'LP3F':('m',.3)}
nm=list(fr)
def mk(X):
    P=np.repeat(pb(v)[None],len(X),0)
    for j,n in enumerate(nm):
        ty,s=fr[n]; z=np.array([x[j] for x in X])*s
        if ty=='m': P[:,I[n]]*=np.exp(z)
        else: P[:,I[n]]+=z
    P[:,I['N1']]=np.clip(P[:,I['N1']],1,30);P[:,I['N2']]=np.clip(P[:,I['N2']],1,30); return P
RS=C.sp3(np.concatenate([C.di.RV[a:a+n] for a,n in C.SEG]))
es=cma.CMAEvolutionStrategy(np.zeros(len(nm)),.7,{'verbose':-9,'popsize':20,'seed':2})
def f(X):
    P=mk(X); O=meas(P); Y=rend(P,C.xin); r=[]
    for i in range(len(X)):
        e=C.sp3(C.cut(Y[i]))-RS
        r.append(loss(O[i:i+1],T)+.35*np.mean(np.minimum(e*e,36))+40*(1-np.average(C.cohv(Y[i],C.di.RV),weights=C.WT))+.01*np.sum(np.square(X[i])))
    return r
t=time.time()
while time.time()-t<540: X=es.ask(); es.tell(X,f(X))
x=es.result.xbest; P=mk([x]); O=meas(P); print(es.countiter,'tot',es.result.fbest,'loss',loss(O,T),{n:round(float(z*fr[n][1] if fr[n][0]=='a' else np.exp(z*fr[n][1])),3) for n,z in zip(nm,x)}); print(np.round(O[0,5:29],1),O[0,31:].round(1));print(np.round(T[0,5:29],1))
y=rend(P,C.xin)[0]; print('DI Voice :',C.cohv(y,C.di.RV).round(2),'ecart spectre',np.round(C.sp3(C.cut(y))-RS,1))
json.dump({'names':nm,'free':fr,'nodes':[[0,[0]*len(nm)],[1,[float(z) for z in x]]]},open('k_voice.json','w'),indent=1)
