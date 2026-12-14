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
    bool allNull(const std::deque<TreeNode*>& d) {
        return std::all_of(d.begin(), d.end(),
            [](auto* p) { return p == nullptr; });
    }
    vector<vector<int>> levelOrder(TreeNode* root) {
        deque<TreeNode*> m_deque;
        vector<int> ans;
        vector<vector<int>> res;
        if(!root){return res;}
        TreeNode* cur = root;
        m_deque.push_front(cur);
        int i = 0, n = 1, d = 0;
        while(!m_deque.empty()){
            ans.clear();
            i = 0;
            while (i < n and !m_deque.empty()){
                cur = m_deque.back();
                if (cur){
                    ans.push_back(cur->val);
                    if(cur->left){
                        m_deque.push_front(cur->left);
                    }
                    if(cur->right){
                        m_deque.push_front(cur->right);
                    }
                }
                m_deque.pop_back();
                i++;
            }
            n=m_deque.size();
            if (!ans.empty()){ res.push_back(ans); }
            
            // for(int j = 0; j < res.size(); j++){cout << res[j][0] << "\n";}
        }

        return res;
        
    }
};
