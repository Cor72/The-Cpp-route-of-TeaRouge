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
    vector<vector<int>> a(n);
    for(int i=0;i<n;i++){int x;cin>>x;}
    for(int i=0;i<m;i++)
    {
        int x,y;cin>>x>>y;
        a[x-1].push_back(y-1);
        a[y-1].push_back(x-1);
    }
    vector<int> vis(n,0);

    function<void(int)> dfs = [&](int u)
    {
        for(auto v : a[u])
        {
            if(!vis[v])
            {
                cout<<"("<<u+1<<","<<v+1<<")\n";
                vis[v] = 1;
                dfs(v);
            }
        }
    };

    function<void(int)> bfs=[&](int u)
    {
        queue<int> q;
        q.push(u);
        vis[u]=1;
        while(!q.empty())
        {
            int u=q.front();q.pop();
            cout<<u+1<<" ";
            for(auto v:a[u])
            {
                if(!vis[v])
                {
                    vis[v]=1;
                    q.push(v);
                }
            }
        }
    };
    int start;cin>>start;
    // cout<<start<<"\n";
    vis[start-1]=1;
    dfs(start-1);
    


}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    //int T;cin>>T;
    //while(T--)
    solve();
    return 0;
}