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
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root){ return false;}
        deque<int> stack_ans;
        deque<TreeNode*> stack_p;
        stack_p.push_back(root);
        stack_ans.push_back(root->val);
        while(!stack_p.empty()){
            TreeNode* cur = stack_p.back();
            int val_top = stack_ans.back();
            stack_p.pop_back();
            stack_ans.pop_back();
            if (!cur->left and !cur->right){
                if(val_top == targetSum){
                    return true;
                }
            }
            if(cur->left and cur->right){
                stack_p.push_back(cur->right);
                stack_p.push_back(cur->left);
                stack_ans.push_back(cur->right->val + val_top);
                stack_ans.push_back(cur->left->val + val_top);

                continue;
            } 
            if (cur->left){
                stack_p.push_back(cur->left);
                stack_ans.push_back(cur->left->val + val_top);

            }
            if (cur->right){
                stack_p.push_back(cur->right);
                stack_ans.push_back(cur->right->val + val_top);
            }
        }
        return false;
    }
};