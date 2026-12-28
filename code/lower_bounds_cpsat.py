import json,time,os
from collections import defaultdict
from ortools.sat.python import cp_model
OUT=os.path.join(os.path.dirname(os.path.abspath(__file__)),'lower.json')  # session script; witnesses archived in ../data/witnesses.json
def feasible(n,target,timelimit=120):
    adj=defaultdict(set);E=[]
    for x in range(1,n+1):
        for y in range(x+1,n+1):
            if (2*x*y)%(x+y)==0: adj[x].add(y);adj[y].add(x);E.append((x,y))
    m=cp_model.CpModel();xs={i:m.NewBoolVar(f'x{i}') for i in range(1,n+1)}
    for x,y in E: m.Add(xs[x]+xs[y]<=1)
    for x,y in E:
        for w in adj[x]&adj[y]:
            if w>y: m.Add(xs[x]+xs[y]+xs[w]<=1)
    m.Add(sum(xs.values())>=target)
    s=cp_model.CpSolver();s.parameters.max_time_in_seconds=timelimit;s.parameters.num_search_workers=4
    t=time.time();st=s.Solve(m);dt=time.time()-t
    wit=[i for i in range(1,n+1) if s.Value(xs[i])] if st in (cp_model.OPTIMAL,cp_model.FEASIBLE) else None
    print(n,target,s.StatusName(st),round(dt,2),len(wit) if wit else None,flush=True)
    return st,wit
res={}
prev=843
for n in range(1226,1251):
    target=prev+1
    st,wit=feasible(n,target,25)
    if wit:
        # try one more (should be impossible if prev exact and target=prev+1... a(n)<=a(n-1)+1, if prev is lower bound only, maybe more)
        res[n]={'lower':len(wit),'witness':wit,'status':'SAT'}
        prev=len(wit)
    else:
        res[n]={'lower':prev,'witness':None,'status':str(st)}
    json.dump(res,open(OUT,'w'),indent=1)
print({n:res[n]['lower'] for n in res})
