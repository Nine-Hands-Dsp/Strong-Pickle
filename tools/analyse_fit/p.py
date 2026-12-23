from e import *
KB=[.5,.5,1,.5,1,0,1]
def walk(ip,free,reg,fname,it=70):
    ds=sorted([d for d in D if d['ing']==0 and d['k'][0]==.5 and all(abs(d['k'][j]-b)<1e-6 for j,b in enumerate(KB) if j!=ip)],key=lambda d:d['k'][ip]); b=KB[ip]
    nm=list(free); out={b:np.zeros(len(nm))}
    for side in ([d for d in ds if d['k'][ip]<b-1e-6][::-1],[d for d in ds if d['k'][ip]>b+1e-6]):
        prev=np.zeros(len(nm)); px=b
        for d in side:
            dx=max(.04,abs(d['k'][ip]-px)); x,l,o,t=node(d,free,prev,reg*.1/dx); prev=x;px=d['k'][ip]; out[px]=x
            print('%.3f loss %.2f'%(px,l),' '.join('%s %.2f'%(n,v*free[n][1] if free[n][0]=='a' else np.exp(v*free[n][1])) for n,v in zip(nm,x)),'| d0 %.1f/%.1f h3 %.1f/%.1f h5 %.1f/%.1f max %.1f'%(o[36],t[36],o[32],t[32],o[34],t[34],np.max(np.abs(err(o[None],t[None])[0,5:27]))),flush=True)
    json.dump({'names':nm,'free':free,'nodes':sorted([[float(k),[float(z) for z in v]] for k,v in out.items()])},open(fname,'w'),indent=1)
w=sys.argv[1] if len(sys.argv)>1 else ''
if w=='scoop': walk(3,{'TILTL':('a',4),'TILTH':('a',4),'SLP':('m',.5),'PPF':('m',.5),'TA':('a',4),'G3':('a',3),'LP3F':('m',.4)},.02,'k_scoop.json')
if w=='filter': walk(2,{'TA':('a',4),'TB':('a',8),'TLF':('m',.4),'LP3F':('m',.5),'SLP':('m',.5),'G3':('a',3),'PPF':('m',.4)},.02,'k_filter.json')
if w=='clip': walk(6,{'G1':('a',3),'G2':('a',3),'G3':('a',3),'HP3F+HP2F':('m',.3),'N1':('m',.3),'N2':('m',.3),'N3':('m',.4)},.02,'k_clip.json')
if w=='crunch': walk(4,{'G2':('a',2),'G3':('a',2),'HP3F':('m',.2),'N2':('m',.3),'LP3F':('m',.2),'N3':('m',.4)},.03,'k_crunch.json')
