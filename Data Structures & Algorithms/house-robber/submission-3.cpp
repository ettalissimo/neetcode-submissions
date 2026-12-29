class Solution {
public:
    int returnIndex(const vector<int>& nums, int x,vector<bool>& visited ){
        int s = 0;
        for(int j = 0 ; j < nums.size() ; j++){
            if(nums[j] == x ){
                if(visited[j] == true){
                    s = j;
                    visited[j] = false;
                    return s;
                }
            }
        }
        return -1;
    }

    int treat(int x, const vector<int>& dict, const vector<int>& nums,int ind){
            int n = nums.size();
            vector<bool> visited_1(n,true);
            if(x == 0){
                visited_1[ind] = false;
            }
            vector<bool> av_1(n,true);
            int val_1 = 0;
            if(ind > 0 ) av_1[ind-1] = false;
            if(ind < n-1) av_1[ind+1] = false;
            val_1 += nums[x];
            for(int j = x+1 ; j < n ; j++){
                int index = returnIndex(dict,nums[j],visited_1);
                cout << "x: "<< x <<"\n";
                cout << index<< "\n";
                if(!av_1[index]) continue;
                if(index > 0 ) av_1[index-1] = false;
                if(index < n) av_1[index+1] = false;

                val_1 += nums[j];
            }
            return val_1;
    }
    int rob(vector<int>& nums) {
        int n = nums.size();
        if(n == 1) return nums[0]; 
        if(n == 2) return max(nums[0],nums[1]);
        vector<int> dict = nums;
        int val = 0, val_1 = 0;
        vector<bool> av(n,true);
        vector<bool> visited(n,true);

        sort(nums.begin(),nums.end(),greater<int>());
        int s = returnIndex(dict,nums[0],visited);
        int ind = s;
        if(s > 0 and dict[s-1] == nums[1]) {
            ind = s-1;
        }
        if(s < n-1 and dict[s+1] == nums[1]) {
            ind = s+1;
        }        
        val = treat(0,dict,nums,s);
        val_1 = treat(1,dict,nums,ind);
        return max(val,val_1);
    }
};

/*

        val += nums[0];
        cout << val << "\n";
        for(int j = 1 ; j < n ; j++){
            int index = returnIndex(dict,nums[j],av);
            // cout << index << "\n";
            if(!av[index]) continue;
            if(index > 0 ) av[index-1] = false;
            if(index < n) av[index+1] = false;
            av[index] = false;
            val += nums[j];
            cout << val << "\n";              
        }

*/
