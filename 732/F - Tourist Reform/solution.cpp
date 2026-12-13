#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
int bit(long long mask, long long i){return (mask & (1 << i));}
long long on(long long mask, long long i){return (mask bitor (1 << i));}
long long off(long long mask, long long i){return ((mask bitor (1 << i)) ^ (1 << i));}
int cnt_bit(long long mask){return __builtin_popcount(mask);}
struct DSU{
    vector<int> p, sz;
    int n;
    DSU(int N){
        n = N;
        p.resize(n + 1);
        sz.resize(n + 1, 1);
        for(int i = 1; i <= n; i++) p[i] = i;
    }
    int Find(int u){
        if(u == p[u]) return u;
        return p[u] = Find(p[u]);
    }
    void unite(int u, int v){
        int a = Find(u), b = Find(v);
        if(a == b) return;
        if(sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
};
const int nmax = 4e5;
int n, m, num[nmax + 3], low[nmax + 3], cur_num = 0;
vector<pair<int, int>> adj[nmax + 3];
stack<int> st;
void tarjan(int u, int p, DSU& dsu){
    num[u] = low[u] = ++cur_num;
    st.push(u);
    for(auto [v, id] : adj[u]){
        if(v == p) continue;
        if(!num[v]) tarjan(v, u, dsu), low[u] = min(low[u], low[v]);
        else low[u] = min(low[u], num[v]);
    }
    if(num[u] == low[u]){
        int cur = -1;
        while(!st.empty() and cur != u){
            cur = st.top();
            st.pop();
            dsu.unite(cur, u);
        }
    }
}
pair<int, int> dir[nmax + 3];
bool vis[nmax + 3];
void dfs(int u, int p, DSU& dsu){
    vis[u] = true;
    for(auto [v, id] : adj[u]){
        if(v == p or dir[id].first != 0) continue;
        if(dsu.Find(u) == dsu.Find(v)){
            dir[id] = {u, v};
            if(!vis[v]) dfs(v, u, dsu);
        }
        else{
            dir[id] = {v, u};
            if(!vis[v]) dfs(v, u, dsu);
        }
    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m;
    for(int i = 1; i <= m; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    DSU dsu(n);
    for(int u = 1; u <= n; u++)
        if(!num[u]) tarjan(u, 0, dsu);
    int ans = 0;
    for(int u = 1; u <= n; u++)
        if(num[u] == low[u]) ans = max(ans, dsu.sz[dsu.Find(u)]);
    int root = 0;
    for(int u = 1; u <= n; u++){
        if(!(num[u] == low[u])) continue;
        root = (!root ? dsu.Find(u) : (dsu.sz[root] < dsu.sz[dsu.Find(u)] ? dsu.Find(u) : root));
    }
    cout << ans << '\n';
    dfs(root, 0, dsu);
    for(int i = 1; i <= m; i++){
        auto [u, v] = dir[i];
        cout << u << ' ' << v << '\n';
    }
}
 