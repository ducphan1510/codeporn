#include <bits/stdc++.h>
#define NAME "abc"
using namespace std;
const int nmax = 1e5;
int n, m, num[nmax + 3], low[nmax + 3], mark[nmax + 3], cur = 0, cnt = 0;
vector<pair<int, int>> adj[nmax + 3];
pair<int, int> edge[nmax + 3];
stack<int> st;
bool ok[nmax + 3];
void tarjan(int u, int p){
    num[u] = low[u] = ++cur;
    for(auto [v, id] : adj[u]){
        if(v == p) continue;
        if(!num[v]){
            st.push(id);
            tarjan(v, u);
            low[u] = min(low[u], low[v]);
            if(low[v] >= num[u]){
                cnt++;
                vector<int> comp;
                int cnt_ver = 0;
                while(true){
                    int e = st.top();
                    st.pop();
                    comp.push_back(e);
                    auto [x, y] = edge[e];
                    if(mark[x] != cnt) mark[x] = cnt, cnt_ver++;
                    if(mark[y] != cnt) mark[y] = cnt, cnt_ver++;
                    if(e == id) break;
                }
                if((int)comp.size() == cnt_ver) for(int e : comp) ok[e] = true;
            }
        }
        else if(num[v] < num[u]) st.push(id), low[u] = min(low[u], num[v]);
    }
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    if(fopen(NAME".inp", "r")){
        freopen(NAME".inp", "r", stdin);
        freopen(NAME".out", "w", stdout);
    }
    cin >> n >> m;
    for(int i = 1, u, v; i <= m; i++) cin >> u >> v, edge[i] = {u, v}, adj[u].push_back({v, i}), adj[v].push_back({u, i});
    for(int u = 1; u <= n; u++) if(!num[u]) tarjan(u, 0);
    vector<int> ans;
    for(int i = 1; i <= m; i++) if(ok[i]) ans.push_back(i);
    cout << ans.size() << '\n';
    for(auto x : ans) cout << x << ' ';
    cout << '\n';
}