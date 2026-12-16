#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
long long exgcd(long long a, long long b, long long &x, long long &y){
    if(b == 0){
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long g = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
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
        vector<long long> a(n + 1);
        long long t = 0;
        for(int i = 1; i <= n; i++){
            cin >> a[i];
            t += a[i];
        }
        if(n == 1){
            cout << a[1] << '\n';
            cout << 0 << '\n';
            continue;
        }
        long long g = __gcd(n - 1, m);
        long long mx = n * (m - 1);
        long long diff = mx - t;
        long long r = diff % g;
        long long ans = mx - r;
        if(ans == t){
            cout << ans << '\n';
            for(int i = 1; i <= n; i++) cout << 0 << ' ';
            cout << '\n';
            continue;
        }
        long long d = (diff - r) % m;
        long long ap = (n - 1) / g;
        long long mp = m / g;
        long long dp = d / g;
        long long x, y;
        exgcd(ap, mp, x, y);
        long long inv = (x % mp + mp) % mp;
        long long S = (inv * (dp % mp)) % mp;
        vector<long long> c(n + 1);
        for(int i = 1; i <= n; i++){
            long long B = ((i == 1) ? (m - 1 - r) : (m - 1));
            long long D = ((B - a[i]) % m + m) % m;
            c[i] = ((S - D) % m + m) % m;
        }
        cout << ans << '\n';
        for(int i = 1; i <= n; i++) cout << c[i] << ' ';
        cout << '\n';
    }
}