from j import *
SET={'crunch':(4,[0,.25,.5,.75,1],'G1 G2 G3 LP1F LP2F LP3F TILTL TILTH N2 HP3F'),
'clip':(6,[0,.25,.5,.75,1],'G1 G2 G3 LP1F LP2F LP3F TILTL TILTH N1 N2 N3 HP3F'),
'filter':(2,[0,.031,.0625,.125,.25,.375,.5,.531,.5625,.625,.75,1],'TA TB TLF TLQ LP3F SLP PPF G3 TILTL TILTH'),
'scoop':(3,[0,.125,.25,.375,.5,.625,.75,.875,.9375,1],'TILTL TILTH TA TB SLP PPF G3 LP3F TLF')}
if __name__!="__main__": raise SystemExit
w=sys.argv[1]; src=sys.argv[2]; ip,X,nm=SET[w]; M=load(src); nm=nm.split()
for n in ('SLP',): M['base'][n]=22000.
M['k'][ip]=dict(x=X,y={n:[0.]*len(X) for n in nm})
if w=='filter':
    M['k'][ip]['y']['SLP']=[-2.3,-2.2,-2.,-1.8,-1.6,-1.6,-1.6,-1.2,-1,-.8,-.7,0]
ds=at(ip); print(w,len(ds))
i0=X.index(KB[ip])
pars=[('k',ip,n,j) for n in nm for j in range(len(X)) if j!=i0]
F=Fit(M,ds,pars,reg=.05,smooth=.1)
for r in range(int(sys.argv[3])):
    M=F.run(6,w); json.dump(M['k'][ip],open('kn_%s.json'%w,'w')); F=Fit(M,ds,pars,reg=.05,smooth=.1)
for n in nm: print(n,np.round(M['k'][ip]['y'][n],2))
for d,r in sorted(zip(ds,rep(M,ds)),key=lambda z:(z[0]['k'][1],z[0]['k'][ip])): print('S%.2f %.3f eq %.2f max %.1f niv %+.2f h3 %.0f/%.0f'%(d['k'][1],d['k'][ip],*r[:5]),*r[5])
