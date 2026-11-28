#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using pii=pair<int,int>;
using vii=vector<int>;
const int N=1e9+7;const int MOD=998244353;

void solve()
{
    int n=8;int ans=0;
    vector<char> a(n);
    for(int i=0;i<n;i++)
    {
        cin>>a[i];
    }
    vector<string> c(3);
    for(int i=0;i<3;i++)
    {
        cin>>c[i];
    }
    vector<char> b(n);
    for(int i=0;i<n;i++)
    {
        cin>>b[i];
    }
    vector<string> d(3);
    for(int i=0;i<3;i++)
    {
        cin>>d[i];
    }
    for(int i=0;i<n;i++)
    {
        if(a[i]==b[i]) ans+=5;
    }
    // cout<<ans<<" ";
    for(int i=0;i<3;i++)
    {
        int tmp=0;
        for(int j=0;j<d[i].size();j++)
        {
            if(c[i].find(d[i][j])==-1) {tmp=0;break;}
            if(c[i].size()==3) tmp+=2;
            else if(c[i].size()==2) tmp+=3;
        }
        ans+=tmp;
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
