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
set<pair<int, int>> s[nmax + 3];
vector<int> vers[nmax + 3];
vector<pair<int, int>> his;
bool deled[(int)3e5 + 3];
int Find(int u){
    while(p[u] != u) u = p[u];
    return u;
}
void unite(int u, int v, int id){
    int a = Find(u), b = Find(v);
    if(a == b) return;
    if(sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    his.push_back({b, id});
//    for(auto c : s[b]) s[a].insert(c);
    for(auto u : vers[b]) vers[a].push_back(u);
    s[b].clear();
}
void del(int x, int y, int id){
    if(his.empty()) return;
    auto [u, tid] = his[his.size() - 1];
    if(tid != id) return;
    his.pop_back();
    int v = Find(u);
    sz[v] -= sz[u];
    p[u] = u;
    for(auto ver : vers[u]){
        s[u].insert({a[ver], ver});
        s[v].erase({a[ver], ver});
    }
}
void cal(int u){
    u = Find(u);
    auto [val, ver] = *s[u].rbegin();
    s[u].erase((--s[u].end()));
    a[ver] = 0;
    s[u].insert({a[ver], ver});
    cout << val << '\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m >> q;
    for(int u = 1; u <= n; u++) cin >> a[u], s[u].insert({a[u], u}), p[u] = u, sz[u] = 1, vers[u].push_back(u);
    for(int i = 1, u, v; i <= m; i++) cin >> u >> v, edge.push_back({u, v});
    for(int i = 1, tp, u; i <= q; i++){
        cin >> tp >> u;
        query.push_back({tp, u});
        if(tp == 2) deled[u] = true;
    }
    for(int i = 0; i < m; i++){
        if(deled[i + 1]) continue;
        auto [u, v] = edge[i];
        unite(u, v, q);
    }
    for(int i = q - 1; i >= 0; i--){
        auto [tp, id] = query[i];
        if(tp == 1) continue;
        auto [u, v] = edge[id - 1];
        unite(u, v, i);
    }
    for(int u = 1; u <= n; u++) s[Find(u)].insert({a[u], u});
    for(int i = 0; i < q; i++){
        auto [tp, id] = query[i];
        if(tp == 1) cal(id);
        else del(edge[id - 1].first, edge[id - 1].second, i);
    }
}
