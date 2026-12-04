/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    unordered_map<int, int> mp;
    int preIndex = 0;

    TreeNode* solve(vector<int>& preorder, int left, int right) {
        if(left>right) {
            return nullptr;
        }

        int rootVal= preorder[preIndex++];
        TreeNode* root=new TreeNode(rootVal);

        int mid= mp[rootVal];

        root->left = solve(preorder, left, mid - 1);
        root->right = solve(preorder, mid + 1, right);

        return root;
    }

    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        int n= inorder.size();

        for(int i= 0; i<n; i++) 
            mp[inorder[i]]= i;

        preIndex= 0;

        return solve(preorder, 0, n - 1);
    }
};
 