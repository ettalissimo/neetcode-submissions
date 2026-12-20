class Solution {
public:
    vector<int> twoSum_1(vector<int>& nums, int target) {
        vector<int> res;
        int c = 0;
        for(int i=0; i<nums.size();++i){
            for(int j = i+1 ; j<nums.size();++j){
                if (nums[i]+nums[j] == target){
                    res.push_back(i); res.push_back(j);
                    break;
                    c++;
                } 
            }
            if(c != 0) break;
        }
        return res;
    }

    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int,int> hash_map;
        vector<int> res;
        for (int i =0; i<nums.size(); ++i){
            if(hash_map.contains(nums[i]) and nums[i]*2 == target){ 
                res.push_back(min(hash_map[nums[i]],i));
                res.push_back(max(hash_map[nums[i]],i));
                return res;                
            }
            hash_map.insert({nums[i],i});
        }
        for (auto& [k,v] : hash_map){
            int comp = target-k;
            if (hash_map.contains(comp)){
                res.push_back(min(hash_map[comp],v));
                res.push_back(max(hash_map[comp],v));
                break;
            }
        }
        return res;
    }

};
