class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> res = {{},{nums[0]}};
        for(int i=1; i<nums.size(); i++){
            int n_size = res.size(); 
            for ( int j = 0; j < n_size; j++){
                vector<int> new_list = res[j];
                new_list.push_back(nums[i]);
                res.push_back(new_list);
            }
        } 
        return res;
    }
};

// u divied the problem into 2 things the existing lists and the new ones the new ones are the existing + the new element that u add it grows exponontially 2^n