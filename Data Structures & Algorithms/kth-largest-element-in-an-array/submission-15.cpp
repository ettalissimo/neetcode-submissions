class Solution {
public:
    // Solution Trivial
    /*
    
            if(2*i-1 < n && nums[i-1] < nums[2*i-1]){
                swap(nums[i-1],nums[2*i-1]);
                int k = 2*i-1;
                if(2*k <= n) have_children(nums,2*k);
            }
            if(2*i < n && nums[i-1] < nums[2*i ]){
                swap(nums[i-1],nums[2*i]);
                int k = 2*i;
                if(2*k+1 <= n) have_children(nums,2*k+1);
            }
    
    */
    int findKthLargest_1(vector<int>& nums, int k) {
        sort(nums.begin(),nums.end());
        return nums[nums.size() - k];
    }

    void have_children(vector<int>& nums,int i){
            int n = nums.size();
            int new_father = i;
            if(2*i-1 < n && nums[i-1] < nums[2*i-1]) new_father = 2*i;
            if(2*i < n && nums[new_father-1] < nums[2*i]) new_father = 2*i + 1;
            if (new_father != i){
                swap(nums[i-1],nums[new_father-1]);
                have_children(nums,new_father);
            }

    }
    // This solution works but it does not pass all the tests -> not efficient
    int findKthLargest_not_efficient(vector<int>& nums, int k) {
        for(int i = nums.size()/2; i > 0; i--){
            have_children(nums, i);
        }
        if(k == 1) return nums[0];
        swap(nums[0],nums[nums.size()-1]);
        nums.pop_back();
        return findKthLargest(nums,k-1);
    }

    int helper(vector<int>& nums, int k, int start, int end){
        int pivot = nums[end-1], n = nums.size(), ptr = start;
        int index_k = n - k;
        for(int i = start; i < end; ++i){
            if(nums[i] < pivot){
                swap(nums[i],nums[ptr]);
                ptr++;
            }
        }
        swap(nums[ptr],nums[end-1]);
        if(index_k > ptr) {return helper(nums, k, ptr+1, end);}
        else if(index_k < ptr) {return helper(nums, k , start, ptr);}
        else {return pivot;}
    }
    int findKthLargest_Quick_Select(vector<int>& nums, int k) {
        return helper(nums,k,0,nums.size());
    }

    int findKthLargest(vector<int>& nums, int k){
        priority_queue<int, vector<int>, greater<int>> min_Heap;
        for(int i = 0; i< nums.size(); ++i){
            min_Heap.push(nums[i]);
            if(min_Heap.size() > k){
                min_Heap.pop(); 
            }
        }
        return min_Heap.top();
    }

};

