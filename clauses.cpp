#include<bits/stdc++.h>
using namespace std;
int n,out[10];bool flag[64];
unordered_set<long long> uniq;
int id(int i,int j){return i*n+j+1;}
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
   int ac=-1,seen=0;
   for(int i=0;i<k;i++){
    int l=flag[a[i]],r=flag[b[i]];
    if(!l&&!r){ok=false;break;}
    if(l&&r){if(ac>=0){ok=false;break;}ac=i;}
    else{
     if(l)swap(a[i],b[i]);
     for(int j=0;j<i;j++)if(j!=ac&&a[j]==a[i])ok=false;
     if(!ok)break;
    }
   }
   if(!ok)continue;
   if(ac>=0){
    if(a[ac]>b[ac])swap(a[ac],b[ac]);
    out[seen++]=-id(a[ac],b[ac]);
   }
   for(int i=0;i<k;i++)if(i!=ac)out[seen++]=id(a[i],b[i]);
   sort(out+(ac>=0),out+seen);
   long long code=0;
   for(int i=0;i<seen;i++)code=code*2048+abs(out[i]);
   if(ac>=0)code=-code;
   if(!uniq.insert(code).second)continue;
   for(int i=0;i<seen;i++)cout<<out[i]<<" ";
   cout<<'\n';
  }
 }while(next_permutation(p,p+k-1));
}
void generate(int k,int i,int at,int left){
 if(i==k){record(k);return;}
 for(int a=at;a<n;a++)for(int b=a+1;b<n&&b-a-1<=left;b++){
  x[i]=a;y[i]=b;generate(k,i+1,b,left-(b-a-1));
 }
}

int main(int argc,char**argv){
 n=atoi(argv[1]);assert(n<=45);
 for(int i=2;i<argc;++i)flag[atoi(argv[i])]=true;
 for(int i=2;i<=4;i++)generate(i,0,0,i-1);
}
