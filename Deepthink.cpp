#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using pii=pair<int,int>;
using vii=vector<int>;
const int N=1e9+7;const int MOD=998244353;

void solve()
{
    int task,n;
    cin>>task>>n;
    vector<int> a(n);
    for(int i=0;i<n;i++)
    {
        cin>>a[i];
    }
    
    ll ans=0;
    ll l=0,r=1e18;
    while(l<=r)
    {
        ll mid=(l+r)/2;
        ll sum=0;
        for(int i=0;i<n;i++)
        {
            sum+=mid/a[i];
            if(sum>=task) break;
        }
        if(sum>=task)
        {
            ans=mid;
            r=mid-1;
        }
        else l=mid+1;
    }
    cout<<ans<<"\n";

}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // int T;cin>>T;
    // while(T--)
    solve();
    return 0;
}
