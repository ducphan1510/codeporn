#include <bits/stdc++.h>
using namespace std;
const int nmax = 1e3;
int n,m;
char a[nmax+3][nmax+3];
void Cin()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            cin>>a[i][j];
}
pair<int,int> Move[5] = {{1,0},{-1,0},{0,1},{0,-1}};
bool visited[nmax+3][nmax+3];
void dfs(int x,int y)
{
    visited[x][y] = true;
    for(int i=0;i<4;i++)
    {
        int next_x = x + Move[i].first;
        int next_y = y + Move[i].second;
        if(!(next_x<=n and next_x>0 and next_y<=m and next_y>0))
            continue;
        if(a[next_x][next_y]=='#')
            continue;
        if(!visited[next_x][next_y])
            dfs(next_x,next_y);
    }
}
void solve()
{
    int ans = 0;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=m;j++)
        {
            if(a[i][j]=='#' or visited[i][j])
                continue;
            ans++;
            dfs(i,j);
        }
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
