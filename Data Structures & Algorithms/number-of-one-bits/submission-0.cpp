class Solution {
public:
    int hammingWeight(uint32_t n) {
        bitset<32> bits(n);
        string s = bits.to_string();
        int sum = 0;
        for(char c : s){
            int r = c -'0';
            sum += r;
        }
        return sum;
    }
};
