#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1 << i));}
long long on(long long mask, long long i){return (mask bitor (1 << i));}
long long off(long long mask, long long i){return ((mask bitor (1 << i)) ^ (1 << i));}
int cnt_bit(long long mask){return __builtin_popcount(mask);}
const int nmax = 3e5;
int n;
long long a[nmax + 3];
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<tuple<long long, int, int>>> pq;
    long long ans = 0;
    cin >> n;
    for(int i = 1; i <= n; i++){
        cin >> a[i];
        bool added = false;
        if(!pq.empty()){
            auto [best, x, y] = pq.top();
            if(best <= a[i]){
                pq.pop();
                added = true;
                ans += a[i] - best;
                if(y != -1) pq.push({a[y], y, -1});
                pq.push({a[i] - a[x] + a[x], x, i});
            }
        }
        if(!added) pq.push({a[i], i, -1});
    }
    cout << ans << '\n';
}