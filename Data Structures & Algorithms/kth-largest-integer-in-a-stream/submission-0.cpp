class KthLargest {
private:
    int k_v;
    vector<int> nums_v;
public:
    KthLargest(int k, vector<int>& nums) {
        k_v = k;
        nums_v = nums;
        sort(nums_v.begin(),nums_v.end());
    }
    
    int add(int val) {
        int i = nums_v.size();
        cout << i << "\n";
        nums_v.push_back(val);
        for(int j=0; j<i; j++){
            cout << nums_v[j]<< "\n";
        }
        while(i > 0 and val < nums_v[i-1]){
            swap(nums_v[i],nums_v[i-1]);
            i--;
        }
        return nums_v[nums_v.size() - k_v];
    }
};
