#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right)
        : val(x), left(left), right(right) {}
};

TreeNode* build(string& s, int& idx) {
    if (idx >= (int)s.size()) return nullptr;

    char ch = s[idx++];
    if (ch == '#') return nullptr;

    TreeNode* root = new TreeNode(ch);
    root->left = build(s, idx);
    root->right = build(s, idx);
    return root;
}

class Solution {
public:
    int ans = 0;

    int getDepth(TreeNode* root) {
        if (root==0) return ans;
        getDepth(root->left);
        ans++;
        getDepth(root->right);
        return ans;
    }

    vector<int> inorderTraversal(TreeNode* root) {
        ans = getDepth(root);
        return {};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    while (cin >> s) {
        int idx = 0;
        TreeNode* root = build(s, idx);

        Solution sol;
        sol.inorderTraversal(root);

        cout << sol.ans << '\n';
    }

    return 0;
}