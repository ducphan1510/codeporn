#include <bits/stdc++.h>
using namespace std;
deque<long long> a;
int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int n,x,type;
    cin>>n;
    while(n--)
    {
        cin>>type;
        if(type==1)
            cin>>x,a.push_front(x);
        if(type==2)
            a.pop_front();
        if(type==3)
        {
            long long j=-1e18;
            for(auto i:a)
                j = max(j,i);
            cout<<j<<'\n';
        }
    }
    return 0;
}
