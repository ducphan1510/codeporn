#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 1e5;
int n, m, num[nmax + 3], low[nmax + 3], cur = 0;
vector<pair<int, int>> adj[nmax + 3], edge;
void tarjan(int u, int p){
    num[u] = low[u] = ++cur;
    for(auto [v, id] : adj[u]){
        if(v == p) continue;
        if(!num[v]) tarjan(v, u), low[u] = min(low[u], low[v]);
        else low[u] = min(low[u], num[v]);
    }
}
bool vis[nmax + 3];
void dfs(int u, int p){
    vis[u] = true;
    for(auto [v, id] : adj[u]){
        if(edge[id].first == v) swap(edge[id].first, edge[id].second);
        if(!vis[v]) dfs(v, u);
    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m;
    for(int i = 1, u, v; i <= m; i++) cin >> u >> v, adj[u].push_back({v, i - 1}), adj[v].push_back({u, i - 1}), edge.push_back({u, v});
    tarjan(1, 0);
    for(int u = 1; u <= n; u++){
        if(!num[u]){
            cout << 0 << '\n';
            return 0;
        }
        for(auto [v, id] : adj[u]){
            if(low[v] > num[u]){
                cout << 0 << '\n';
                return 0;
            }
        }
    }
    dfs(1, 0);
    for(auto [u, v] : edge) cout << u << ' ' << v << '\n';
}