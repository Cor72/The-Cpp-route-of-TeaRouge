#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using pii=pair<int,int>;
const int MOD=998244353;

// 测试数据（图6.17(a)，起点 1）
string D1=R"(8 9
1 2 3 4 5 6 7 8
1 2
1 3
2 4
2 5
3 6
3 7
4 8
5 8
6 7
1)";

// 第 6 题第一组：图6.17(a)，查询顶点 1 和 8
string D1Q=R"(8 9
1 2 3 4 5 6 7 8
1 2
1 3
2 4
2 5
3 6
3 7
4 8
5 8
6 7
1 8)";

// 第 6 题第二组：图6.17(a) 去掉边 (1,3)，查询顶点 4 和 6
string D2Q=R"(8 8
1 2 3 4 5 6 7 8
1 2
2 4
2 5
3 6
3 7
4 8
5 8
6 7
4 6)";

// 1 邻接矩阵 DFS
void solve1()
{
    istringstream in(D1);
    int n,m; in>>n>>m;
    vector<vector<int>> g(n,vector<int>(n,0));
    for(int i=0;i<n;i++){int x;in>>x;}
    for(int i=0;i<m;i++)
    {
        int u,v; in>>u>>v; --u;--v;
        g[u][v]=g[v][u]=1;
    }
    int s; in>>s; --s;
    vector<int> vis(n,0);
    function<void(int)> dfs=[&](int u)
    {
        cout<<u+1<<" ";
        for(int v=0;v<n;v++)
            if(g[u][v]&&!vis[v]){vis[v]=1;dfs(v);}
    };
    vis[s]=1; dfs(s); cout<<"\n";
}

// 2 邻接矩阵 BFS
void solve2()
{
    istringstream in(D1);
    int n,m; in>>n>>m;
    vector<vector<int>> g(n,vector<int>(n,0));
    for(int i=0;i<n;i++){int x;in>>x;}
    for(int i=0;i<m;i++)
    {
        int u,v; in>>u>>v; --u;--v;
        g[u][v]=g[v][u]=1;
    }
    int s; in>>s; --s;
    vector<int> vis(n,0);
    queue<int> q;
    vis[s]=1; q.push(s);
    while(!q.empty())
    {
        int u=q.front(); q.pop();
        cout<<u+1<<" ";
        for(int v=0;v<n;v++)
            if(g[u][v]&&!vis[v]){vis[v]=1;q.push(v);}
    }
    cout<<"\n";
}

// 3 邻接矩阵 DFS 生成树
void solve3()
{
    istringstream in(D1);
    int n,m; in>>n>>m;
    vector<vector<int>> g(n,vector<int>(n,0));
    for(int i=0;i<n;i++){int x;in>>x;}
    for(int i=0;i<m;i++)
    {
        int u,v; in>>u>>v; --u;--v;
        g[u][v]=g[v][u]=1;
    }
    int s; in>>s; --s;
    vector<int> vis(n,0);
    function<void(int)> dfs=[&](int u)
    {
        for(int v=0;v<n;v++)
            if(g[u][v]&&!vis[v])
            {
                cout<<"("<<u+1<<","<<v+1<<")\n";
                vis[v]=1; dfs(v);
            }
    };
    vis[s]=1; dfs(s);
}

// 4 邻接表 DFS（头插法建表）
void solve4()
{
    istringstream in(D1);
    int n,m; in>>n>>m;
    vector<vector<int>> a(n);
    for(int i=0;i<n;i++){int x;in>>x;}
    for(int i=0;i<m;i++)
    {
        int u,v; in>>u>>v; --u;--v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    for(auto &v:a) reverse(v.begin(),v.end());   // 模拟头插法
    int s; in>>s; --s;
    vector<int> vis(n,0);
    function<void(int)> dfs=[&](int u)
    {
        cout<<u+1<<" ";
        for(auto v:a[u])
            if(!vis[v]){vis[v]=1;dfs(v);}
    };
    vis[s]=1; dfs(s); cout<<"\n";
}

// 5 邻接表 BFS（头插法建表）
void solve5()
{
    istringstream in(D1);
    int n,m; in>>n>>m;
    vector<vector<int>> a(n);
    for(int i=0;i<n;i++){int x;in>>x;}
    for(int i=0;i<m;i++)
    {
        int u,v; in>>u>>v; --u;--v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    for(auto &v:a) reverse(v.begin(),v.end());   // 模拟头插法
    int s; in>>s; --s;
    vector<int> vis(n,0);
    queue<int> q;
    vis[s]=1; q.push(s);
    while(!q.empty())
    {
        int u=q.front(); q.pop();
        cout<<u+1<<" ";
        for(auto v:a[u])
            if(!vis[v]){vis[v]=1;q.push(v);}
    }
    cout<<"\n";
}

// 6 邻接表判断两点是否连通
bool conn(const string &data)
{
    istringstream in(data);
    int n,m; in>>n>>m;
    vector<vector<int>> a(n);
    for(int i=0;i<n;i++){int x;in>>x;}
    for(int i=0;i<m;i++)
    {
        int u,v; in>>u>>v; --u;--v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    int s,t; in>>s>>t; --s;--t;
    vector<int> vis(n,0);
    function<void(int)> dfs=[&](int u)
    {
        vis[u]=1;
        for(auto v:a[u]) if(!vis[v]) dfs(v);
    };
    dfs(s);
    return vis[t];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    cout<<"[1] 邻接矩阵 DFS："; solve1();
    cout<<"[2] 邻接矩阵 BFS："; solve2();
    cout<<"[3] DFS 生成树：\n"; solve3();
    cout<<"[4] 邻接表 DFS（头插）："; solve4();
    cout<<"[5] 邻接表 BFS（头插）："; solve5();
    cout<<"[6] 连通性 1-8："; cout<<(conn(D1Q)?"connected":"disconnected")<<"\n";
    cout<<"[6] 连通性 4-6："; cout<<(conn(D2Q)?"connected":"disconnected")<<"\n";
    return 0;
}
