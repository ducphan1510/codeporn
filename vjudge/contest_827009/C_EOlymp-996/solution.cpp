#include <bits/stdc++.h>
using namespace std;
const int nmax = 1e2;
int n,s,t;
vector<int> adj[nmax+1];
void Cin()
{
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            bool check;
            cin>>check;
            if(check)
            {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }
    cin>>s>>t;
}
int d[nmax+3];
void dijsktra()
{
    for(int i=1;i<=n;i++)
        d[i] = 1e9;
    d[s] = 0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    pq.push({d[s],s});
    while(!pq.empty())
    {
        auto [val,u] = pq.top();
        pq.pop();
        if(d[u] < val)
            continue;
        for(auto v : adj[u])
        {
            if(d[v] > d[u] + 1)
            {
                d[v] = d[u] + 1;
                pq.push({d[u] + 1,v});
            }
        }
    }
    if(d[t]==1e9)
        cout<<-1;
    else
        cout<<d[t];
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    Cin();
    dijsktra();
}
