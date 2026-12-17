#include <bits/stdc++.h>
using namespace std;
const int nmax = 2e5;
int n,q,a[nmax+3];
struct query
{
    int type,k,x;
};
query que[nmax+3];
void Cin()
{
    cin>>n>>q;
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<=q;i++)
    {
        cin>>que[i].type>>que[i].k;
        if(que[i].type==1)
            cin>>que[i].x;
    }
}
long long it[4*nmax+3][3]; // smal big
void build(int id,int l,int r)
{
    if(l==r)
    {
        it[id][1] = a[l] - l;
        it[id][2] = a[l] + l;
        return;
    }
    int mid = l+(r-l)/2;
    build(id*2,l,mid);
    build(id*2+1,mid+1,r);
    for(int i=1;i<=2;i++)
        it[id][i] = min(it[id*2][i],it[id*2+1][i]);
}
void upd(int id,int l,int r,int u,long long val)
{
    if(r < u or l > u)
        return;
    if(l==r)
    {
        it[id][1] = val - l;
        it[id][2] = val + l;
        return;
    }
    int mid = l+(r-l)/2;
    upd(id*2,l,mid,u,val);
    upd(id*2+1,mid+1,r,u,val);
    for(int i=1;i<=2;i++)
        it[id][i] = min(it[id*2][i],it[id*2+1][i]);
}
long long get(int id,int l,int r,int u,int v,int type)
{
    if(u<=l and r<=v)
        return it[id][type];
    if(r<u or l>v)
        return 6e9;
    int mid = l+(r-l)/2;
    return min(get(id*2,l,mid,u,v,type),get(id*2+1,mid+1,r,u,v,type));
}
void solve()
{
    build(1,1,n);
    for(int i=1;i<=q;i++)
    {
        if(que[i].type==1)
            upd(1,1,n,que[i].k,que[i].x);
        else
        {
            int k = que[i].k;
            long long min1 = get(1,1,n,1,k,1);
            long long min2 = get(1,1,n,k+1,n,2);
            min1 += k;
            min2 -= k;
            cout<<min(min1,min2)<<'\n';
        }
    }
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen(".inp","r",stdin);
    //freopen(".out","w",stdout);
    Cin();
    solve();
}
