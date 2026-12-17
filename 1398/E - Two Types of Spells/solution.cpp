#include<bits/stdc++.h>
#define NAME "cbd"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcount(mask);}
set<int> S, s[2];
long long sum[2];
int cnt[2], n;
void upd(int id){
    int x = *s[id].rbegin();
    if(id == 1) x = *s[id].begin();
    bool d = S.count(x);
    sum[id] -= x, sum[!id] += x;
    s[id].erase(x), s[!id].insert(x);
    cnt[id] -= d, cnt[!id] += d;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".INP", "r")){
        freopen(NAME".INP", "r", stdin);
        freopen(NAME".OUT", "w", stdout);
    }
    cin >> n;
    for(int i = 0; i < n; ++i){
        int tp, x;
        cin >> tp >> x;
        if(x > 0){
            sum[0] += x;
            s[0].insert(x);
            cnt[0] += tp;
            if (tp) S.insert(x);
        }
        else{
            x = -x;
            int id = 0;
            if(s[1].count(x)) id = 1;
            else assert(s[0].count(x));
            sum[id] -= x;
            s[id].erase(x);
            cnt[id] -= tp;
            if(tp){
                assert(S.count(x));
                S.erase(x);
            }
        }
        int s2 = cnt[0] + cnt[1];
        while(s[1].size() < s2) upd(0);
        while(s[1].size() > s2) upd(1);
        while(s[1].size() > 0 and s[0].size() > 0 and *s[0].rbegin() > *s[1].begin()){
            upd(0);
            upd(1);
        }
        long long res = sum[0] + sum[1] * 2;
        if(cnt[1] == s2 and s2 > 0){
            res -= *s[1].begin();
            if (s[0].size() > 0) res += *s[0].rbegin();
        }
        cout << res << '\n';
    }
}