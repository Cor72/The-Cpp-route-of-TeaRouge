#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using pii=pair<int,int>;
using vii=vector<int>;
const int N=1e9+7;const int MOD=998244353;

struct BIT {
    vector<int> w;
    int n;
    BIT(int n) : n(n), w(n + 1) {
    }
    void add(int x, int v) {
        for (; x <= n; x += x & -x) {
            w[x] += v;
        }
    }
    int rangeAsk(int l, int r) {
        auto ask = [&](int x) {
            int ans = 0;
            for (; x; x -= x & -x) {
                ans += w[x];
            }
            return ans;
        };
        return ask(r) - ask(l - 1);
    }
    void erase(int x, int v) {
        add(x, -v);
    }
};


void solve()
{
    int q;
    cin>>q;
    BIT st(1e5);
    while(q--){
        int op;cin>>op;
        if(op==1){
            int x;cin>>x;
            st.add(x, 1);
        }
        else if(op==2){
            int x;cin>>x;
            st.erase(x, 1);
        }
        else if(op==3){
            ll s;cin>>s;
            ll cnt = 0;
            ll l = 1, r = 1e5;
            while(l<=r){
                ll mid = (l+r)/2;
                if(st.rangeAsk(1, mid)<=s){
                    cnt = mid;
                    l = mid+1;
                }
                else{
                    r = mid-1;
                }
            }
            cout<<cnt<<"\n";
        }
    }
    // for(int i=1;i<st.w.size();i++){
    //     cout<<st.w[i]<<" ";
    // }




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
