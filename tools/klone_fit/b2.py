import j; from j import *
M=load('m1.json'); st=sys.argv[1]; b=M['base']
j.diR=lambda P:np.array([np.r_[np.clip(C.sp3(C.cut(y))-RG,-6,6)*2,45*np.sqrt(np.maximum(1-C.cohv(y,C.di.RG),1e-4))] for y in rend(P,C.xin)])
if st=='s': b.update(N1=3.,N3=12.,BIAS=-.05)
if st=='o': 
    o=json.load(open('d.json'))
    b.update({k:v for k,v in o.items() if k in b and k!='TB'}); b.update(TB=-14.,THF=1500.,TLQ=.6,PZF=20.,PPF=113.,POF=9000.,POQ=.7)
bs=[d for d in D+ND if d['k'][0]==.5 and d.get('par') not in(10,11) and np.all(abs(d['k'][[2,3,4,5,6]]-KB[[2,3,4,5,6]])<1e-6)]
bs=[d for d in bs if d['src']==0 and abs(d['ing']) in(0,4.8,12) or d['src']==1 and round(d['x']*32)%2==0]
kn=[]
for ip in(2,3,4,6): kn+=[d for i,d in enumerate(sorted([d for d in at(ip) if abs(d['k'][ip]-KB[ip])>1e-6],key=lambda d:(d['src'],d['k'][ip]))) if i%4==0]
ds=bs+kn if st!='o' else bs; print(len(bs),len(kn))
fr='HP1F HP1Q HP2F HP2Q HP3F HP3Q LP1F LP1Q LP2F LP2Q LP3F G1 N1 G2 N2 BIAS TA TLF TLQ TB THF G3 N3 PPF P1F P1Q P1G P2F P2Q P2G P3F P3Q P3G HSF HSG OUT POF POQ'.split()
pars=[('b',n) for n in fr]+[('k',1,'G1',i) for i in(0,1,2,3,5,6,7,8)]
for r in range(5):
    F=Fit(M,ds,pars,di=True,reg=.03); M=F.run(4,st+'%d'%r); save(M,'b2%s.json'%st)
    print({k:round(v,3) for k,v in M['base'].items()}); print(C.cohv(rend([row(M,KB,0)],C.xin)[0],C.di.RG).round(3),flush=True)
