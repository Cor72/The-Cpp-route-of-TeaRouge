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
    string s;
    cin>>s;

    stack<int> st;
    ll ans=0;
    for(int i=0;i<n;i++)
    {
        if(s[i]=='(')
        {
            st.push(0);
            continue;
        }

        int empt=st.top();
        st.pop();
        bool isempt=(s[i-1]=='(');
        if(!isempt)
        {
            ans+=empt;
        }
        if(!st.empty())
        {
            st.top()+=empt+isempt;
        }
    }
    cout<<ans<<'\n';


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
