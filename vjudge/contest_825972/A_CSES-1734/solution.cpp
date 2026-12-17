#include <bits/stdc++.h>
using namespace std;
const int nmax = 2e5;
int n,q,a[nmax+3],x[nmax+3];
struct query
{
    int l,r,id;
};
query que[nmax+3];
bool sx(query a,query b)
{
    return a.r < b.r;
}
void Cin()
{
    cin>>n>>q;
    for(int i=1;i<=n;i++)
        cin>>a[i],x[i] = a[i];
    for(int i=1;i<=q;i++)
        cin>>que[i].l>>que[i].r,que[i].id = i;
    sort(que+1,que+q+1,sx);
}
void compress()
{
    sort(a+1,a+n+1);
    for(int i=1;i<=n;i++)
        x[i] = lower_bound(a+1,a+n+1,x[i])-a;
}
int last[nmax+3],BIT[nmax+3];
void upd(int idx,int val)
{
    for(;idx<=n;idx += idx&(-idx))
        BIT[idx] += val;
}
int get(int idx)
{
    int ans = 0;
    for(;idx>0;idx -= idx&(-idx))
        ans += BIT[idx];
    return ans;
}
int ans[nmax+3];
void solve()
{
    compress();
    int cur_q = 1;
    for(int i=1;i<=n;i++)
    {
        if(last[x[i]]!=0)
            upd(last[x[i]],-1);
        last[x[i]] = i;
        upd(i,1);
        while(cur_q<=q and que[cur_q].r==i)
        {
            ans[que[cur_q].id] = get(que[cur_q].r) - get(que[cur_q].l - 1);
            cur_q++;
        }
    }
    for(int i=1;i<=q;i++)
        cout<<ans[i]<<'\n';
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    Cin();
    solve();
}
