#include <bits/stdc++.h>
using namespace std;
long long f,s,g,u,d;
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    cin>>f>>s>>g>>u>>d;
    if((u==0 and s < g) or (d==0 and s > g))
    {
        cout<<"use the stairs";
        return 0;
    }
    long long l = g - s,ans = 1e18;
    for(long long i=0;i<=1e6;i++)
    {
        long long cur = l + i*d;
        if(u==0 and cur!=0)
            continue;
        else if(u==0 and cur==0)
        {
            ans = min(ans,i);
            continue;
        }
        long long min_pos = (d==0 ? s : s - (s/d) * d);
        if(cur%u!=0)
            continue;
        long long n = (u==0 ? 0 : cur/u);
        if(n>0 and min_pos + u > f)
            continue;

        if(n<0)
            continue;
        ans = min(ans,n + i);
    }
    if(ans==1e18)
        cout<<"use the stairs";
    else
        cout<<ans;
}
