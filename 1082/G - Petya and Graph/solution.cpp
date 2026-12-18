#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
const int nmax = 1e5;
long long getbit(long long mask, long long i){return (mask & (1 << i));}
long long on(long long mask, long long i){return (mask bitor (1 << i));}
long long off(long long mask, long long i){return ((mask bitor (1 << i)) ^ (1 << i));}
int cnt_bit(long long mask){return __builtin_popcount(mask);}
struct Edge{
    int to;
    long long cap;
    int rev;
};
int n, m, s, t, lev[nmax + 3], ptr[nmax + 3];
vector<Edge> g[nmax + 3];
void add(int u, int v, long long cap){
    g[u].push_back({v, cap, (int)g[v].size()});
    g[v].push_back({u, 0, (int)g[u].size() - 1});
}
bool bfs(){
    for(int i = 0; i <= t; i++) lev[i] = -1;
    lev[s] = 0;
    queue<int> q;
    q.push(s);
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(auto &e : g[u]){
            if(e.cap > 0 and lev[e.to] == -1){
                lev[e.to] = lev[u] + 1;
                q.push(e.to);
            }
        }
    }
    return lev[t] != -1;
}
long long dfs(int u, long long pushed){
    if(pushed == 0 or u == t) return pushed;
    for(int &cid = ptr[u]; cid < (int)g[u].size(); cid++){
        auto &e = g[u][cid];
        if(lev[e.to] == lev[u] + 1 and e.cap > 0){
            long long tr = dfs(e.to, min(pushed, e.cap));
            if(tr > 0){
                e.cap -= tr;
                g[e.to][e.rev].cap += tr;
                return tr;
            }
        }
    }
    return 0;
}
long long flow(){
    long long res = 0;
    while(bfs()){
        for(int i = 0; i <= t; i++) ptr[i] = 0;
        while(long long pushed = dfs(s, 1e18)) res += pushed;
    }
    return res;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m;
    s = 0;
    t = m + n + 1;
    for(int i = 1; i <= n; i++){
        long long a;
        cin >> a;
        add(m + i, t, a);
    }
    long long tot = 0;
    for(int i = 1; i <= m; i++){
        int u, v;
        long long w;
        cin >> u >> v >> w;
        tot += w;
        add(s, i, w);
        add(i, m + u, 1e18);
        add(i, m + v, 1e18);
    }
    cout << tot - flow() << '\n';
}