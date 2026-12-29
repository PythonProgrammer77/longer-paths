from pysat.solvers import Solver
from pysat.card import CardEnc
from itertools import combinations
from time import time
import sys,subprocess
def solve(seq,solver):
 A=[0]
 for i in seq:
    assert 3<=int(i)<=9
    A.append(A[-1]+int(i))
 assert min(map(int,seq))>=3
 n=A[-1]+1
 R=[x for x in range(n)if x not in A]
 e=lambda x,a:x*n+a+1
 t=time()
 with Solver(name=solver) as S:
    top=n*n
    def card(opt,k,eq=False):
        nonlocal top
        c=(CardEnc.equals if eq else CardEnc.atleast)(lits=opt,bound=k,top_id=top,encoding=1)
        S.append_formula(c.clauses)
        top=max(top,c.nv)
    for x in R:
        card([e(x,a)for a in A],2,True)
        for a in A:
            if abs(x-a)<2:S.add_clause([-e(x,a)])
    for a in A:
        card([e(x,a)for x in R],2 if a in (0,n-1) else 1)
    data=subprocess.check_output(['./clauses',str(n),*map(str,A)])
    for line in data.splitlines():
        y=list(map(int,line.split()))
        if y[0]>0:S.add_clause([-i for i in y])
        else:
            a,b=divmod(-y[0]-1,n)
            used={(u-1)//n for u in y[1:]}
            for v in R:
                if v not in used and abs(v-a)>1 and abs(v-b)>1:S.add_clause([-i for i in y[1:]]+[-e(v,a),-e(v,b)])
    print(n,A,S.nof_clauses(),round(time()-t,2),flush=True)
    if S.solve():
        M=set(S.get_model())
        print('SAT',n,*[sum([1<<i for i in [x]+[a for a in A if e(x,a)in M]]) for x in R],flush=True)
    else:print('no',S.accum_stats(),round(time()-t,2),flush=True)
for inp in sys.argv[2:]:solve(inp,sys.argv[1])
