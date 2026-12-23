from fit import *; import a as A
G=json.load(open('d.json')); W[5:29]=1
def pb(d):
    return A.full(G,[dict(k=[.5,.5],ing=d['ing'])])[0]
def node(d,free,prev,reg=.02):
    # free: nom -> (type,echelle) ; m: multiplicatif, a: additif
    T=tgt([d]); nm=list(free)
    def mk(X):
        P=np.repeat(pb(d)[None],len(X),0)
        for j,n in enumerate(nm):
            ty,s=free[n]; v=np.array([x[j] for x in X])*s
            for t in n.split('+'):
                if ty=='m': P[:,I[t]]*=np.exp(v)
                else: P[:,I[t]]+=v
        P[:,I['N1']]=np.clip(P[:,I['N1']],1,30);P[:,I['N2']]=np.clip(P[:,I['N2']],1,30); return P
    def f(X): 
        O=meas(mk(X)); return [loss(O[i:i+1],T)+reg*np.sum((np.array(X[i])-prev)**2) for i in range(len(X))]
    es=cma.CMAEvolutionStrategy(prev,.5,{'verbose':-9,'popsize':12,'maxiter':60,'seed':1})
    while not es.stop(): X=es.ask(); es.tell(X,f(X))
    x=es.result.xbest; O=meas(mk([x])); return x,loss(O,T),O[0],T[0]
def sweep(ip,free,order=-1,show=True,reg=.02):
    ds=sorted([d for d in D if d['ing']==0 and d['k'][0]==.5 and all(abs(d['k'][j]-b)<1e-6 for j,b in enumerate([.5,.5,1,.5,1,0,1]) if j!=ip)],key=lambda d:order*d['k'][ip])
    prev=np.zeros(len(free)); print('==',ip,list(free)); base=loss(meas([pb(ds[0])]),tgt([ds[0]]))
    for d in ds:
        if abs(d['k'][ip]-[.5,.5,1,.5,1,0,1][ip])<1e-6: print('   base',d['k'][ip],'%.2f'%loss(meas([pb(d)]),tgt([d]))); continue
        x,l,o,t=node(d,free,prev,reg); prev=x; print('%.3f loss %.2f'%(d['k'][ip],l),' '.join('%s %.2f'%(n,v*free[n][1] if free[n][0]=='a' else np.exp(v*free[n][1])) for n,v in zip(free,x)),'| d0 %.1f/%.1f h3 %.1f/%.1f h5 %.1f/%.1f'%(o[36],t[36],o[32],t[32],o[34],t[34]),'maxband %.1f'%np.max(np.abs(err(o[None],t[None])[0,5:27])),flush=True)
if __name__=='__main__':
    print('sustain'); ds=[d for d in A.SA]
    for d in ds: P=A.full(G,[d]); o=meas(P); print(d['k'][1],d['ing'],'%.2f'%loss(o,tgt([d])),np.round(err(o,tgt([d]))[0,4:29],0).astype(int))
    sweep(1,{'G1':('a',4)})
    sweep(6,{'G1':('a',2),'G2':('a',3),'HP3F':('m',.2),'HP2F':('m',.2),'N2':('m',.3)})
    sweep(4,{'G2':('a',2),'G3':('a',2),'HP3F':('m',.2),'N2':('m',.3),'LP3F':('m',.2)})
