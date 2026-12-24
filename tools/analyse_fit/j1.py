from j import *
G=json.load(open('d.json')); b=dict(TLQ=.6,TILTLF=250.,TILTHF=1500.,SLP=22000.,OHF=20.,PPF=113.,PZF=113.,TILTL=0.,TILTH=0.); b.update(G); b['TB']=-14.
b['THF']=1500.
M=dict(base=b,k={1:dict(x=[0,.125,.25,.375,.5,.625,.75,.875,1],y={'G1':[-37,-27.75,-18.5,-9.25,0,4,8,12,16]})})
ds=[d for d in D+ND if d['k'][0]==.5 and d.get('par') not in(10,11) and np.all(abs(d['k'][[2,3,4,5,6]]-KB[[2,3,4,5,6]])<1e-6)]
ds+= [d for d in ND if d['par']==10 and abs(d['x']-1)<.01]
print(len(ds)); fr='HP1F HP1Q HP2F HP2Q HP3F HP3Q LP1F LP1Q LP2F LP2Q LP3F G1 N1 G2 N2 BIAS TA TLF TLQ TB THF G3 N3 PPF PZF P1F P1Q P1G P2F P2Q P2G P3F P3Q P3G HSF HSG OUT'.split()
pars=[('b',n) for n in fr]+[('k',1,'G1',j) for j in(0,1,2,3,5,6,7,8)]
F=Fit(M,ds,pars,di=True,reg=.03); M=F.run(12,'base'); save(M,'j1.json')
print({k:round(v,3) for k,v in M['base'].items()}); print(np.round(M['k'][1]['y']['G1'],2))
for d,r in zip(ds,rep(M,ds)): print('S%.3f in%+.1f eq %.2f max %.1f niv %+.2f h3 %.0f/%.0f'%(d['k'][1],d['ing'],*r[:5]),r[5])
print(C.cohv(rend([row(M,KB,0)],C.xin)[0],C.di.RG).round(2))
