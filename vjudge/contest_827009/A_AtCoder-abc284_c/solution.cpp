#include <bits/stdc++.h>
using namespace std;
const int nmax = 1e2;
int n,m;
vector<int> adj[nmax+1];
void Cin()
{
    cin>>n>>m;
    while(m--)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
}
bool visited[nmax+3];
void dfs(int u)
{
    visited[u] = true;
    for(auto v : adj[u])
    {
        if(!visited[v])
            dfs(v);
    }
}
void solve()
{
    int ans = 0;
    for(int i=1;i<=n;i++)
    {
        if(!visited[i])
            ans++,dfs(i);
    }
    cout<<ans;
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    Cin();
    solve();
}
