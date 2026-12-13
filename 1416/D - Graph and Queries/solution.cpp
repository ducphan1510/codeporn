#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 2e5;
int n, m, q, cnt, cur_t;
int a[nmax + 3], p[2 * nmax + 3];
int in[2 * nmax + 3], out[2 * nmax + 3], euler[nmax + 3];
int root[(int)5e5 + 3];
bool deled[(int)3e5 + 3];
vector<int> adj[2 * nmax + 3];
vector<pair<int, int>> query, edge;
pair<int, int> st[4 * nmax + 3];
int Find(int u){
    return (p[u] == u ? u : p[u] = Find(p[u]));
}
void unite(int u, int v){
    int x = Find(u), y = Find(v);
    if(x == y) return;
    int w = ++cnt;
    p[w] = w;
    p[x] = p[y] = w;
    adj[w].push_back(x);
    adj[w].push_back(y);
}
void dfs(int u){
    if(u <= n){
        in[u] = out[u] = ++cur_t;
        euler[cur_t] = a[u];
        return;
    }
    in[u] = cur_t + 1;
    for(int v : adj[u]) dfs(v);
    out[u] = cur_t;
}
void build(int id, int l, int r){
    if(l == r){
        st[id] = {euler[l], l};
        return;
    }
    int mid = l + (r - l) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    st[id] = max(st[id * 2], st[id * 2 + 1]);
}
void upd(int id, int l, int r, int pos){
    if(l == r){
        st[id] = {0, l};
        return;
    }
    int mid = l + (r - l) / 2;
    if(pos <= mid) upd(id * 2, l, mid, pos);
    else upd(id * 2 + 1, mid + 1, r, pos);
    st[id] = max(st[id * 2], st[id * 2 + 1]);
}
pair<int, int> get(int id, int l, int r, int u, int v){
    if(v < l or r < u) return {-1, -1};
    if(u <= l and r <= v) return st[id];
    int mid = l + (r - l) / 2;
    return max(get(id * 2, l, mid, u, v), get(id * 2 + 1, mid + 1, r, u, v));
}
int main(){
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m >> q;
    cnt = n;
    for(int u = 1; u <= n; u++) cin >> a[u], p[u] = u;
    for(int i = 1, u, v; i <= m; i++) cin >> u >> v, edge.push_back({u, v});
    for(int i = 1, tp, u; i <= q; i++){
        cin >> tp >> u;
        query.push_back({tp, u});
        if(tp == 2) deled[u] = true;
    }
    for(int i = 0; i < m; i++){
        if(deled[i + 1]) continue;
        unite(edge[i].first, edge[i].second);
    }
    for(int i = q - 1; i >= 0; i--){
        auto [tp, id] = query[i];
        if(tp == 1) root[i] = Find(id);
        else unite(edge[id - 1].first, edge[id - 1].second);
    }
    for(int u = 1; u <= cnt; u++) if(p[u] == u) dfs(u);
    build(1, 1, n);
    for(int i = 0; i < q; i++){
        if(query[i].first == 2) continue;
        int r = root[i];
        auto [val, pos] = get(1, 1, n, in[r], out[r]);
        cout << val << '\n';
        if(val > 0) upd(1, 1, n, pos);
    }
}
