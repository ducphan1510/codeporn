#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}

const int nmax = 2e5;
int n, m;
long long d[nmax + 3][3][3];
struct state{
    int u;
    bool mx, mn;
    long long dist;
    bool operator<(const state& other) const{
        return dist > other.dist;
    }
    bool operator>(const state& other) const{
        return dist < other.dist;
    }
};
vector<pair<int, long long>> adj[nmax + 3];
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m;
    for(int i = 1, u, v, w; i <= m; i++) cin >> u >> v >> w, adj[u].push_back({v, w}), adj[v].push_back({u, w});
    memset(d, 0x3f, sizeof(d));
    priority_queue<state> pq;
    d[1][0][0] = 0;
    pq.push({1, 0, 0, 0});
    while(!pq.empty()){
        auto [u, mx, mn, dist] = pq.top();
        pq.pop();
        if(d[u][mx][mn] < dist) continue;
        for(auto [v, w] : adj[u]){
            if(d[v][mx][mn] > d[u][mx][mn] + w){
                d[v][mx][mn] = d[u][mx][mn] + w;
                pq.push({v, mx, mn, d[v][mx][mn]});
            }
            if(!mx and d[v][1][mn] > d[u][mx][mn]){
                d[v][1][mn] = d[u][mx][mn];
                pq.push({v, 1, mn, d[v][1][mn]});
            }
            if(!mn and d[v][mx][1] > d[u][mx][mn] + 2 * w){
                d[v][mx][1] = d[u][mx][mn] + 2 * w;
                pq.push({v, mx, 1, d[v][mx][1]});
            }
            if(!mx and !mn and d[v][1][1] > d[u][mx][mn] + w){
                d[v][1][1] = d[u][mx][mn] + w;
                pq.push({v, 1, 1, d[v][1][1]});
            }
        }
    }
    for(int u = 2; u <= n; u++) cout << d[u][1][1] << ' ';
}