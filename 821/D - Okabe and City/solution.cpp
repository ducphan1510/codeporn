#include<bits/stdc++.h>
#define NAME "cbd"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcount(mask);}
const int nmax = 1e4;
int n, m, k, d[3 * nmax + 5];
vector<pair<int, int>> a;
vector<pair<int, int>> adj[3 * nmax + 5];
vector<pair<int, int>> Move = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
int id(int x, int y){
    auto ip = lower_bound(a.begin(), a.end(), make_pair(x, y));
    if(ip == a.end()) return -1;
    auto [u, v] = *ip;
    if(u == x and v == y) return ip - a.begin();
    return -1;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".INP", "r")){
        freopen(NAME".INP", "r", stdin);
        freopen(NAME".OUT", "w", stdout);
    }
    cin >> n >> m >> k;
    for(int i = 1, x, y; i <= k; i++){
        cin >> x >> y;
        a.push_back({x, y});
    }
    sort(a.begin(), a.end());
    for(int i = 0; i < k; i++){
        auto [x, y] = a[i];
        for(auto [X, Y] : Move){
            int nx = x + X, ny = y + Y;
            if(!(1 <= nx and nx <= n and 1 <= ny and ny <= m)) continue;
            int v = id(nx, ny);
            if(v != -1) adj[i].push_back({v, 0});
        }
        for(int nx = max(1, x - 1); nx <= min(n, x + 1); nx++){
            int rn = k + nx - 1;
            adj[i].push_back({rn, 1});
            adj[rn].push_back({i, 0});
        }
        for(int ny = max(1, y - 1); ny <= min(m, y + 1); ny++){
            int cn = k + n + ny - 1;
            adj[i].push_back({cn, 1});
            adj[cn].push_back({i, 0});
        }
    }
    int start = id(1, 1);
    if(start == -1){
        cout << -1 << '\n';
        return 0;
    }
    memset(d, 0x3f, sizeof(d));
    deque<int> q;
    d[start] = 0;
    q.push_back(start);
    while(!q.empty()){
        int u = q.front();
        q.pop_front();
        for(auto [v, w] : adj[u]){
            if(d[v] > d[u] + w){
                d[v] = d[u] + w;
                if(w == 0) q.push_front(v);
                else q.push_back(v);
            }
        }
    }
    int End = id(n, m);
    int ans = (End != -1 ? d[End] : min(d[k + n - 1], d[k + n + m - 1]));
    if(ans >= 1e9) cout << -1 << '\n';
    else cout << ans << '\n';
}