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
    if(n==2026) {cout<<"0"; return;}
    //查找n与2026之间有多少个闰年
    ll cnt=0;
    for(int i=n;i<2026;i++)
    {
        if(i%4==0&&i%100!=0||i%400==0) cnt+=366;
        else cnt+=365;
    }
    cout<<cnt<<"\n";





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
