#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
const int nmax = 5e5 + 5;
const int logn = 20;
int n, m, q, eu[nmax], ev[nmax], ew[nmax], ord[nmax];
int pk[nmax], sk[nmax], rt[nmax];
int val[2 * nmax], up[2 * nmax][logn];
int pt[2 * nmax], st[2 * nmax];
int qe[nmax], tmp[2 * nmax];
int fk(int x){
    if(pk[x] == x) return x;
    return pk[x] = fk(pk[x]);
}
int ft(int x){
    if(pt[x] == x) return x;
    return pt[x] = ft(pt[x]);
}
int lift(int x, int w){
    if(val[up[x][0]] >= w) return x;
    for(int j = logn - 1; j >= 0; j--){
        if(val[up[x][j]] < w) x = up[x][j];
    }
    return x;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m;
    for(int i = 1; i <= m; i++){
        cin >> eu[i] >> ev[i] >> ew[i];
        ord[i] = i;
    }
    sort(ord + 1, ord + m + 1, [](int a, int b){ return ew[a] < ew[b]; });
    for(int i = 1; i <= n; i++){
        pk[i] = i;
        sk[i] = 1;
        rt[i] = i;
        val[i] = 0;
    }
    int tot = n;
    for(int i = 1; i <= m; i++){
        int id = ord[i];
        int ru = fk(eu[id]), rv = fk(ev[id]);
        if(ru != rv){
            tot++;
            val[tot] = ew[id];
            up[rt[ru]][0] = tot;
            up[rt[rv]][0] = tot;
            if(sk[ru] < sk[rv]) swap(ru, rv);
            pk[rv] = ru;
            sk[ru] += sk[rv];
            rt[ru] = tot;
        }
    }
    for(int i = tot; i >= 1; i--){
        if(!up[i][0]) up[i][0] = i;
        for(int j = 1; j < logn; j++)
            up[i][j] = up[up[i][j - 1]][j - 1];
    }
    for(int i = 1; i <= tot; i++){
        pt[i] = i;
        st[i] = 1;
    }
    cin >> q;
    while(q--){
        int k;
        cin >> k;
        for(int i = 1; i <= k; i++) cin >> qe[i];
        sort(qe + 1, qe + k + 1, [](int a, int b){ return ew[a] < ew[b]; });
        bool ok = true;
        for(int l = 1; l <= k and ok; ){
            int r = l, w = ew[qe[l]], cnt = 0;
            while(r <= k and ew[qe[r]] == w) r++;
            for(int i = l; i < r; i++){
                int id = qe[i];
                int fu = ft(lift(eu[id], w));
                int fv = ft(lift(ev[id], w));
                if(fu == fv){
                    ok = false;
                    break;
                }
                if(st[fu] < st[fv]) swap(fu, fv);
                pt[fv] = fu;
                st[fu] += st[fv];
                tmp[++cnt] = fu;
                tmp[++cnt] = fv;
            }
            for(int i = 1; i <= cnt; i++){
                int x = tmp[i];
                pt[x] = x;
                st[x] = 1;
            }
            l = r;
        }
        if(ok) cout << "YES
";
        else cout << "NO
";
    }
}