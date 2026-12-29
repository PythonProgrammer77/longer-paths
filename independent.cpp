// Second enumeration for k=2,3. Compile with g++ -std=c++17 -O3.
// Arguments: number of path vertices, maximum number of outside vertices.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using Bits=uint32_t;
using Rows=array<Bits,24>;
const int pairsN=276;
Rows conflicts[pairsN],triples[pairsN][pairsN];
int n,k,ident[24][24];
Bits bit(int i){return 1U<<i;}
int pop(Bits &s){int j=__builtin_ctz(s);s-=bit(j);return j;}
void mergeRows(Rows &a,const Rows &b){
    for(int i=0;i<24;i++)a[i]|=b[i];
}
// Distinct pairings of the ends of removed gaps, with the intervening
// path segments forming a single s-t path. Ends may coincide on the path.
void bind(int h,int *x,int *mate){
    int i=0;
    while(i<2*h && mate[i]!=-1)i++;
    if(i!=2*h){
        for(int j=i+1;j<2*h;j++)if(mate[j]==-1&&x[j]-x[i]>=2){
            mate[i]=j;mate[j]=i;
            bind(h,x,mate);
            mate[i]=mate[j]=-1;
        }
        return;
    }
    int pos=0,used=0;
    for(;;){
        ++used;
        pos=mate[pos];
        if(pos==2*h-1)break;
        pos+=(pos%2?1:-1);
    }
    if(used<h)return;
    for(int a=0;a<2*h;a++)if(a<mate[a]){
        int ids[2],l=0;
        for(int b=0;b<2*h;b++)if(b<mate[b] && a!=b)
            ids[l++]=ident[x[b]][x[mate[b]]];
        auto record=[&](Rows &r){
            int i=x[a],j=x[mate[a]];
            r[i]|=bit(j);r[j]|=bit(i);
        };
        if(h==2)record(conflicts[ids[0]]);
        else{
            record(triples[ids[0]][ids[1]]);
            record(triples[ids[1]][ids[0]]);
        }
    }
}
void gaps(int h,int *x,int i){
    if(i==2*h){
        int skipped=0;
        for(int j=0;j<2*h;j+=2)skipped+=x[j+1]-x[j]-1;
        int m[6]={-1,-1,-1,-1,-1,-1};
        if(skipped<h)bind(h,x,m);
        return;
    }
    for(int j=i?x[i-1]+i%2:0;j<n;j++){
        x[i]=j;gaps(h,x,i+1);
    }
}
long long nodes=0;
vector<int> old;
Bits all;
void solve(Bits want,Bits doubleWant,const Rows &allowed);
void clique(Bits group,Bits more,Bits want,Bits doubleWant,const Rows &allowed){
    if(__builtin_popcount(group)>=3){
        // Freeze this outside vertex with its entire neighborhood.
        Rows forbidden{};
        int mark=old.size();
        Bits a=group;
        while(a){
            int i=pop(a);
            Bits b=a;
            while(b){
                int j=pop(b),c=ident[i][j];
                mergeRows(forbidden,conflicts[c]);
                if(k==3)for(int t=0;t<mark;t++)mergeRows(forbidden,triples[c][old[t]]);
                old.push_back(c);
            }
        }
        Rows next;
        for(int i=0;i<24;i++)next[i]=allowed[i]&~forbidden[i];
        solve((want&~group)|doubleWant,doubleWant&~group,next);
        old.resize(mark);
    }
    while(more){
        int i=pop(more);
        clique(group|bit(i),more&allowed[i],want,doubleWant,allowed);
    }
}
void solve(Bits want,Bits doubleWant,const Rows &allowed){
    ++nodes;
    if(!want){puts("survivor");exit(1);}
    int target=-1,best=10000;
    for(Bits u=want;u;){
        int i=pop(u),score=0;
        Bits a=allowed[i];
        while(a){
            int j=pop(a);
            score+=__builtin_popcount(a&allowed[j]);
        }
        if(!score)return;
        if(score<best)best=score,target=i;
    }
    clique(bit(target),allowed[target],want,doubleWant,allowed);
}
int main(int argc,char**argv){
    assert(argc==3);
    n=atoi(argv[1]);k=atoi(argv[2]);
    assert(n>=2&&n<=24&&(k==2||k==3));
    Rows start{};
    int t=0,x[6];
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
        ident[i][j]=t++;
        if(j>=i+2)start[i]|=bit(j),start[j]|=bit(i);
    }
    for(int h=2;h<=k;h++)gaps(h,x,0);
    all=bit(n)-1;
    solve(all,1+bit(n-1),start);
    printf("%d %d %lld\n",k,n,nodes);
}
