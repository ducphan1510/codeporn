#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 10;
int n, a[(1 << nmax) + 3], b[(1 << nmax) + 3], cnt[(1 << nmax) + 3];
long long p[nmax + 3];
bool c[(1 << nmax)][(1 << nmax)], vis[(1 << nmax)];
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n;
    for(int i = 0; i < n; i++) cin >> p[i];
    for(int i = 0; i < (1 << n); i++){
        string s;
        cin >> s;
        for(int j = 0; j < (1 << n); j++) c[i][j] = (s[j] == '#'), cnt[i] += c[i][j];
    }
    int curp = 0;
    vector<int> abase;
    for(int i = 0; i < (1 << n); i++){
        if(cnt[i] == (1 << (n - 1))){
            if(curp < n) a[i] = (1 << curp), abase.push_back(i), curp++;
            else{
                cout << "No\n";
                return 0;
            }
        }
    }
    if(abase.size() != n){
        cout << "No\n";
        return 0;
    }
    vector<pair<int, int>> bbase;
    for(int j = 0; j < (1 << n); j++){
        int mask = 0;
        for(int i = 0; i < n; i++) if(c[abase[i]][j]) mask = on(mask, i);
        b[j] = mask;
        if(vis[mask]){
            cout << "No\n";
            return 0;
        }
        vis[mask] = true;
        if(cnt_bit(mask) == 1) bbase.push_back({j, mask});
    }
    if(bbase.size() != n){
        cout << "No\n";
        return 0;
    }
    memset(vis, 0, sizeof(vis));
    for(int i = 0; i < n; i++) vis[(1 << i)] = true;
    for(int i = 0; i < (1 << n); i++){
        if(a[i]) continue;
        int mask = 0;
        for(int j = 0; j < n; j++) if(c[i][bbase[j].first]) mask |= bbase[j].second;
        if(vis[mask]){
            cout << "No\n";
            return 0;
        }
        a[i] = mask;
        vis[mask] = true;
    }
    for(int i = 0; i < (1 << n); i++){
        for(int j = 0; j < (1 << n); j++){
            int mask = (a[i] & b[j]);
            if(cnt_bit(mask) > 0 and !c[i][j]){
                cout << "No\n";
                return 0;
            }
            if(!cnt_bit(mask) and c[i][j]){
                cout << "No\n";
                return 0;
            }
        }
    }
    cout << "Yes\n";
    for(int i = 0; i < (1 << n); i++){
        long long val = 1;
        for(int j = 0; j < n; j++) if(getbit(a[i], j)) val *= p[j];
        cout << val << ' ';
    }
    cout << '\n';
    for(int i = 0; i < (1 << n); i++){
        long long val = 1;
        for(int j = 0; j < n; j++) if(getbit(b[i], j)) val *= p[j];
        cout << val << ' ';
    }
    cout << '\n';
}
