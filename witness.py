import sys,itertools
def audit(n,masks,k):
    H=[[i for i in range(n) if m>>i&1] for m in masks]
    V=n+len(H)
    G=[[] for i in range(V)]
    def add(i,j):
        G[i].append(j)
        G[j].append(i)
    for i in range(n-1):add(i,i+1)
    for j,s in enumerate(H):
        for i in s:add(i,n+j)
    print(n,H)
    assert min(map(len,G))==3
    count=[0]*(k+1)
    best=[[] for _ in count]
    path=[0]
    def run(j):
        u=path[-1]
        if u==n-1:
            count[j]+=1
            if len(path)>len(best[j]):best[j]=path[:]
            return
        for v in G[u]:
            if v in path or (v>=n and j==k):continue
            path.append(v)
            run(j+(v>=n))
            path.pop()
    run(0)
    for t,p in enumerate(best):print(t,count[t],len(p)-n,p)
if __name__=='__main__':
    for s in open(sys.argv[1]):
        if s.startswith('SAT '):
            n,*masks=map(int,s.split()[1:])
            audit(n,masks,int(sys.argv[2]))
