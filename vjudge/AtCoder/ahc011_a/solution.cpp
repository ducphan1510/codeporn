#include <bits/stdc++.h>
#define NAME "ahc011_a"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return (on(mask, i) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 10;
const long long base = 131;
const auto tl = 2.7 * CLOCKS_PER_SEC;
int n;
vector<pair<int, int>> Move = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
struct DSU{
    vector<int> p, sz;
    vector<bool> good;
    int n;
    DSU(int N){
        n = N;
        p.resize(n + 1);
        sz.resize(n + 1, 1);
        good.resize(n + 1, 1);
        for(int i = 1; i <= n; i++) p[i] = i;
    }
    int Find(int u){return (u == p[u] ? u : p[u] = Find(p[u]));}
    void unite(int u, int v){
        int a = Find(u), b = Find(v);
        if(a == b){
            good[a] = false;
            return;
        }
        if(sz[a] < sz[b]) swap(a, b);
        sz[a] += sz[b];
        good[a] = (good[a] and good[b]);
        p[b] = a;
    }
};
struct state{
    int a[nmax + 1][nmax + 1];
    pair<int, int> sq0;
    long long cost(){
        DSU dsu(n * n);
        vector<int> adj[n * n + 1];
        for(int i = 1; i <= n; i++){
            for(int j = 1; j <= n; j++){
                for(int k = 0; k < 4; k++){
                    if(!getbit(a[i][j], k)) continue;
                    int ni = i + Move[k].first, nj = j + Move[k].second;
                    if(!(1 <= ni and ni <= n and 1 <= nj and nj <= n)) continue;
                    int opo = (k == 0 or k == 2 ? 2 - k : 4 - k);
                    if(getbit(a[ni][nj], opo) and n * (i - 1) + j > n * (ni - 1) + nj) adj[n * (i - 1) + j].push_back(n * (ni - 1) + nj);
                }
            }
        }
        for(int i = 1; i <= n; i++)
            for(int j = 1; j <= n; j++)
                for(auto k : adj[n * (i - 1) + j])
                    dsu.unite(k, n * (i - 1) + j);
        long long cnt = 0, mx = 0;
        for(int i = 1; i <= n * n; i++){
            if(dsu.Find(i) == i and dsu.good[i]){
                cnt++;
                mx = max(mx, (long long)dsu.sz[i]);
            }
        }
        return (mx == n * n - 1 ? 1e18 : mx * 101 + cnt);
    }
    long long Hash(){
        long long ans = 0;
        for(int i = 1; i <= n; i++)
            for(int j = 1; j <= n; j++)
                ans = ans * base + a[i][j];
        return ans;
    }
};
vector<pair<state, int>> best;
const int max_state = 1030000, beam_size = 128;
pair<int, int> trace[max_state + 3];
int cur_state = 0, t;
tuple<long long, int, int> ans = {-1, 0, 0};
tuple<long long, int, int> better(tuple<long long, int, int>& X, tuple<long long, int, int> Y){
    auto [a, b, c] = X;
    auto [x, y, z] = Y;
    if(a == x){
        if(b == y) return X;
        return (b < y ? X : Y);
    }
    return (a > x ? X : Y);
}
unordered_map<long long, bool> vis;
void beam(){
    int floor = 0;
    while(floor < t and clock() <= tl){
        if(get<0>(ans) == 1e18) break;
        floor++;
        priority_queue<tuple<long long, int, int, int, int>> pq;
        for(int j = 0; j < best.size(); j++){
            auto& [cur, oid] = best[j];
            auto& [x, y] = cur.sq0;
            for(int i = 0; i < 4; i++){
                auto [X, Y] = Move[i];
                int nx = x + X, ny = y + Y;
                if(!(1 <= nx and nx <= n and 1 <= ny and ny <= n)) continue;
                swap(cur.a[x][y], cur.a[nx][ny]);
                long long H = cur.Hash();
                if(!vis[H]){
                    vis[H] = true;
                    pq.push({cur.cost(), x, y, i, j});
                }
                swap(cur.a[x][y], cur.a[nx][ny]);
            }
        }
        vector<pair<state, int>> nbest;
        for(int loop = 1; loop <= beam_size and !pq.empty(); loop++){
            auto [c, x, y, dir, j] = pq.top();
            int from = best[j].second;
            pq.pop();
            trace[++cur_state] = {from, dir};
            ans = better(ans, {c, floor, cur_state});
            swap(best[j].first.a[x][y], best[j].first.a[x + Move[dir].first][y + Move[dir].second]);
            best[j].first.sq0.first += Move[dir].first;
            best[j].first.sq0.second += Move[dir].second;
            nbest.push_back({best[j].first, cur_state});

            swap(best[j].first.a[x][y], best[j].first.a[x + Move[dir].first][y + Move[dir].second]);
            best[j].first.sq0.first -= Move[dir].first;
            best[j].first.sq0.second -= Move[dir].second;
        }
        while(!pq.empty()) pq.pop();
        swap(nbest, best);
    }
//    for(auto [cur, id] : best){
//        for(int i = 1; i <= n; i++){
//            for(int j = 1; j <= n; j++)
//                cout << cur.a[i][j] << ' ';
//            cout << '\n';
//        }
//        cout << cur.sq0.first << ' ' << cur.sq0.second << ' ' << id << '\n';
//    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> t;
    state start;
    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            char hex;
            cin >> hex;
            if(hex == '0') start.sq0 = {i, j}, start.a[i][j] = 0;
            else if('0' < hex and hex <= '9') start.a[i][j] = (hex - '0');
            else start.a[i][j] = 9 + (hex - 'a' + 1);
        }
    }
    best.push_back({start, 0});
    ans = {start.cost(), 0, 0};
    beam();
    vector<char> act;
    auto [c, floor, cur] = ans;
    while(cur != 0){
        auto [from, dir] = trace[cur];
        if(dir == 0) act.push_back('L');
        else if(dir == 1) act.push_back('U');
        else if(dir == 2) act.push_back('R');
        else act.push_back('D');
        cur = from;
    }
    reverse(act.begin(), act.end());
    for(auto c : act) cout << c;
    cout << '\n';
}
