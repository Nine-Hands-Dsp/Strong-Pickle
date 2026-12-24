from fit import *
SA=[d for d in D if d['k'][2]==1 and d['k'][3]==.5 and d['k'][4]==1 and d['k'][5]==0 and d['k'][6]==1 and d['k'][0]==.5]
print(len(D),len(SA),[(d['k'][1],d['ing']) for d in SA]); T=tgt(SA)
SX=[0,.2,.3,.4,.412,.5,.65,.675,.75,1]; SY=[-30,-18.9,-14.7,-7.5,-6.6,0,4.8,5.6,8.0,14]
sus=lambda x:np.interp(x,SX,SY)
lg=np.log
# x: transforme
names=['HP1F','HP1Q','HP2F','LP1F','LP1Q','G1','N1','HP3F','LP2F','LP2Q','G2','N2','TA','TLF','TB','THF','G3','N3','BIAS','P1F','P1Q','P1G','P2F','P2Q','P2G','P3F','P3Q','P3G','HSF','HSG','OUT','HP2Q','HP3Q','LP3F']
init=dict(HP1F=70,HP1Q=.7,HP2F=70,LP1F=6000,LP1Q=.7,G1=30,N1=3,HP3F=70,LP2F=6000,LP2Q=.7,G2=20,N2=3,TA=-12,TLF=500,TB=0,THF=1000,G3=15,N3=4,BIAS=.02,P1F=145,P1Q=1.,P1G=4,P2F=315,P2Q=1.2,P2G=-1.5,P3F=900,P3Q=1.,P3G=2.5,HSF=2500,HSG=-1.5,OUT=-20,HP2Q=.8,HP3Q=.8,LP3F=9000)
logn={'HP2Q','HP3Q','LP3F','HP1F','HP1Q','HP2F','LP1F','LP1Q','N1','HP3F','LP2F','LP2Q','N2','TLF','THF','N3','P1F','P1Q','P2F','P2Q','P3F','P3Q','HSF'}
sc={n:.3 for n in logn}; sc.update(G1=5,G2=5,TA=5,TB=1e-3,G3=5,BIAS=.02,P1G=1,P2G=1,P3G=1,HSG=1,OUT=2)
lo=dict(HP2Q=.4,HP3Q=.4,HP1Q=.5,LP1Q=.5,LP2Q=.5,N1=1,N2=1,N3=1,P1Q=.3,P2Q=.3,P3Q=.3); hi=dict(HP2Q=2,HP3Q=2,LP3F=40000,HP1Q=2,LP1Q=1.3,LP2Q=1.3,N1=20,N2=20,N3=30,LP1F=40000,LP2F=40000,P1Q=4,P2Q=4,P3Q=4,BIAS=.3)
def base():
    p=np.zeros(NP); p[I['TLQ']]=.6; p[I['TILTLF']]=250;p[I['TILTHF']]=1500;p[I['SLP']]=22000;p[I['OHF']]=20;p[I['PPF']]=113;p[I['PZF']]=113; p[I['POF']]=22000;p[I['POQ']]=.7; return p
def dec(x):
    q={}
    for n,v in zip(names,x):
        a=init[n]*np.exp(v*sc[n]) if n in logn else init[n]+v*sc[n]
        q[n]=min(hi.get(n,1e9),max(lo.get(n,-1e9),a))
    return q
def full(q,ds):
    p=base(); [p.__setitem__(I[n],v) for n,v in q.items()]
    P=np.repeat(p[None],len(ds),0)
    for i,d in enumerate(ds): P[i,I['G1']]+=sus(d['k'][1])+d['ing']
    return P
if __name__=='__main__':
    t=time.time(); meas(full(init,SA)); print('eval',time.time()-t)
    def f(X):
        Q=np.concatenate([full(dec(x),SA) for x in X]); O=meas(Q); n=len(SA); return [loss(O[i*n:i*n+n],T)+1e-4*np.sum(np.square(X[i])) for i in range(len(X))]
    x=run(f,np.zeros(len(names)),.6,int(sys.argv[1]),ver='A')
    q=dec(x); json.dump(q,open('a.json','w'),indent=1); print({k:round(v,3) for k,v in q.items()})
    O=meas(full(q,SA)); 
    for d,o,tt in zip(SA,O,T): print(d['k'][1],d['ing'],'d0 %.1f/%.1f thd %.1f/%.1f'%(o[36],tt[36],o[37],tt[37]),'hk',np.round(o[31:35],1),np.round(tt[31:35],1)); print('  ',np.round(o[4:29]).astype(int));print('  ',np.round(tt[4:29]).astype(int))
