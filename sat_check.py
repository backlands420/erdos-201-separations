# second method: plain SAT, cardinality >= k+1 directly from the definition, no extra bounds
import json,time,itertools
from pysat.solvers import Cadical153
from pysat.card import CardEnc,EncType
def sat(A,k):
    n=len(A);ix={e:i+1 for i,e in enumerate(A)}
    cl=[[-ix[a],-ix[b],-ix[2*b-a]] for a,b in itertools.combinations(A,2) if 2*b-a in ix]
    c=CardEnc.atleast(list(range(1,n+1)),k,encoding=EncType.seqcounter)
    s=Cadical153(bootstrap_with=cl+c.clauses);r=s.solve();s.delete();return r
print('control {1..41} has 16:',sat(list(range(1,42)),16),' has 17:',sat(list(range(1,42)),17),flush=True)
J=json.load(open('sets.json'))
for k in '3 5 6 7 10 11 12 13 14 15 17'.split():
    t=time.time();print(k,len(J[k]),'has a+1:',sat(J[k],int(k)+1),'has a:',sat(J[k],int(k)),round(time.time()-t,2),'s',flush=True)
