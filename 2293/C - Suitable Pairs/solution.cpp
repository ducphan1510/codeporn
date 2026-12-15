#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 2e5;
int n, a[nmax + 3], l[nmax + 3], r[nmax + 3], spl[nmax + 3][__lg(nmax) + 3], spr[nmax + 3][__lg(nmax) + 3], last[nmax + 3];
void build(){
    for(int i = 1; i <= n; i++) spl[i][0] = l[i], spr[i][0] = r[i];
    for(int k = 1; k <= __lg(n); k++)
        for(int i = 1; i <= n - (1 << k) + 1; i++)
            spl[i][k] = max(spl[i][k - 1], spl[i + (1 << (k - 1))][k - 1]), spr[i][k] = min(spr[i][k - 1], spr[i + (1 << (k - 1))][k - 1]);
}
int getl(int l, int r){
    if(l > r) return 0;
    int k = __lg(r - l + 1);
    return max(spl[l][k], spl[r - (1 << k) + 1][k]);
}
int getr(int l, int r){
    if(l > r) return n + 1;
    int k = __lg(r - l + 1);
    return min(spr[l][k], spr[r - (1 << k) + 1][k]);
}
vector<int> pos[nmax + 3];
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    int t;
    cin >> t;
    while(t--){
        cin >> n;
        vector<int> b;
        for(int i = 1; i <= n; i++) cin >> a[i], b.push_back(a[i]), l[i] = 0, r[i] = n + 1, pos[i].clear();
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());
        for(int i = 1; i <= n; i++) a[i] = lower_bound(b.begin(), b.end(), a[i]) - b.begin() + 1, pos[a[i]].push_back(i);
        memset(last, 0, sizeof(int) * (n + 1));
        for(int i = 1; i <= n; i++){
            if(last[a[i]]) l[i] = last[a[i]];
            last[a[i]] = i;
        }
        memset(last, 0, sizeof(int) * (n + 1));
        for(int i = n; i >= 1; i--){
            if(last[a[i]]) r[i] = last[a[i]];
            last[a[i]] = i;
        }
        build();
        int ans = 0;
        for(int i = 1; i <= n; i++){
            if((int)pos[i].size() <= 1) continue;
            for(int j = 1; j < pos[i].size(); j++){
                {
                    int l = pos[i][j - 1], r = pos[i][j];
                    int gl = getl(l + 1, r - 1), gr = getr(l + 1, r - 1);
                    if(!(l < gl and gl < r) and !(l < gr and gr < r)) ans++;
                }
                if(j > 1){
                    int l = pos[i][j - 2], r = pos[i][j];
                    int gl = getl(l + 1, r - 1), gr = getr(l + 1, r - 1);
                    if(!(l < gl and gl < r) and !(l < gr and gr < r)) ans++;
                }
            }
        }
        cout << ans << '\n';
    }
}