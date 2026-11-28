#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using pii=pair<int,int>;
using vii=vector<int>;
const int N=1e9+7;const int MOD=998244353;

void solve()
{
    int n;
    cin>>n;
    ll ans=LLONG_MAX;
    int cnt=0;
    vector<int> a(n);
    for(int i=0;i<n;i++)
    {
        cin>>a[i];
    }
    vector<ll> fo(n,0);
    vector<ll> ed(n,0);
    ll tmp=a[0];
    for(int i=1;i<n;i++){
        if(a[i]<=tmp) fo[i]=abs(tmp-a[i])+1;
        if(a[i]<=tmp) tmp++;
        else tmp=a[i];
        // cout<<fo[i]<<" ";
    }
    // cout<<"\n";
    tmp=a[n-1];
    for(int i=n-2;i>=0;i--){
        if(a[i]<=tmp) ed[i]=abs(tmp-a[i])+1;
        if(a[i]<=tmp) tmp++;
        else tmp=a[i];
        // cout<<ed[i]<<" ";
    }
    vector<ll> fo1=fo;
    vector<ll> ed1=ed;

    // for(int i=0;i<n;i++)
    // {
    //     cout<<fo[i]<<" ";
    // }
    // cout<<"\n";
    // for(int i=0;i<n;i++)
    // {
    //     cout<<ed[i]<<" ";
    // }
    // cout<<"\n";

    for(int i=1;i<n;i++){
        fo[i]=fo[i]+fo[i-1];
    }
    for(int i=n-2;i>=0;i--){
        ed[i]=ed[i]+ed[i+1];
        // cout<<ed[i]<<" ";
    }
    for(int i=1;i<n-1;i++)
    {
        fo[i]=fo[i]+ed[i];
        // cout<<fo[i]<<" ";
        if(ans>fo[i]-ed1[i]-fo1[i]+max(ed1[i],fo1[i])) cnt=i;
        ans=min(ans,fo[i]-ed1[i]-fo1[i]+max(ed1[i],fo1[i]));
    }
    // cout<<cnt<<" "<<ed1[cnt]<<" "<<fo1[cnt]<<"\n";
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
