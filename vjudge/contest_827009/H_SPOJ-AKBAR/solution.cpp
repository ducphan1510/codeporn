#include <bits/stdc++.h>
using namespace std;
const int nmax = 1e6;
int t,n,r,m,visit_id[nmax+3],id = 0;
bool ans = true;
vector<int> adj[nmax+1];
void bfs(int pos,int strength)
{
    if(!ans)
        return;
    queue<pair<int,int>> q;
    q.push({pos,strength});
    while(!q.empty())
    {
        auto [u,s] = q.front();
        q.pop();
        if(visit_id[u]==id)
            continue;
        visit_id[u] = id;
        if(s==0)
            continue;
        for(auto v : adj[u])
        {
            if(visit_id[v]==id)
                continue;
            if(visit_id[v]==0)
                q.push({v,s-1});
            else
            {
                ans = false;
                return;
            }
        }
    }
}
void solve()
{
    cin>>t;
    while(t--)
    {
        ans = true;
        cin>>n>>r>>m;
        for(int i=1; i<=nmax; i++)
            adj[i].clear();
        memset(visit_id,0,sizeof(visit_id));
        id = 0;
        while(r--)
        {
            int u,v;
            cin>>u>>v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        while(m--)
        {
            int u,s;
            cin>>u>>s;
            if(!ans)
                continue;
            id++;
            if(visit_id[u]!=0)
            {
                ans = false;
                continue;
            }
            bfs(u,s);
        }
        if(ans)
        {
            for(int i=1; i<=n; i++)
            {
                if(visit_id[i]==0)
                {
                    ans = false;
                    break;
                }
            }
        }
        cout<<(ans ? "Yes\n" : "No\n");
    }
}
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    solve();
}
