#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long bit(long long mask, long long i){return (mask & (1 << i));}
long long on(long long mask, long long i){return (mask bitor (1 << i));}
long long off(long long mask, long long i){return ((mask bitor (1 << i)) ^ (1 << i));}
int cnt_bit(long long mask){return __builtin_popcount(mask);}
struct segment_tree{
    struct node{
        int id, cnt;
        long long t, lz;
    };
    vector<node> st;
    int n;
    segment_tree(int N){
        n = N;
        st.resize(4 * n + 4, {0, 0, 0, 0});
        build(1, 1, n);
    }
    void build(int id, int l, int r){
        st[id].id = id;
        st[id].cnt = r - l + 1;
        if(l == r) return;
        int mid = l + (r - l) / 2;
        build(id * 2, l, mid);
        build(id * 2 + 1, mid + 1, r);
    }
    void push(int id){
        long long x = st[id].lz;
        if(x == 0) return;
        st[id].lz = 0;
        st[id * 2].t += x * (long long)st[id * 2].cnt;
        st[id * 2].lz += x;
        st[id * 2 + 1].t += x * (long long)st[id * 2 + 1].cnt;
        st[id * 2 + 1].lz += x;
    }
    void upd(int id, int l, int r, int u, int v, long long x){
        if(r < u or l > v) return;
        if(u <= l and r <= v){
            st[id].t += x * (long long)st[id].cnt;
            st[id].lz += x;
            return;
        }
        push(id);
        int mid = l + (r - l) / 2;
        upd(id * 2, l, mid, u, v, x);
        upd(id * 2 + 1, mid + 1, r, u, v, x);
        st[id].t = st[id * 2].t + st[id * 2 + 1].t;
    }
    void upd(int l, int r, long long x){upd(1, 1, n, l, r, x);}
    long long get(int id, int l, int r, int u, int v){
        if(r < u or l > v) return 0;
        if(u <= l and r <= v) return st[id].t;
        push(id);
        int mid = l + (r - l) / 2;
        return get(id * 2, l, mid, u, v) + get(id * 2 + 1, mid + 1, r, u, v);
    }
    long long get(int l, int r){return get(1, 1, n, l, r);}
};
const int nmax = 1e5;
int n, q, root = 1, in[nmax + 3], out[nmax + 3], cur = 0;
long long a[nmax + 3];
vector<int> adj[nmax + 3];
void euler_tour(int u, int p){
    in[u] = ++cur;
    for(auto v : adj[u]){
        if(v == p) continue;
        euler_tour(v, u);
    }
    out[u] = cur;
}
bool inside(int v, int u){
    return (in[v] <= in[u] and in[u] <= out[v]);
}
int up[nmax + 3][__lg(nmax) + 3], h[nmax + 3];
void build_lca(int u, int p){
    up[u][0] = p;
    for(int k = 1; k <= __lg(h[u]); k++){
        if(!up[u][k - 1] or !up[up[u][k - 1]][k - 1]) break;
        up[u][k] = up[up[u][k - 1]][k - 1];
    }
    for(auto v : adj[u]){
        if(v == p) continue;
        h[v] = h[u] + 1;
        build_lca(v, u);
    }
}
int get_lca(int u, int v){
    if(h[u] < h[v]) swap(u, v);
    for(int k = __lg(h[u]); k >= 0; k--){
        if(!up[u][k] or h[up[u][k]] < h[v]) continue;
        u = up[u][k];
    }
    if(u == v) return u;
    for(int k = __lg(h[u]); k >= 0; k--){
        if(up[u][k] == up[v][k]) continue;
        u = up[u][k];
        v = up[v][k];
    }
    return up[u][0];
}
int jump(int u, int d){
    for(int k = __lg(h[u]); k >= 0; k--){
        if(!up[u][k] or h[up[u][k]] < d) continue;
        u = up[u][k];
    }
    return u;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> q;
    for(int u = 1; u <= n; u++) cin >> a[u];
    for(int i = 1, u, v; i < n; i++){
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    euler_tour(1, 0);
    segment_tree st(n);
    for(int u = 1; u <= n; u++) st.upd(in[u], in[u], a[u]);
    h[1] = 1;
    build_lca(1, 0);
    while(q--){
        int tp;
        cin >> tp;
        if(tp == 1) cin >> root;
        else if(tp == 2){
            int u, v;
            long long x;
            cin >> u >> v >> x;
            int w = get_lca(u, v);
            int c2 = get_lca(u, root), c3 = get_lca(v, root);
            if(h[c2] > h[w]) w = c2;
            if(h[c3] > h[w]) w = c3;
            if(w == root){
                st.upd(1, n, x);
            }
            else if(inside(w, root)){
                int c = jump(root, h[w] + 1);
                st.upd(1, n, x);
                st.upd(in[c], out[c], -x);
            }
            else{
                st.upd(in[w], out[w], x);
            }
        }
        else{
            int v;
            cin >> v;
            long long ans;
            if(v == root){
                ans = st.get(1, n);
            }
            else if(inside(v, root)){
                int c = jump(root, h[v] + 1);
                ans = st.get(1, n) - st.get(in[c], out[c]);
            }
            else{
                ans = st.get(in[v], out[v]);
            }
            cout << ans << '\n';
        }
    }
}