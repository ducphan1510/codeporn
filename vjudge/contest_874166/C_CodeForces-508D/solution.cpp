#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
long long getbit(long long mask, long long i){return (mask & (1ll << i));}
long long on(long long mask, long long i){return (mask bitor (1ll << i));}
long long off(long long mask, long long i){return ((mask bitor (1ll << i)) ^ (1ll << i));}
int cnt_bit(long long mask){return __builtin_popcountll(mask);}
const int nmax = 4000;
int n, id[80][80], cnt = 0, in[nmax + 3], out[nmax + 3], ptr[nmax + 3];
vector<int> adj[nmax + 3];
pair<char, char> a[nmax + 3];
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    vector<int> c;
    for(char cl = 'a'; cl <= 'z'; cl++) c.push_back(cl - '0');
    for(char cu = 'A'; cu <= 'Z'; cu++) c.push_back(cu - '0');
    for(char dig = '0'; dig <= '9'; dig++) c.push_back(dig - '0');
    for(int i = 0; i < c.size(); i++)
        for(int j = 0; j < c.size(); j++)
            if(!id[c[i]][c[j]]) id[c[i]][c[j]] = ++cnt, a[cnt] = {(char)(c[i] + '0'), (char)(c[j] + '0')};
    cin >> n;
    for(int i = 1; i <= n; i++){
        string s;
        cin >> s;
        int u = id[s[0] - '0'][s[1] - '0'];
        int v = id[s[1] - '0'][s[2] - '0'];
        out[u]++;
        in[v]++;
        adj[u].push_back(v);
    }
    int start = 0, End = 0, rnd;
    for(int u = 1; u <= nmax; u++){
        if(out[u] != 0 or in[u] != 0) rnd = u;
        if(abs(out[u] - in[u]) == 0) continue;
        else if(abs(out[u] - in[u]) > 1){
            cout << "NO\n";
            return 0;
        }
        else if(out[u] - in[u] == 1){
            if(start){
                cout << "NO\n";
                return 0;
            }
            start = u;
        }
        else{
            if(End){
                cout << "NO\n";
                return 0;
            }
            End = u;
        }
    }
    if((start or End) and (!start or !End)){
        cout << "NO\n";
        return 0;
    }
    vector<pair<char, char>> ans;
    stack<int> st;
    st.push((!start ? rnd : start));
    while(!st.empty()){
        int u = st.top();
        if(ptr[u] < (int)adj[u].size()) st.push(adj[u][ptr[u]++]);
        else ans.push_back(a[u]), st.pop();
    }
    if(ans.size() != n + 1){
        cout << "NO\n";
        return 0;
    }
    reverse(ans.begin(), ans.end());
    cout << "YES\n";
    for(auto [c1, c2] : ans) cout << c1;
    cout << ans[ans.size() - 1].second << '\n';
}