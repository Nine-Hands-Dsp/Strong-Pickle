from val import *
NB="/mnt/user-data/uploads/Klone/Genome - Strong Pickle/2026-12-24 13h52/"
_R=json.load(open(NB+"reference/paired.json"));_P=json.load(open(NB+"reference/plan.json"))
ND=[];_s=set()
for i,t in enumerate(_P['tests']):
    r=_R['results'][i]; p=t['pos']
    if r.get('silent') or not r.get('hk') or abs(p[11]-.88785)>.01 and t.get('param')==11: continue
    k=tuple(np.round(p[:7],4))+(round(p[10],4),)
    if k in _s: continue
    _s.add(k); ND.append(dict(k=np.array(p[:7]),ing=(p[10]-.5)*24,d0=r['d0'],thd=r['thd'],hk=r['hk'],b=r['bands'],kind=t['kind'],par=t.get('param',-1),x=t.get('x',-1)))
n=48000*3; sig=np.zeros(n,np.float32); lib.essext.argtypes=[fp,dp]; lib.esssig(sig.ctypes.data_as(fp)); pre=np.zeros(9600,np.float32); tt=np.arange(24000)/48000
def full(fn,d):
    g=10**(d['ing']/20); y=np.ascontiguousarray(fn(d['k'],np.r_[pre,sig*g])[9600:]); o=np.zeros(38); lib.essext(y.ctypes.data_as(fp),o.ctypes.data_as(dp))
    s=fn(d['k'],.125*g*np.sin(2*np.pi*440*tt))[-9600:]; o[36]=20*np.log10(np.std(s)/(.125/2**.5)+1e-9); return o
def score(o,d):
    e=np.maximum(o[3:30],-45)-np.maximum(np.array(d['b'])[3:30],-45); return np.sqrt(np.mean(e**2)),e,o[36]-d['d0']
if __name__=='__main__':
    lab=['Loud','Sust','Filt','Scoop','Crunch','Voice','Clip']; import collections; S=collections.defaultdict(list)
    for d in ND:
        o=full(eng,d); q,e,dl=score(o,d); key='hasard' if d['kind']=='random' else (lab[d['par']] if d['par']<7 else 'IN'); S[key].append((q,abs(dl)))
        if key!='Loud' or d['par']==0: print('%-7s %5.2f eq %.2f max %.1f niv %+.1f'%(key,d['x'],q,np.max(np.abs(e[4:21])),dl),(d['k'].round(2).tolist(),round(d['ing'],1),round(d['d0'],1)) if key=='hasard' else '')
    for k,v in S.items(): print(k,'eq moyen %.2f niveau moyen %.2f max %.1f'%(np.mean([a for a,_ in v]),np.mean([b for _,b in v]),max(b for _,b in v)))
