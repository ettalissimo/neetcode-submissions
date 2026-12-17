class Solution {
public:
    
    vector<vector<int>> combinationSum(vector<int>& nums, int target) {
        vector<vector<int>> res={};
        int n = nums.size();
        deque<vector<int>> m_stack;
        sort(nums.begin(),nums.end());
        int min_e = nums[0];
        // for (int k = 0; k < n; k++ ) min_e = min(min_e, nums[k]);
        if(target < min_e) return res;
        if(target == min_e){
            vector<int> temp = {min_e};
            res.push_back(temp);
            return res;
        }
        for (int i = n - 1; i >= 0; --i){
            vector<int> temp;
            temp.push_back(nums[i]);
            sort(temp.begin(), temp.end());
            m_stack.push_back(temp);
        }
        while(!m_stack.empty()){
            vector<int> temp = m_stack.back();
            m_stack.pop_back();
            int val = accumulate(temp.begin(), temp.end(), 0), lower_bound;
            if (val == target) res.push_back(temp);
            if (target - val < temp.back()) continue;
            for (int j = 0; j < n; ++j){
                if(nums[j] == temp.back()) {lower_bound = j;break;} 
            }
            for (int i = n - 1; i >= lower_bound; --i){
                vector<int> temp_1 = temp;
                temp_1.push_back(nums[i]);
                // sort(temp_1.begin(), temp_1.end());
                // bool found = find(res.begin(), res.end(), temp_1) != res.end() ;
                // if(!found) 
                m_stack.push_back(temp_1);
            }
        }
        return res;
    }
};
