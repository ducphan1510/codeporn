#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 2e5;
int n, m, q, a[nmax + 3];
vector<pair<int, int>> query, edge;
int p[nmax + 3], sz[nmax + 3];
vector<int> node[nmax + 3], his;
priority_queue<pair<int, int>> pq[nmax + 3];
bool deled[(int)3e5 + 3];
int Find(int u){
    while(p[u] != u) u = p[u];
    return u;
}
void unite(int u, int v, bool save = false){
    int a = Find(u), b = Find(v);
    if(a == b){
        if(save) his.push_back(0);
        return;
    }
    if(sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    if(save) his.push_back(b);
    for(int x : node[b]) node[a].push_back(x);
}
void del(){
    int u = his.back();
    his.pop_back();
    if(!u) return;
    int v = p[u];
    sz[v] -= sz[u];
    p[u] = u;
    for(int x : node[u]) if(a[x]) pq[u].push({a[x], x});
}
void cal(int u){
    u = Find(u);
    while(!pq[u].empty()){
        auto [val, ver] = pq[u].top();
        pq[u].pop();
        if(!a[ver] or Find(ver) != u) continue;
        a[ver] = 0;
        cout << val << '\n';
        return;
    }
    cout << 0 << '\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m >> q;
    for(int u = 1; u <= n; u++) cin >> a[u], p[u] = u, sz[u] = 1, node[u].push_back(u);
    for(int i = 1, u, v; i <= m; i++) cin >> u >> v, edge.push_back({u, v});
    for(int i = 1, tp, u; i <= q; i++){
        cin >> tp >> u;
        query.push_back({tp, u});
        if(tp == 2) deled[u] = true;
    }
    for(int i = 0; i < m; i++){
        if(deled[i + 1]) continue;
        auto [u, v] = edge[i];
        unite(u, v);
    }
    for(int i = q - 1; i >= 0; i--){
        auto [tp, id] = query[i];
        if(tp == 1) continue;
        auto [u, v] = edge[id - 1];
        unite(u, v, true);
    }
    for(int u = 1; u <= n; u++) pq[Find(u)].push({a[u], u});
    for(auto [tp, id] : query){
        if(tp == 1) cal(id);
        else del();
    }
}
