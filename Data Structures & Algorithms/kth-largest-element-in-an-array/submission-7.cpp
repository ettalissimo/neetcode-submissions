class Solution {
public:
    // Solution Trivial
    int findKthLargest(vector<int>& nums, int k) {
        sort(nums.begin(),nums.end());
        return nums[nums.size() - k];
    }

    int findKthLargest_2(vector<int>& nums, int k) {
        // max heap
        if(nums.size() == 1) return nums.back();
        for(int i = nums.size()-1; i >= 0; i--){
            int j = i;
            while(nums[j] > nums[j/2]){
                swap(nums[j],nums[j/2]);
                j = i/2;
            }
        }
        if (k == 1) return nums[0];
        if (nums.size() == 2 and k == 2) return min(nums[0], nums[1]); 
        if (nums.size() == 3){
            if (k ==2) return max(nums[2], nums[1]);
            if (k ==3) return min(nums[2], nums[1]);
        }
        while(k > 0){ 
            swap(nums[0],nums[nums.size()-1]);
            nums.pop_back();
            int i = 0;
            while(2*i+1 <= nums.size()-1 and (nums[i]<nums[2*i] or nums[i]<nums[2*i+1])){
                //
                if (nums[2*i] > nums[2*i+1]){
                    swap(nums[i],nums[2*i]);
                    i = 2*i;
                } else if (nums[i]<=nums[2*i+1]){
                    swap(nums[i],nums[2*i+1]);
                    i = 2*i + 1;
                }
            }
            k--;
        }
        return nums[0];
        // return findKthLargest(nums,k-1);
    }
};
