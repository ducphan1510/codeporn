#include <bits/stdc++.h>
using namespace std;
const int nmax = 1e3;
int n,m;
pair<int,int> Start,End;
char a[nmax+3][nmax+3];
void Cin()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=m;j++)
        {
            cin>>a[i][j];
            if(a[i][j]=='A')
                Start.first = i,Start.second = j;
            if(a[i][j]=='B')
                End.first = i,End.second = j;
        }
    }
}
bool visited[nmax+3][nmax+3];
pair<int,int> track[nmax+3][nmax+3],Move[5] = {{0,1},{0,-1},{1,0},{-1,0}};
struct state
{
    int x,y,dist;
};
char Move_char(int next_x,int next_y,int x,int y)
{
    if(next_x-x==1)
        return 'U';
    if(next_x-x==-1)
        return 'D';
    if(next_y-y==1)
        return 'L';
    return 'R';
}
void bfs()
{
    queue<state> q;
    q.push({Start.first,Start.second,0});
    while(!q.empty())
    {
        auto [x,y,val] = q.front();
        if(x==End.first and y==End.second)
        {
            cout<<"YES"<<'\n'<<val<<'\n';
            int cur_x = x,cur_y = y;
            string ans;
            while(!(cur_x == Start.first and cur_y == Start.second))
            {
                int next_x = track[cur_x][cur_y].first;
                int next_y = track[cur_x][cur_y].second;
                ans += Move_char(next_x,next_y,cur_x,cur_y);
                cur_x = next_x;
                cur_y = next_y;
            }
            reverse(ans.begin(),ans.end());
            cout<<ans;
            return;
        }
        q.pop();
        if(visited[x][y])
            continue;
        visited[x][y] = true;
        for(int i=0;i<4;i++)
        {
            int next_x = x + Move[i].first;
            int next_y = y + Move[i].second;
            if(!(next_x > 0 and next_x<=n and next_y>0 and next_y<=m))
                continue;
            if(a[next_x][next_y]=='#' or visited[next_x][next_y])
                continue;
            track[next_x][next_y] = {x,y};
            q.push({next_x,next_y,val+1});
        }
    }
    cout<<"NO";
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    Cin();
    bfs();
}
