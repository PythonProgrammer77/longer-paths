"""Validate run completeness. Summarize totals without duplicate split roots."""
from collections import defaultdict
import sys

def read(file):
    for line in open(file):
        yield list(map(int,line.split()))

def main():
    results=defaultdict(dict)
    for k,n,i,jobs,visits,*layers in read('reroute.log'):
        assert 0<=i<jobs and i not in results[k,n]
        assert visits==sum(layers) and layers[0]==1
        results[k,n][i]=(jobs,visits)
    for key,row in results.items():
        jobs=len(row)
        assert set(row)==set(range(jobs)) and all(x[0]==jobs for x in row.values())
    for k,n,visits in read('independent.log'):
        assert visits>0 and -1 not in results[k,n]
        results[k,n][-1]=(1,visits)
    print('k n primary secondary')
    for (k,n),row in sorted(results.items()):
        visits=1+sum(v-1 for i,(j,v) in row.items() if i>=0) if 0 in row else '-'
        print(k,n,visits,row.get(-1,(0,'-'))[1])
    assert set(results)=={(k,n)for k,hi in [(2,13),(3,22),(4,int(sys.argv[1]))]for n in range(2,hi+1)}
    assert all({-1,0}==set(results[3,n]) for n in range(2,23))
if __name__=='__main__':main()
