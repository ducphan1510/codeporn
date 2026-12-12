#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 1e5;
int n, q, s, tid[nmax + 3];
vector<pair<int, long long>> adj[8 * nmax + 3];
long long d[8 * nmax + 3];
vector<int> start;
void build(int id, int l, int r){
//    cout << id << ' ' << l << ' ' << r << '
';
    if(l == r){
        tid[l] = id;
        return;
    }
    int mid = l + (r - l) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    adj[id].push_back({id * 2, 0});
    adj[id].push_back({id * 2 + 1, 0});
    adj[4 * n + id * 2].push_back({4 * n + id, 0});
    adj[4 * n + id * 2 + 1].push_back({4 * n + id, 0});
}
void add(int id, int l, int r, int u, int v, int pos, int dir, long long w){
    if(r < u or l > v) return;
    if(u <= l and r <= v){
        if(dir == 2) adj[pos].push_back({id, w});
        else adj[4 * n + id].push_back({pos, w});
        return;
    }
    int mid = l + (r - l) / 2;
    add(id * 2, l, mid, u, v, pos, dir, w);
    add(id * 2 + 1, mid + 1, r, u, v, pos, dir, w);
}
void add(int l, int r, int pos, int dir, long long w){add(1, 1, n, l, r, pos, dir, w);}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> q >> s;
    build(1, 1, n);
    for(int u = 1; u <= n; u++) adj[tid[u]].push_back({tid[u] + 4 * n, 0});
    while(q--){
        int tp;
        cin >> tp;
        if(tp == 1){
            int u, v;
            long long w;
            cin >> u >> v >> w;
            adj[tid[u]].push_back({tid[v], w});
        }
        else{
            int u, l, r;
            long long w;
            cin >> u >> l >> r >> w;
            add(l, r, tid[u], tp, w);
        }
    }
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    memset(d, 0x3f, sizeof(d));
    d[tid[s]] = 0;
    pq.push({0, tid[s]});
    while(!pq.empty()){
        auto [dist, u] = pq.top();
        pq.pop();
        if(dist > d[u]) continue;
        for(auto [v, w] : adj[u]){
            if(d[v] > d[u] + w){
                d[v] = d[u] + w;
                pq.push({d[v], v});
            }
            if(v <= 4 * n and d[v + 4 * n] > d[u] + w){
                d[v + 4 * n] = d[u] + w;
                pq.push({d[v + 4 * n], v + 4 * n});
            }
        }
    }
    for(int u = 1; u <= n; u++) cout << (d[tid[u]] >= 1e18 ? -1 : d[tid[u]]) << ' ';
}