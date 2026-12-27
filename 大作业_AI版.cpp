/*
 * 数据结构大作业：图的遍历及应用（AI 编程版）
 * ------------------------------------------------------------
 * 题目：1 邻接矩阵 DFS；2 邻接矩阵 BFS；3 邻接矩阵 DFS 生成树；
 *       4 邻接表 DFS；5 邻接表 BFS；6 邻接表判断两点是否连通。
 *
 * 说明：
 *   全部测试数据写在 runDemo() 中，运行后自动依次演示 6 道题和
 *   一组健壮性测试；“提问 -> 回显输入 -> 输出结果”的格式与手工
 *   在控制台输入时一致，方便核对和截图。
 *   若需手动输入，把 runDemo() 中每题的 istringstream 换成 cin 即可。
 *
 * 约定：
 *   输入顶点编号为 1~n；程序内部统一减 1 存为 0~n-1，输出时再加 1 还原。
 */
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <limi
#include <algorithm>
#include <utility>

using namespace std;

const int MAX_N = 1000;          // 允许的最大顶点数

struct Edge
{
    int u;                       // 0 基下标
    int v;
};

/* ==================== 公共部分：输入校验与建图 ==================== */

// 从输入流读入一个整数并回显；读到字母等非法字符时，清除错误状态、
// 丢弃本行剩余内容并给出提示，避免程序陷入死循环。
bool readInt(istream &in, ostream &out, int &x)
{
    if (in >> x)
    {
        out << x;
        return true;
    }
    in.clear();
    in.ignore(numeric_limits<streamsize>::max(), '\n');
    out << "\n[错误] 输入的不是整数，请检查输入数据。\n";
    return false;
}

// 检查第 no 条边 (u,v) 是否合法；合法返回 true，否则输出警告并返回 false
bool checkEdge(int u, int v, int n, const vector<Edge> &edges, int no, ostream &out)
{
    if (u < 1 || u > n || v < 1 || v > n)
    {
        out << "[警告] 第 " << no << " 条边 (" << u << "," << v << ") 端点越界，已忽略。\n";
        return false;
    }
    if (u == v)
    {
        out << "[警告] 第 " << no << " 条边 (" << u << "," << v << ") 是自环，已忽略。\n";
        return false;
    }
    for (const Edge &e : edges)
    {
        if ((e.u == u - 1 && e.v == v - 1) || (e.u == v - 1 && e.v == u - 1))
        {
            out << "[警告] 第 " << no << " 条边 (" << u << "," << v
                << ") 与前面已输入的边重复，已忽略。\n";
            return false;
        }
    }
    return true;
}

// 按题目格式读入 n、m、n 个顶点信息与 m 条无向边，边存入 edges（0 基）。
// 返回 false 表示输入非法，本题应终止。
bool readGraph(istream &in, ostream &out, int &n, vector<Edge> &edges)
{
    int m;
    out << "请输入顶点个数 n 和边数 m（n>0，m>=0）：";
    if (!readInt(in, out, n))
        return false;
    out << ' ';
    if (!readInt(in, out, m))
        return false;
    out << '\n';

    if (n <= 0)
    {
        out << "[错误] 顶点个数 n=" << n << " 非法，n 必须为正整数。\n";
        return false;
    }
    if (n > MAX_N)
    {
        out << "[错误] 顶点个数 n=" << n << " 超过上限 " << MAX_N << "。\n";
        return false;
    }
    if (m < 0)
    {
        out << "[错误] 边数 m=" << m << " 非法，m 不能为负数。\n";
        return false;
    }

    // 第二行顶点信息：本题顶点编号固定为 1~n，读入用于校验
    out << "请输入 " << n << " 个顶点信息（编号 1~" << n << "）：";
    for (int i = 0; i < n; ++i)
    {
        int value;
        if (!readInt(in, out, value))
            return false;
        if (value < 1 || value > n)
        {
            out << "\n[错误] 顶点信息 " << value << " 不在 1~" << n << " 范围内。\n";
            return false;
        }
        out << (i + 1 == n ? '\n' : ' ');
    }

    // 第三行起：m 条无向边，逐条校验，非法边跳过并提示
    out << "请输入 " << m << " 条无向边（每行 u v）：";
    edges.clear();
    for (int i = 0; i < m; ++i)
    {
        int u, v;
        if (!readInt(in, out, u))
            return false;
        out << ' ';
        if (!readInt(in, out, v))
            return false;
        out << '\n';

        if (checkEdge(u, v, n, edges, i + 1, out))
            edges.push_back({u - 1, v - 1});
    }
    if (m == 0)
        out << '\n';

    out << "建图完成：顶点数 " << n << "，有效边数 " << (int)edges.size()
        << "（共输入 " << m << " 条）。\n";
    return true;
}

// 读入 1~n 范围内的顶点编号，成功返回 0 基下标，非法返回 -1
int readStart(istream &in, ostream &out, int n, const string &name)
{
    out << "请输入" << name << "（1~" << n << "）：";
    int s;
    if (!readInt(in, out, s))
        return -1;
    out << '\n';
    if (s < 1 || s > n)
    {
        out << "[错误] " << name << " " << s << " 越界（应在 1~" << n << " 之间）。\n";
        return -1;
    }
    return s - 1;
}

// 由边表构造邻接矩阵：无向边对称置 1
vector<vector<int>> buildMatrix(int n, const vector<Edge> &edges)
{
    vector<vector<int>> mat(n, vector<int>(n, 0));
    for (const Edge &e : edges)
        mat[e.u][e.v] = mat[e.v][e.u] = 1;
    return mat;
}

// 由边表构造邻接表：尾插法，邻接点顺序与输入顺序一致
vector<vector<int>> buildList(int n, const vector<Edge> &edges)
{
    vector<vector<int>> adj(n);
    for (const Edge &e : edges)
    {
        adj[e.u].push_back(e.v);
        adj[e.v].push_back(e.u);
    }
    // 若改用教材的头插法，可对每个 adj[i] 执行 reverse，遍历顺序会相反
    return adj;
}

/* ==================== 递归辅助与输出 ==================== */

// 邻接矩阵 DFS：访问 u，按编号从小到大深入未访问的邻接点
void dfsMatrix(int u, const vector<vector<int>> &mat, vector<bool> &vis, vector<int> &order)
{
    order.push_back(u + 1);
    for (int v = 0; v < (int)mat.size(); ++v)
    {
        if (mat[u][v] && !vis[v])
        {
            vis[v] = true;              // 标记放在递归调用之前
            dfsMatrix(v, mat, vis, order);
        }
    }
}

// 邻接表 DFS
void dfsList(int u, const vector<vector<int>> &adj, vector<bool> &vis, vector<int> &order)
{
    order.push_back(u + 1);
    for (int v : adj[u])
    {
        if (!vis[v])
        {
            vis[v] = true;
            dfsList(v, adj, vis, order);
        }
    }
}

// 生成树 DFS：发现未访问顶点 v 时，边 (u,v) 就是一条树边
void dfsTree(int u, const vector<vector<int>> &mat, vector<bool> &vis,
             vector<pair<int, int>> &treeEdges)
{
    for (int v = 0; v < (int)mat.size(); ++v)
    {
        if (mat[u][v] && !vis[v])
        {
            treeEdges.push_back({u + 1, v + 1});
            vis[v] = true;
            dfsTree(v, mat, vis, treeEdges);
        }
    }
}

void printSequence(const vector<int> &order, ostream &out)
{
    for (size_t i = 0; i < order.size(); ++i)
    {
        if (i > 0)
            out << ' ';
        out << order[i];
    }
    out << '\n';
}

/* ==================== 六道题 ==================== */

// 第 1 题：邻接矩阵的深度优先搜索遍历（时间 O(n^2)，空间 O(n)）
void matrixDFS(istream &in, ostream &out)
{
    out << "\n=== 第 1 题：邻接矩阵的深度优先搜索遍历 ===\n";
    int n;
    vector<Edge> edges;
    if (!readGraph(in, out, n, edges))
    {
        out << "本题结束。\n";
        return;
    }
    int start = readStart(in, out, n, "遍历起点");
    if (start < 0)
    {
        out << "本题结束。\n";
        return;
    }

    vector<vector<int>> mat = buildMatrix(n, edges);
    vector<bool> vis(n, false);
    vector<int> order;

    vis[start] = true;
    dfsMatrix(start, mat, vis, order);
    for (int i = 0; i < n; ++i)          // 非连通图：继续访问其余未访问顶点
    {
        if (!vis[i])
        {
            vis[i] = true;
            dfsMatrix(i, mat, vis, order);
        }
    }

    out << "结果（DFS 遍历序列）：";
    printSequence(order, out);
}

// 第 2 题：邻接矩阵的广度优先搜索遍历（时间 O(n^2)，空间 O(n)）
void matrixBFS(istream &in, ostream &out)
{
    out << "\n=== 第 2 题：邻接矩阵的广度优先搜索遍历 ===\n";
    int n;
    vector<Edge> edges;
    if (!readGraph(in, out, n, edges))
    {
        out << "本题结束。\n";
        return;
    }
    int start = readStart(in, out, n, "遍历起点");
    if (start < 0)
    {
        out << "本题结束。\n";
        return;
    }

    vector<vector<int>> mat = buildMatrix(n, edges);
    vector<bool> vis(n, false);
    vector<int> order;

    auto bfsFrom = [&](int s)
    {
        queue<int> q;
        vis[s] = true;
        q.push(s);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            order.push_back(u + 1);
            for (int v = 0; v < n; ++v)
            {
                if (mat[u][v] && !vis[v])
                {
                    vis[v] = true;       // 入队时立即标记，防止同一顶点重复入队
                    q.push(v);
                }
            }
        }
    };

    bfsFrom(start);
    for (int i = 0; i < n; ++i)          // 非连通图：对其余分量继续 BFS
    {
        if (!vis[i])
            bfsFrom(i);
    }

    out << "结果（BFS 遍历序列）：";
    printSequence(order, out);
}

// 第 3 题：无向连通图的深度优先搜索生成树（时间 O(n^2)，空间 O(n)）
void spanningTree(istream &in, ostream &out)
{
    out << "\n=== 第 3 题：深度优先搜索生成树（邻接矩阵） ===\n";
    int n;
    vector<Edge> edges;
    if (!readGraph(in, out, n, edges))
    {
        out << "本题结束。\n";
        return;
    }
    int start = readStart(in, out, n, "遍历起点");
    if (start < 0)
    {
        out << "本题结束。\n";
        return;
    }

    vector<vector<int>> mat = buildMatrix(n, edges);
    vector<bool> vis(n, false);
    vector<pair<int, int>> treeEdges;

    vis[start] = true;
    dfsTree(start, mat, vis, treeEdges);
    for (int i = 0; i < n; ++i)          // 非连通图：各分量各得一棵生成树
    {
        if (!vis[i])
        {
            vis[i] = true;
            dfsTree(i, mat, vis, treeEdges);
        }
    }

    out << "结果（生成树共 " << (int)treeEdges.size() << " 条边，每行一条）：\n";
    if (treeEdges.empty())
        out << "（无）\n";
    for (const auto &e : treeEdges)
        out << "(" << e.first << "," << e.second << ")\n";
}

// 第 4 题：邻接表的深度优先搜索遍历（时间 O(n+m)，空间 O(n+m)）
void listDFS(istream &in, ostream &out)
{
    out << "\n=== 第 4 题：邻接表的深度优先搜索遍历（尾插法建表） ===\n";
    int n;
    vector<Edge> edges;
    if (!readGraph(in, out, n, edges))
    {
        out << "本题结束。\n";
        return;
    }
    int start = readStart(in, out, n, "遍历起点");
    if (start < 0)
    {
        out << "本题结束。\n";
        return;
    }

    vector<vector<int>> adj = buildList(n, edges);
    vector<bool> vis(n, false);
    vector<int> order;

    vis[start] = true;
    dfsList(start, adj, vis, order);
    for (int i = 0; i < n; ++i)          // 非连通图：继续访问其余未访问顶点
    {
        if (!vis[i])
        {
            vis[i] = true;
            dfsList(i, adj, vis, order);
        }
    }

    out << "结果（DFS 遍历序列）：";
    printSequence(order, out);
}

// 第 5 题：邻接表的广度优先搜索遍历（时间 O(n+m)，空间 O(n+m)）
void listBFS(istream &in, ostream &out)
{
    out << "\n=== 第 5 题：邻接表的广度优先搜索遍历（尾插法建表） ===\n";
    int n;
    vector<Edge> edges;
    if (!readGraph(in, out, n, edges))
    {
        out << "本题结束。\n";
        return;
    }
    int start = readStart(in, out, n, "遍历起点");
    if (start < 0)
    {
        out << "本题结束。\n";
        return;
    }

    vector<vector<int>> adj = buildList(n, edges);
    vector<bool> vis(n, false);
    vector<int> order;

    auto bfsFrom = [&](int s)
    {
        queue<int> q;
        vis[s] = true;
        q.push(s);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            order.push_back(u + 1);
            for (int v : adj[u])
            {
                if (!vis[v])
                {
                    vis[v] = true;       // 入队时立即标记
                    q.push(v);
                }
            }
        }
    };

    bfsFrom(start);
    for (int i = 0; i < n; ++i)
    {
        if (!vis[i])
            bfsFrom(i);
    }

    out << "结果（BFS 遍历序列）：";
    printSequence(order, out);
}

// 第 6 题：邻接表判断两个顶点是否连通（从 s 出发 DFS，看能否到达 t）
void isConnected(istream &in, ostream &out)
{
    out << "\n=== 第 6 题：判断无向图中两个顶点是否连通 ===\n";
    int n;
    vector<Edge> edges;
    if (!readGraph(in, out, n, edges))
    {
        out << "本题结束。\n";
        return;
    }

    out << "请输入待判断的两个顶点 s 和 t（1~" << n << "）：";
    int s, t;
    if (!readInt(in, out, s))
    {
        out << "本题结束。\n";
        return;
    }
    out << ' ';
    if (!readInt(in, out, t))
    {
        out << "本题结束。\n";
        return;
    }
    out << '\n';
    if (s < 1 || s > n || t < 1 || t > n)
    {
        out << "[错误] 待判断的顶点越界（应在 1~" << n << " 之间）。\n本题结束。\n";
        return;
    }
    --s;
    --t;
    if (s == t)
    {
        out << "结果：connected（两个顶点相同，自然连通）\n";
        return;
    }

    vector<vector<int>> adj = buildList(n, edges);
    vector<bool> vis(n, false);
    vector<int> order;
    vis[s] = true;
    dfsList(s, adj, vis, order);

    bool ok = find(order.begin(), order.end(), t + 1) != order.end();
    out << "从顶点 " << s + 1 << " 出发可到达的顶点：";
    printSequence(order, out);
    out << "结果：" << (ok ? "connected" : "disconnected") << "\n";
}

/* ==================== 演示数据与主程序 ==================== */

// 健壮性测试：用非法或边界数据调用上面的题目函数，检查提示信息
void robustnessTest()
{
    cout << "\n********** 健壮性测试（非法输入与边界情况） **********\n";

    cout << "\n[情形 1] 顶点数输入非数字：\n";
    {
        istringstream in("abc 3\n1 2 3\n1 2\n1 3\n2 3\n1");
        matrixDFS(in, cout);
    }

    cout << "\n[情形 2] 顶点数为负数：\n";
    {
        istringstream in("-5 3\n1 2\n1 2\n2 1\n1");
        matrixDFS(in, cout);
    }

    cout << "\n[情形 3] 边表含越界端点、重复边、自环：\n";
    {
        istringstream in("5 7\n1 2 3 4 5\n1 2\n2 3\n3 4\n4 5\n2 9\n1 2\n3 3\n1");
        matrixDFS(in, cout);
    }

    cout << "\n[情形 4] 遍历起点越界：\n";
    {
        istringstream in("5 4\n1 2 3 4 5\n1 2\n2 3\n3 4\n4 5\n9");
        matrixDFS(in, cout);
    }

    cout << "\n[情形 5] 边数 m=0（孤立顶点）：\n";
    {
        istringstream in1("1 0\n1\n1");
        matrixDFS(in1, cout);
        istringstream in2("1 0\n1\n1");
        spanningTree(in2, cout);
    }

    cout << "\n[情形 6] 待判断的两个顶点相同：\n";
    {
        istringstream in("5 4\n1 2 3 4 5\n1 2\n2 3\n3 4\n4 5\n3 3");
        isConnected(in, cout);
    }

    cout << "\n[情形 7] 待判断的顶点越界：\n";
    {
        istringstream in("5 4\n1 2 3 4 5\n1 2\n2 3\n3 4\n4 5\n3 9");
        isConnected(in, cout);
    }
}

// 运行演示：所有测试数据都在这里给定，程序自动依次执行
void runDemo()
{
    // 图6.17(a)：8 个顶点、9 条边，起点 1
    const string data1 = R"(8 9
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

    // 第 6 题第一组：同一张图，查询顶点 1 和 8
    const string data1q = R"(8 9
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
    const string data2q = R"(8 8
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

    cout << "********** 数据结构大作业  AI 编程版 运行演示 **********\n";

    {
        istringstream in(data1);
        matrixDFS(in, cout);
    }
    {
        istringstream in(data1);
        matrixBFS(in, cout);
    }
    {
        istringstream in(data1);
        spanningTree(in, cout);
    }
    {
        istringstream in(data1);
        listDFS(in, cout);
    }
    {
        istringstream in(data1);
        listBFS(in, cout);
    }
    {
        istringstream in(data1q);
        isConnected(in, cout);
    }
    {
        istringstream in(data2q);
        isConnected(in, cout);
    }

    robustnessTest();
}

int main()
{
    runDemo();
    return 0;
}
