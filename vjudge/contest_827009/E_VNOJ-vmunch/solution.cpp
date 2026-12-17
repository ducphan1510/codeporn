#include <bits/stdc++.h>
using namespace std;
const int nmax = 1e2;
int n,m,start_x,start_y,end_x,end_y;
char a[nmax+3][nmax+3];
int d[nmax+3][nmax+3];
void Cin()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=m;j++)
        {
            cin>>a[i][j];
            if(a[i][j]=='B')
                end_x = i,end_y = j;
            if(a[i][j]=='C')
                start_x = i,start_y = j;
            d[i][j] = 1e9;
        }
    }
}
pair<int,int> Move[5] = {{0,1},{0,-1},{1,0},{-1,0}};
struct field
{
    int x,y,dist;
};
void bfs()
{
    d[start_x][start_y] = 0;
    queue<field> q;
    q.push({start_x,start_y,0});
    while(!q.empty())
    {
        auto [x,y,dist] = q.front();
        q.pop();
        if(d[x][y] < dist)
            continue;
        for(int i=0;i<4;i++)
        {
            int next_x = x + Move[i].first;
            int next_y = y + Move[i].second;
            if(!(next_x<=n and next_x>0 and next_y<=m and next_y>0))
                continue;
            if(a[next_x][next_y]=='*')
                continue;
            if(d[next_x][next_y] > d[x][y] + 1)
            {
                d[next_x][next_y] = d[x][y] + 1;
                q.push({next_x,next_y,d[next_x][next_y]});
            }
        }
    }
    if(d[end_x][end_y]==1e9)
        cout<<0;
    else
        cout<<d[end_x][end_y];
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    Cin();
    bfs();
}
