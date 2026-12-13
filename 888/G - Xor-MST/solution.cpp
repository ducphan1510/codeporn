#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
const int nmax = 3e6;
int n, cnt = 1, tr[nmax + 3][2], val[nmax + 3];
long long dp[nmax + 3];
void add(int x){
    int u = 1;
    for(int b = 29; b >= 0; b--){
        int c = x >> b & 1;
        if(!tr[u][c]) tr[u][c] = ++cnt;
        u = tr[u][c];
    }
    val[u] = x;
}
int get(int u, int x, int b){
    int res = 0;
    for(int i = b; i >= 0; i--){
        int c = x >> i & 1;
        if(tr[u][c]) u = tr[u][c];
        else res |= 1 << i, u = tr[u][c ^ 1];
    }
    return res;
}
vector<int> dfs(int u, int b){
    if(b < 0){
        dp[u] = 0;
        return {val[u]};
    }
    int u0 = tr[u][0], u1 = tr[u][1];
    if(!u0){
        vector<int> res = dfs(u1, b - 1);
        dp[u] = dp[u1];
        return res;
    }
    if(!u1){
        vector<int> res = dfs(u0, b - 1);
        dp[u] = dp[u0];
        return res;
    }
    vector<int> v0 = dfs(u0, b - 1), v1 = dfs(u1, b - 1);
    if(v0.size() > v1.size()) swap(v0, v1), swap(u0, u1);
    int best = INT_MAX;
    for(int x : v0){
        best = min(best, get(u1, x, b - 1));
        v1.push_back(x);
    }
    dp[u] = dp[u0] + dp[u1] + (1LL << b) + best;
    return v1;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n;
    for(int i = 1; i <= n; i++){
        int x;
        cin >> x;
        add(x);
    }
    dfs(1, 29);
    cout << dp[1] << '\n';
}