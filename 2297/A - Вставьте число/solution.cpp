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
        int n;
        long long x;
        cin >> n >> x;
        vector<long long> b(n + 2), mx(n + 2), a(n + 2);
        for(int i = 1; i <= n; i++) cin >> b[i];
        for(int i = 1; i <= n + 1; i++){
            for(int j = 1; j <= n + 1; j++){
                if(j == i) a[j] = x;
                else if(j < i) a[j] = b[j];
                else a[j] = b[j - 1];
            }
            long long Mx = 0, p = 0;
            for(int j = 1; j <= n + 1; j++){
                Mx = max(Mx, a[j]);
                p += Mx;
                if(j >= i) mx[j] = max(mx[j], p);
            }
        }
        for(int i = 2; i <= n + 1; i++) cout << mx[i] << ' ';
        cout << '\n';
    }
}