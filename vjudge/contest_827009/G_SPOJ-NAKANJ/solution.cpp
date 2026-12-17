#include <bits/stdc++.h>
using namespace std;
const int n = 8;
int t,d[n+3][n+3][n+3][n+3]; // tại x y đến u v ngắn nhất
struct pos
{
    int x,y,val;
};
struct sx
{
    bool operator()(pos a,pos b)
    {
        return a.val > b.val;
    }
};
pair<int,int> Move[9] = {{2,1},{2,-1},{-2,1},{-2,-1},{1,2},{-1,2},{1,-2},{-1,-2}};
void dijsktra(int x,int y)
{
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
            d[x][y][i][j] = 1e9;
    }
    priority_queue<pos,vector<pos>,sx> pq;
    d[x][y][x][y] = 0;
    pq.push({x,y,0});
    while(!pq.empty())
    {
        auto [u,v,val] = pq.top();
        pq.pop();
        if(d[x][y][u][v] < val)
            continue;
        for(int i=0;i<8;i++)
        {
            int next_x = u + Move[i].first;
            int next_y = v + Move[i].second;
            if(!(next_x>0 and next_x<=n and next_y>0 and next_y<=n))
                continue;
            if(d[x][y][next_x][next_y] > d[x][y][u][v] + 1)
            {
                d[x][y][next_x][next_y] = d[x][y][u][v] + 1;
                pq.push({next_x,next_y,d[x][y][next_x][next_y]});
            }
        }
    }
}
pair<int,int> conv(string a)
{
    return {a[0]-'a'+1,a[1]-'0'};
}
void solve()
{
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            dijsktra(i,j);
    cin>>t;
    while(t--)
    {
        string a,b;
        cin>>a>>b;
        auto [x,y] = conv(a);
        auto [u,v] = conv(b);
        cout<<d[x][y][u][v]<<'\n';
    }
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    solve();
}
