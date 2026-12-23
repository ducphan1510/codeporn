#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return (on(mask, i) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 1e5;
int n;
vector<int> adj[nmax + 3];
namespace sub1{
    bool checksub(){
        for(int u = 1; u <= n; u++) if(adj[u].size() > 2) return false;
        return true;
    }
    void solve(){
        string ans = "Z";
        char cur = 'Z';
        while(cur != 'A' and ans.size() < n){
            cur--;
            ans = ans + cur + ans;
        }
        vector<char> res(n + 1);
        if(ans.size() < n) cout << "Impossible!";
        else{
            int cur;
            for(int u = 1; u <= n; u++) if(adj[u].size() == 1) cur = u;
            int p = 0, ptr = 0;
            while(true){
                res[cur] = ans[ptr++];
                bool Move = false;
                for(auto v : adj[cur]){
                    if(v == p) continue;
                    p = cur;
                    cur = v;
                    Move = true;
                    break;
                }
                if(!Move) break;
            }
            for(int i = 1; i <= n; i++) cout << res[i] << ' ';
            cout << '\n';
        }
    }
}
namespace sub2{
    pair<int, int> dfs(int u, int p, int dist){
        pair<int, int> best = {dist, u};
        for(auto v : adj[u]){
            if(v == p) continue;
            best = max(best, dfs(v, u, dist + 1));
        }
        return best;
    }
    bool checksub(){
        pair<int, int> s1 = dfs(1, 0, 0);
        pair<int, int> s2 = dfs(s1.second, 0, 0);
        return s2.first <= 50;
    }
    char ans[nmax + 3];
    int sz[nmax + 3];
    void build_sz(int u, int p){
        sz[u] = 1;
        for(auto v : adj[u]){
            if(v == p) continue;
            build_sz(v, u);
            sz[u] += sz[v];
        }
    }
    int centroid(int u, int p, int total){
        for(auto v : adj[u]){
            if(v == p) continue;
            if(sz[v] > total / 2) return centroid(v, u, total);
        }
        return u;
    }
    bool bfs(int u, int p, int dist){
        if(dist == 26) return false;
        ans[u] = 'A' + dist;
        for(auto v : adj[u]){
            if(v == p) continue;
            if(!bfs(v, u, dist + 1)) return false;
        }
        return true;
    }
    void solve(){
        build_sz(1, 0);
        int u = centroid(1, 0, n);
        if(!bfs(u, 0, 0)) cout << "Impossible!";
        else for(int u = 1; u <= n; u++) cout << ans[u] << ' ';
    }
}
namespace sub3{
    bool vis[nmax + 3];
    int sz[nmax + 3], cendepth[nmax + 3];
    void build_sz(int u, int p){
        sz[u] = 1;
        for(auto v : adj[u]){
            if(v == p or vis[v]) continue;
            build_sz(v, u);
            sz[u] += sz[v];
        }
    }
    int centroid(int u, int p, int total){
        for(auto v : adj[u]){
            if(v == p or vis[v]) continue;
            if(sz[v] > total / 2) return centroid(v, u, total);
        }
        return u;
    }
    void dfs(int u, int dep){
        build_sz(u, 0);
        int cen = centroid(u, 0, sz[u]);
//        cout << cen << '\n';
        vis[cen] = true;
        cendepth[cen] = dep;
        for(auto v : adj[cen]){
            if(vis[v]) continue;
            dfs(v, dep + 1);
        }
    }
    void solve(){
        dfs(1, 0);
        for(int u = 1; u <= n; u++) cout << (char)('A' + cendepth[u]) << ' ';
        cout << '\n';
    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n;
    for(int i = 1, u, v; i < n; i++) cin >> u >> v, adj[u].push_back(v), adj[v].push_back(u);
    if(sub1::checksub()) sub1::solve();
    else if(sub2::checksub()) sub2::solve();
    else sub3::solve();
}
