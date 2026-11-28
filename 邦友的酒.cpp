#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using pii=pair<int,int>;
using vii=vector<int>;
const int N=1e9+7;const int MOD=998244353;

void solve()
{
    int n,m;
    cin>>n>>m;
    vector<int> a(n);
    unordered_map<int,int> cnt;
    for(int i=0;i<n;i++)
    {
        cin>>a[i];
    }
    int l=0,r=0;
    ll kin=0;
    ll ans=0;
    while(r<n)
    {
        cnt[a[r]]++;
        if(cnt[a[r]]==1) kin++;
        while(kin>=m)
        {
            ans+=n-r;
            cnt[a[l]]--;
            if(cnt[a[l]]==0) kin--;
            l++;
        }
        r++;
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
