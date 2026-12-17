#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 1e5;
int n, m, root, head[nmax + 3], sz[nmax + 3], cid = 0, heavy[nmax + 3], in[nmax + 3], out[nmax + 3], h[nmax + 3], par[nmax + 3], rpos[nmax + 3];
vector<int> adj[nmax + 3];
long long val[nmax + 3];
struct node{
    long long mn, lz;
} st[4 * nmax + 3];
void apply(int id, long long x){
    st[id].mn = st[id].lz = x;
}
void push(int id){
    long long x = st[id].lz;
    if(x == -1e18) return;
    st[id].lz = -1e18;
    apply(id * 2, x);
    apply(id * 2 + 1, x);
}
void upd(int id, int l, int r, int u, int v, long long x){
    if(r < u or l > v) return;
    if(u <= l and r <= v){
        apply(id, x);
        return;
    }
    push(id);
    int mid = l + (r - l) / 2;
    upd(id * 2, l, mid, u, v, x);
    upd(id * 2 + 1, mid + 1, r, u, v, x);
    st[id].mn = min(st[id * 2].mn, st[id * 2 + 1].mn);
}
void upd(int l, int r, long long x){upd(1, 1, n, l, r, x);}
long long get(int id, int l, int r, int u, int v){
    if(l > r) return 1e18;
    if(r < u or l > v) return 1e18;
    if(u <= l and r <= v) return st[id].mn;
    push(id);
    int mid = l + (r - l) / 2;
    return min(get(id * 2, l, mid, u, v), get(id * 2 + 1, mid + 1, r, u, v));
}
long long get(int l, int r){return get(1, 1, n, l, r);}
void build_st(int id, int l, int r){
    st[id].lz = -1e18;
    if(l == r){
        st[id].mn = val[rpos[l]];
        return;
    }
    int mid = l + (r - l) / 2;
    build_st(id * 2, l, mid);
    build_st(id * 2 + 1, mid + 1, r);
    st[id].mn = min(st[id * 2].mn, st[id * 2 + 1].mn);
}
void build_st(){build_st(1, 1, n);}
void build(int u){
    sz[u] = 1;
    for(auto v : adj[u]){
        if(v == par[u]) continue;
        h[v] = h[u] + 1;
        par[v] = u;
        build(v);
        sz[u] += sz[v];
        if(!heavy[u] or sz[heavy[u]] < sz[v]) heavy[u] = v;
    }
}
void hld(int u, bool chain_head){
    in[u] = ++cid;
    rpos[cid] = u;
    if(chain_head) head[u] = u;
    else head[u] = head[par[u]];
    if(heavy[u]) hld(heavy[u], false);
    for(auto v : adj[u]){
        if(v == par[u] or v == heavy[u]) continue;
        hld(v, true);
    }
    out[u] = cid;
}
int get_lca(int u, int v){
    while(true){
        if(head[u] == head[v]) break;
        if(h[head[u]] > h[head[v]]) u = par[head[u]];
        else v = par[head[v]];
    }
    return (h[u] < h[v] ? u : v);
}
void query2(int u, int v, int lca, long long c){
    while(true){
        if(head[u] != head[lca]) upd(in[head[u]], in[u], c), u = par[head[u]];
        else{
            upd(in[lca], in[u], c);
            break;
        }
    }
    while(true){
        if(head[v] != head[lca]) upd(in[head[v]], in[v], c), v = par[head[v]];
        else{
            upd(in[lca], in[v], c);
            break;
        }
    }
}
int jump(int u, int v){
    int ans;
    while(head[u] != head[v]) ans = u, u = par[head[u]];
    if(u != v) ans = heavy[v];
    return ans;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m;
    for(int i = 1, u, v; i < n; i++) cin >> u >> v, adj[u].push_back(v), adj[v].push_back(u);
    for(int u = 1; u <= n; u++) cin >> val[u];
    cin >> root;
    h[root] = 1;
    build(root);
    hld(root, true);
    build_st();
    for(int i = 1; i <= m; i++){
        int opt;
        cin >> opt;
        if(opt == 1) cin >> root;
        else if(opt == 2){
            int u, v;
            long long c;
            cin >> u >> v >> c;
            int lca = get_lca(u, v);
            query2(u, v, lca, c);
        }
        else{
            int u;
            cin >> u;
            if(u == root) cout << get(1, n) << '\n';
            else if(in[u] <= in[root] and in[root] <= out[u]){
                int w = jump(root, u);
                cout << min(get(1, in[w] - 1), get(out[w] + 1, n)) << '\n';
            }
            else cout << get(in[u], out[u]) << '\n';
        }
    }
}
