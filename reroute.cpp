// A bounded search for longer paths. Usage: ./reroute n [part parts]
// g++ -std=c++17 -O3 -march=native -DK=4 reroute.cpp -o reroute
// part starts at zero. To split a run, vary only this argument.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <vector>
static_assert(K==3||K==4);
using namespace std;
using M=uint64_t;
using U=uint32_t;
inline M bit(int i){return M(1)<<i;}
inline int cnt(M x){return __builtin_popcountll(x);}
template<class T> inline int take(T &x){int i=__builtin_ctzll(x);x&=x-1;return i;}
int n;
M adj[64];U all;
using Row=array<U,32>;
struct Bound{
 Row r{};
 void add(int i,int j){r[i]|=bit(j);r[j]|=bit(i);}
 void merge(const Bound &B){for(int i=0;i<32;i++)r[i]|=B.r[i];}
};
constexpr int E=496;
Bound one[E],two[E][E],single;
int id(int i,int j){if(i<j)swap(i,j);return i*(i-1)/2+j;}
vector<int> table;
vector<Bound> three;
// At creation take the first two companions of i in the final
// neighborhood. Later new contacts must exceed both of them.
int lim[64];

inline int idx3(int a,int b,int c){
 if(a>b)swap(a,b);
 if(b>c)swap(b,c);
 if(a>b)swap(a,b);
 return c*(c+1)*(c+2)/6+b*(b+1)/2+a;
}
int x[10],y[10];
// Link the initial and final segments via every ordering and
// orientation of the intermediate segments. Store each final link
// forbidden by a choice of the other k-1 links.
void record(int k){
 int p[4]{1,2,3,4};
 do{
  for(int t=0;t<(1<<(k-1));t++){
   int u=x[0],a[5],b[5];
   bool ok=1;
   for(int i=0;i<k;i++){
    int j=p[i];
    a[i]=u;b[i]=i==k-1?y[k-1]:(t>>i&1)?x[j]:y[j-1];
    if(abs(a[i]-b[i])<2){ok=0;break;}
    u=(t>>i&1)?y[j-1]:x[j];
   }
   if(!ok)continue;
   for(int i=0;i<k;i++){
    int c=id(a[(i+1)%k],b[(i+1)%k]);
    if(k==2)one[c].add(a[i],b[i]);
    else{
     int d=id(a[(i+2)%k],b[(i+2)%k]);
     if(k==3){
      two[c][d].add(a[i],b[i]);two[d][c].add(a[i],b[i]);
     }else{
      int e=id(a[(i+3)%k],b[(i+3)%k]);
      // Only store those four-link obstructions which are still
      // necessary after using the two- and three-link tables.
      bool skip=false;
      for(int j=0;j<4;j++){
       int f=id(a[j],b[j]);
       for(int l=0;l<4;l++)if(l!=j){
         if(one[f].r[a[l]]&bit(b[l]))skip=true;
         for(int t=0;t<4;t++)if(t!=j&&t!=l){
            if(two[f][id(a[t],b[t])].r[a[l]]&bit(b[l]))skip=true;
         }
       }
      }
      if(skip)break;
      auto &pos=table[idx3(c,d,e)];
      if(!pos){pos=three.size();three.emplace_back();}
      three[pos].add(a[i],b[i]);
     }
    }
   }
  }
 }while(next_permutation(p,p+k-1));
}
void generate(int k,int i,int at,int left){
 if(i==k){record(k);return;}
 for(int a=at;a<n;a++)for(int b=a+1;b<n&&b-a-1<=left;b++){
  x[i]=a;y[i]=b;generate(k,i+1,b,left-(b-a-1));
 }
}
long long nodes;
void link2(int i,int j){adj[i]^=bit(j);adj[j]^=bit(i);}
int chord[64][E],len[64];
long long layer[64];
int maxD=0, idx=0,jobs=1,at=0;
// Hubs are indexed by n,...,l-1. req marks unmet path demands.
// ban applies to a fresh hub. single handles two-link obstructions.
void go(U req,int l,const Bound &ban){

 nodes++;layer[l]++;maxD=max(maxD,l);
 if(!req){
  cerr<<"SAT "<<n;
  for(int j=n;j<l;j++)cerr<<" "<<adj[j];
  cerr<<endl;exit(1);
 }
 int i=-1,best=100000;
 // A hub of degree above three only touches degree-three positions
 // in a spoke-minimal solution.
 U open=0;
 for(int j=0;j<n;j++)if(cnt(adj[j])<=3)open|=bit(j);
 U blocked=0;
 M expandable=0;
 for(int j=n;j<l;j++){
  if(cnt(adj[j])>3)blocked|=adj[j];
  if(!(adj[j]&~M(open)))expandable|=bit(j);
 }
 blocked &= ~req; U scarce=req;
 while(scarce){
  int z=take(scarce),ways=0;
  U allow=all&~single.r[z];
  M ex=expandable;
  while(ex){int j=take(ex);ways+=(z>lim[j] && (adj[j]&allow)==adj[j]);}
  if(!(bit(z)&blocked)){
   U cand=all&~(ban.r[z]|blocked);
   while(cand){int h=take(cand);ways+=cnt(cand&~ban.r[h]);}
  }
  if(!ways)return;
  int key=ways*64+abs(2*z+1-n);
  if(key<best)i=z,best=key;
 }
 // Add the new contacts. Build exactly the new unordered pairs on
 // this hub and combine each with pairs on distinct other hubs.
 auto push=[&](int h,U add){
  U mask=add;
  while(mask)link2(take(mask),h);
  int level=l+(h==l);
  U newReq=req;
  int save=len[h];Bound b=ban,prev=single;
  mask=add;
  while(mask){
   int v=take(mask);
   if(cnt(adj[v])>=3)newReq&=~bit(v);
   U rest=adj[h]&~mask&~bit(v);
   while(rest){
    int w=take(rest),p=id(v,w);
    chord[h][len[h]++]=p;
    b.merge(one[p]);single.merge(one[p]);
    for(int r=n;r<level;r++)if(r!=h)for(int k=0;k<len[r];k++){
     int q=chord[r][k];b.merge(two[p][q]);
     if(K==4)for(int r2=n;r2<r;r2++)if(r2!=h)for(int k2=0;k2<len[r2];k2++)
      if(int ix=table[idx3(p,q,chord[r2][k2])])b.merge(three[ix]);
    }
   }
  }
  go(newReq,level,b);
  single=prev;len[h]=save;
  while(add)link2(take(add),h);
 };
 // For an old hub test longer obstructions excluding that hub.
 while(expandable){
  int h=take(expandable);
  if((i<=lim[h]) || (adj[h]&single.r[i]))continue;
  U m=adj[h];bool ok=1;
  while(m&&ok){
   int v=take(m);
   for(int r=n;r<l&&ok;r++)if(r!=h)for(int k=0;k<len[r]&&ok;k++){
    int p=chord[r][k];
    for(int t=n;t<r&&ok;t++)if(t!=h)for(int z=0;z<len[t]&&ok;z++){
     int q=chord[t][z];
     if(two[p][q].r[i]&bit(v)){ok=0;break;}
     if(K==4)for(int w=n;w<t&&ok;w++)if(w!=h)for(int u=0;u<len[w];u++)if(three[table[idx3(p,q,chord[w][u])]].r[i]&bit(v)){ok=0;break;}
    }
   }
  }
  if(ok)push(h,bit(i));
 }
 // Otherwise create a new hub. Partition only the root calls.
 if(bit(i)&blocked)return;
 U cand=all&~(ban.r[i]|blocked);
 while(cand){
  int j=take(cand);U c=cand&~ban.r[j];
  while(c){int k=take(c);if(l==n && at++%jobs!=idx)continue;lim[l]=k;push(l,bit(i)|bit(j)|bit(k));}
 }
}
int main(int argc,char**argv){
 assert(argc==2||argc==4);
 n=atoi(argv[1]);assert(2<=n&&n<=30);
 if(argc>3){idx=atoi(argv[2]);jobs=atoi(argv[3]);}
 assert(jobs>=1&&idx>=0&&idx<jobs);
 all=bit(n)-1;
 for(int i=1;i<n;i++)link2(i,i-1);
 for(int i=0;i<n;i++)single.r[i]=bit(i)|bit(i+1)|(bit(i)>>1);
 int e=n*(n-1)/2;
 if(K==4){table.resize(e*(e+1)*(e+2)/6);three.emplace_back();}
 generate(2,0,0,1);generate(3,0,0,2);if(K==4)generate(4,0,0,3);
 go(all,n,single);
 cout<<K<<" "<<n<<" "<<idx<<" "<<jobs<<" "<<nodes;
 for(int i=n;i<=maxD;i++)cout<<" "<<layer[i];
 cout<<endl;
}
