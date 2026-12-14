#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 3e5;
const long long mod = 998244353;
int n, a[nmax + 3];
long long fact[nmax + 3];
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    fact[0] = 1;
    for(int i = 1; i <= nmax; i++) fact[i] = (fact[i - 1] * i) % mod;
    int t;
    cin >> t;
    while(t--){
        cin >> n;
        for(int i = 1; i <= n; i++) cin >> a[i];
        sort(a + 1, a + n + 1);
        long long s = 0;
        for(int i = 1, j; i <= n; i = j){
            j = i;
            while(j <= n and a[j] == a[i]) j++;
            long long cnt = j - i;
            s += cnt * (cnt - 1);
        }
        long long ans = fact[n - 1] * ((1ll * n * n - s) % mod) % mod;
        cout << ans << '\n';
    }
}