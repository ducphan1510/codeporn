#include <bits/stdc++.h>
#define NAME "ahc001_a"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 2e2;
const auto time_limit = 4.0 * CLOCKS_PER_SEC;
int n, x[nmax + 3], y[nmax + 3];
long long r[nmax + 3];
mt19937_64 rng(67671510);
int rnd(int l, int r){return l + (int)(rng() % (unsigned long long)(r - l + 1));}
double rng_db(){return (double)(rng() % 10000 + 1) / 10000.0;}
struct hcn{
    int x, y, u, v;
    long long area(){return 1ll * (u - x) * (v - y);}
} a[nmax + 3], ans[nmax + 3];
bool valid(const hcn& s1, const hcn& s2){
    return s1.u <= s2.x or s2.u <= s1.x or s1.v <= s2.y or s2.v <= s1.y;
}
bool check(int id){
    for(int i = 1; i <= n; i++){
        if(i == id) continue;
        if(!valid(a[i], a[id])) return false;
    }
    return true;
}
double p(int id){
    long long s_area = a[id].area();
    double s = (double)min(r[id], s_area) / (double)max(r[id], s_area);
    return (1.0 - (1.0 - s) * (1.0 - s)) * 1e9 / n;
}
bool nxt_move(int& id, hcn& old_box, double &delta, double& cur){
    id = rnd(1, n);
    old_box = a[id];
    double old_p = p(id);

    int side = rnd(1, 4);
    int d = rnd(-300, 300);
    if(d == 0) return false;

    if(side == 1) a[id].x = max(0, min(x[id], a[id].x + d));
    else if(side == 2) a[id].u = max(x[id] + 1, min(10000, a[id].u + d));
    else if(side == 3) a[id].y = max(0, min(y[id], a[id].y + d));
    else a[id].v = max(y[id] + 1, min(10000, a[id].v + d));

    if(a[id].x == old_box.x and a[id].u == old_box.u and a[id].y == old_box.y and a[id].v == old_box.v) return false;
    if(!check(id)){
        a[id] = old_box;
        return false;
    }
    cur -= old_p - p(id);
    delta = old_p - p(id);
    return true;
}
double t0 = 2e6, T = 2e6, t1 = 2e2;
void solve(){
    long long best = 0;
    double cur = 0;
    for(int i = 1; i <= n; i++) cur += p(i) / (1.0 * n);
    best = max(best, (long long)(cur));
    int id, loop = 0;
    hcn old_box;
    while(clock() <= time_limit){
        double delta;
        loop++;
        if(loop % 1024 == 0){
            double prog = (double)(clock()) / (double)(time_limit);
            T = t0 * pow(t1 / t0, prog);
        }
        if(!nxt_move(id, old_box, delta, cur)) continue;
        if(delta <= 0){
            if(cur > best) for(int i = 1; i <= n; i++) ans[i] = a[i];
            best = max(best, (long long)(cur));
        }
        else{
            double rn = rng_db(), chance = exp((-delta) / T);
            if(rn <= chance) continue;
            delta -= p(id);
            cur -= p(id) / (1.0 * n);
            a[id] = old_box;
            delta += p(id);
            cur += p(id) / (1.0 * n);
        }
    }
    for(int i = 1; i <= n; i++) cout << ans[i].x << ' ' << ans[i].y << ' ' << ans[i].u << ' ' << ans[i].v << '\n';
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> x[i] >> y[i] >> r[i], a[i] = {x[i], y[i], x[i] + 1, y[i] + 1};
    solve();
}
