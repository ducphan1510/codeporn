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
        long long n, m;
        cin >> n >> m;
        long long t = 0;
        for(int i = 0; i < n; i++){
            long long a;
            cin >> a;
            t += a;
        }
        long long g = __gcd(n - 1, m);
        long long mx = n * (m - 1);
        long long diff = mx - t;
        cout << mx - (diff % g) << '\n';
    }
}