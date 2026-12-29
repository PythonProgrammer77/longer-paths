"""Build Section 8 of paper.md. Also check the specified gain directly."""
def build(k):
    assert k>=2
    m=2*k+2
    n=(m-1)*(k+1)+1
    def A(i):
        return (i%m)*(k+1)
    H={}
    for i in range(m-1):
        for j in range(1,k+1):
            x=A(i)+j
            d=i+1+(j==k)
            H[x]=(x,A(d),A(d+1))
    deg=[1]+[2]*(n-2)+[1]
    for h in H.values():
        assert len(set(h))==3
        for x in h:deg[x]+=1
    assert min(deg)>=3
    # Delete exactly the stated gaps. Retain one new hub per cut.
    G=[set() for _ in range(n+k+1)]
    for i in range(1,n):
        G[i-1].add(i)
        G[i].add(i-1)
    for j in range(k+1):
        u=A(2*j)+(1 if j==0 else -1)
        y=A(2*j+2)
        assert y in H[u]
        G[u].remove(A(2*j))
        G[A(2*j)].remove(u)
        for x in [u,y]:
            G[x].add(n+j)
            G[n+j].add(x)
    prev=-1
    x=0
    visited={0}
    while x!=n-1:
        v,=G[x]-{prev}
        prev,x=x,v
        assert x not in visited
        visited.add(x)
    assert len(visited)==n+k+1
    return n,H.values()
if __name__=='__main__':
    for k in range(2,101):
        n,hubs=build(k)
        if k<=4:
            print('SAT',n,*(sum(1<<x for x in tri)for tri in hubs))
