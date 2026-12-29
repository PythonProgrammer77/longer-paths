// Independent witness check. Read lines "SAT n mask1 ... maskr".
// Enumerate actual paths in the original graph, with up to five hubs.
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
using Mask = uint64_t;
int n, budget;
vector<vector<int>> graph;
vector<bool> used;
vector<int> path, best[6];
long long countAt[6];
void visit(int vertex, int hubs) {
    path.push_back(vertex);
    used[vertex] = true;
    if (vertex == n-1) {
        ++countAt[hubs];
        if (path.size() > best[hubs].size()) best[hubs] = path;
    } else {
        for (int w: graph[vertex])
            if (!used[w] && (w<n || hubs<budget))
                visit(w,hubs+(w>=n));
    }
    used[vertex]=false;
    path.pop_back();
}
void add(int i, int j) {
    graph[i].push_back(j);
    graph[j].push_back(i);
}
int main(int argc,char**argv){
    assert(argc==2);
    budget=stoi(argv[1]);
    assert(budget>0 && budget<=5);
    string line;
    while(getline(cin,line)) {
        istringstream in(line);
        string token;
        in>>token>>n;
        assert(in && token=="SAT" && n>=2 && n<64);
        vector<Mask> masks;
        for(Mask x;in>>x;)masks.push_back(x);
        graph.assign(n+masks.size(),{});
        used.assign(graph.size(),false);
        for(int i=1;i<n;i++)add(i-1,i);
        for(int j=0;j<int(masks.size());j++){
            assert((masks[j]>>n)==0);
            for(int i=0;i<n;i++)if(masks[j]>>i&1)add(i,n+j);
        }
        for(auto &list:graph)assert(list.size()>=3);
        for(int j=0;j<=budget;j++)countAt[j]=0,best[j].clear();
        visit(0,0);
        cout<<"positions "<<n<<" hubs "<<masks.size()<<'\n';
        for(int j=0;j<=budget;j++){
            cout<<j<<' '<<countAt[j]<<' '<<int(best[j].size())-n;
            for(int x:best[j])cout<<' '<<x;
            cout<<'\n';
        }
    }
}
