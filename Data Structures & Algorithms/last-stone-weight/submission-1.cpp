class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        sort(stones.begin(),stones.end());
        int n = stones.size() - 1, val;
        while (n > 0){
            if(stones[n] > stones[n-1]){
                val = stones[n] - stones[n-1];
                stones.pop_back();
                stones[n-1] = val;
                int i = n-1;
                while ( i > 0 and val < stones[i-1]){
                    swap(stones[i],stones[i-1]); i--;
                }
            }
            if (stones[n] == stones[n-1]){
                stones.pop_back();
                stones.pop_back();
                n--;
            }
            n--;
        }
        if (stones.empty()) return 0;
        return stones.back();
    }
};
