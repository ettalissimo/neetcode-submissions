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

    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        TreeNode* root = new TreeNode(preorder[0]);
        int index = 0;
        while ( inorder[index] != preorder[0]){
            index++;
        }

        vector<int> left_side(inorder.begin(), inorder.begin() + index);
        vector<int> pre_left(preorder.begin()+1,preorder.begin()+left_side.size()+1);
        vector<int> right_side(inorder.begin() + index + 1 , inorder.end());
        vector<int> pre_right(preorder.begin()+left_side.size()+1,preorder.end());
        
        if (!left_side.empty()){
            TreeNode *left = buildTree(pre_left, left_side);
            root->left = left;
        }

        if (!right_side.empty()){
            TreeNode *right = buildTree(pre_right, right_side);
            root->right = right;
        }
        
        
        
        return root;
    }
};
