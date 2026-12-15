#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    int t;
    cin >> t;
    while(t--){
        long long a, b, ans = 1e18;
        cin >> a >> b;
        if(a == b) cout << -1 << '\n';
        else{
            for(long long i = 2; i <= sqrt(max(a, b)); i++){
                if(a % i == 0 and b % i == 0){
                    long long va = 1, vb = 1;
                    while(a % i == 0) a /= i, va *= i;
                    while(b % i == 0) b /= i, vb *= i;
                    if(va != vb) ans = min(ans, min(va, vb) * i);
                }
                else if(min(a % i, 1ll) != min(b % i, 1ll)) ans = min(ans, i);
            }
            if(a != 1 and a != b) ans = min(ans, a);
            if(b != 1 and a != b) ans = min(ans, b);
            cout << (ans == 1e18 ? -1 : ans) << '\n';
        }
    }
}