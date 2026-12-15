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
        cin >> n;
        n--;
        if(!n){
            cout << 1 << '\n';
            continue;
        }
        if(n % 4 == 2) cout << 0 << '\n';
        else if(n % 4 == 0) cout << 2 << '\n';
        else if(n % 4 == 1) cout << 2 << '\n';
        else cout << 1 << '\n';
    }
}