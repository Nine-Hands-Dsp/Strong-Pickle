from j import *
M=load('j2.json'); M['base']['SLP']=22000.
for ip,f in ((2,'kn2_filter.json'),(3,'kn3_scoop.json'),(4,'kn_crunch.json'),(5,'kn_voice.json'),(6,'kn_clip.json')): M['k'][ip]=json.load(open(f))
if __name__=='__main__':
    save(M,'m0.json'); R=[d for d in ND if d['kind']=='random']; z=rep(M,R)
    for d,r in zip(R,z): print(d['k'].round(2).tolist(),'%.1f'%d['ing'],'eq %.2f max %.1f niv %+.2f h3 %.0f/%.0f'%r[:5],*r[5])
    print('moy',np.mean([r[0] for r in z]),np.mean([abs(r[2]) for r in z]))
