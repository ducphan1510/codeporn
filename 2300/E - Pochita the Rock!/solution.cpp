#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
int query(int i, int j){
    cout << "? " << i << ' ' << j << '\n' << flush;
    int ans;
    cin >> ans;
    return ans;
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
        int n;
        cin >> n;
        vector<int> s1, s0;
        for(int k = 2; k <= n; k++){
            if(query(1, k) == 1) s1.push_back(k);
            else s0.push_back(k);
        }
        if(s0.empty()){
            cout << "! 1" << '\n' << flush;
            continue;
        }
        int i = 0, j = 0;
        while(i + 1 < (int)s1.size() and j < (int)s0.size()){
            if(!query(s1[i], s0[j])) i++;
            else j++;
        }
        cout << "! " << s1[i] << '\n' << flush;
    }
}