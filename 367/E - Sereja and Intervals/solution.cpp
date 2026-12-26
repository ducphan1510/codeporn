#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
const int nmax = 320;
const int mod = 1e9 + 7;
long long getbit(long long mask, long long i){return (mask & (1 << i));}
long long on(long long mask, long long i){return (mask bitor (1 << i));}
long long off(long long mask, long long i){return ((mask bitor (1 << i)) ^ (1 << i));}
int cnt_bit(long long mask){return __builtin_popcount(mask);}
int n, m, x, dp[nmax + 3][nmax + 3];
void add(int &a, int b){
    a += b;
    if(a >= mod) a -= mod;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m >> x;
    if(n > m){
        cout << 0 << '\n';
        return 0;
    }
    dp[0][0] = 1;
    for(int p = 1; p <= m; p++){
        int lim = min(p - 1, n);
        if(p == x){
            for(int j = lim; j >= 0; j--){
                for(int k = j; k >= 0; k--){
                    int v = dp[j][k];
                    if(!v) continue;
                    dp[j][k] = 0;
                    if(j + 1 <= n){
                        add(dp[j + 1][k], v);
                        add(dp[j + 1][k + 1], v);
                    }
                }
            }
        }
        else{
            for(int j = lim; j >= 0; j--){
                for(int k = j; k >= 0; k--){
                    int v = dp[j][k];
                    if(!v) continue;
                    if(j + 1 <= n){
                        add(dp[j + 1][k], v);
                        add(dp[j + 1][k + 1], v);
                    }
                    if(k + 1 <= j) add(dp[j][k + 1], v);
                }
            }
        }
    }
    long long ans = dp[n][n];
    for(int i = 1; i <= n; i++) ans = ans * i % mod;
    cout << ans << '\n';
}