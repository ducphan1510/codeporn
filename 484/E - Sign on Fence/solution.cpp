#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 1e5;
int n, q, l[nmax + 3], r[nmax + 3], w[nmax + 3], L[nmax + 3], R[nmax + 3], ans[nmax + 3];
long long h[nmax + 3];
vector<pair<int, int>> b;
struct node{
    int len, pre, suf, mx;
} st[4 * nmax + 3];
node mrg(node& a, node& b){
    node c = {a.len + b.len, 0, 0, 0};
    c.mx = max(a.mx, b.mx);
    c.mx = max(c.mx, a.suf + b.pre);
    c.pre = a.pre;
    c.suf = b.suf;
    if(a.pre == a.len) c.pre += b.pre;
    if(b.suf == b.len) c.suf += a.suf;
    c.mx = max({c.mx, c.pre, c.suf});
    return c;
}
void build(int id, int l, int r, int x){
    st[id].len = r - l + 1;
    if(l == r){
        st[id].pre = st[id].suf = st[id].mx = (h[l] >= x);
        return;
    }
    int mid = l + (r - l) / 2;
    build(id * 2, l, mid, x);
    build(id * 2 + 1, mid + 1, r, x);
    st[id] = mrg(st[id * 2], st[id * 2 + 1]);
}
void build(int x){build(1, 1, n, x);}
void upd(int id, int l, int r, int pos, int x){
    if(r < pos or l > pos) return;
    if(l == r){
        st[id].pre = st[id].suf = st[id].mx = x;
        return;
    }
    int mid = l + (r - l) / 2;
    upd(id * 2, l, mid, pos, x);
    upd(id * 2 + 1, mid + 1, r, pos, x);
    st[id] = mrg(st[id * 2], st[id * 2 + 1]);
}
void upd(int pos, int x){upd(1, 1, n, pos, x);}
node get(int id, int l, int r, int u, int v){
    if(r < u or l > v) return {0, 0, 0, 0};
    if(u <= l and r <= v) return st[id];
    int mid = l + (r - l) / 2;
    node L = get(id * 2, l, mid, u, v);
    node R = get(id * 2 + 1, mid + 1, r, u, v);
    return mrg(L, R);
}
int get(int l, int r){
    node ans = get(1, 1, n, l, r);
    return ans.mx;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> h[i], b.push_back({h[i], i});
    sort(b.begin(), b.end());
    cin >> q;
    for(int i = 1; i <= q; i++) cin >> l[i] >> r[i] >> w[i], L[i] = 1, R[i] = 1e9, ans[i] = -1;
    bool check = true;
    while(true){
        check = false;
        vector<int> vals;
        unordered_map<int, vector<int>> query;
        for(int i = 1; i <= q; i++){
            if(L[i] > R[i]) continue;
            check = true;
            int mid = L[i] + (R[i] - L[i]) / 2;
            vals.push_back(mid);
            query[mid].push_back(i);
        }
        if(!check) break;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int it = 0;
        while(it < b.size() and b[it].first < vals[0]) it++;
        build(vals[0]);
        for(auto x : vals){
            while(it < b.size() and b[it].first < x) upd(b[it].second, 0), it++;
            for(auto id : query[x]){
                int v = get(l[id], r[id]);
                if(v >= w[id]) ans[id] = x, L[id] = x + 1;
                else R[id] = x - 1;
            }
        }
    }
    for(int i = 1; i <= q; i++) cout << ans[i] << '\n';
}