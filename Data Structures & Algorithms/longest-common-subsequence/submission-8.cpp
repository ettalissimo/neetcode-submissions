class Solution {
    vector<vector<int>> cache;
public:
/* 
    int helper(string text1, string text2) {
        unordered_map<char,int> alphabet;
        unordered_map<char,vector<int>> addr;
        string res;
        int th = 0;
        int n1 = text1.size(), n2 = text2.size();
        // if (n1 < n2) {swap(text1,text2);swap(n1,n2);}
        for(int i = n2 - 1; i >= 0; --i){
            char x = text2[i];
            alphabet[x]++; 
            addr[x].push_back(i);
        }
        int val = 0;
        for(int i = 0; i < n1; ++i){
            char y = text1[i];
            if( !alphabet.contains(y) ) continue;
            if( addr[y].back() < th ) {
                helper(text1.substr(i), text2.substr(addr[y].back()));
                continue;
            }
            th = addr[y].back();
            alphabet[y]--;
            addr[y].pop_back();
            if(addr[y].empty()) addr.erase(y);
            if(alphabet[y] == 0) alphabet.erase(y);
            res.push_back(y);
            
        }
        cout << res << "\n";
        
        ans.push_back(res.size());
        return res.size();
    }
    int longestCommonSubsequence(string text1, string text2) {
        helper(text1,text2);
        helper(text2,text1);
        sort(ans.begin(),ans.end());
        return ans.back();
    }
    int helper(string text1, string text2, int i) {
        if(cache[i] != -1) return cache[i];
        char y = text1[i];
        int val1 = 0, val2 = 0, k = 0;
        for(int j = 0; j <  text2.size(); ++j){
            if(y != text2[j]) {
                if (i == text1.size() - 1) {cache[i] = 0; return 0;}
                continue;
            }
            if(i == text1.size() - 1){
                cache[i] = 1; return 1;
            }
            k = j;
            break;
        }
        if(k == text2.size() - 1) {
            if (y != text2[k])  helper(text1 , text2 , i+1); 
            val1 = 1; 
        } 
        if(k < text2.size() - 1) {
            val1 = 1 + helper(text1 , text2.substr(k+1) , i+1); 
        }  
        val2 = helper(text1 , text2 , i+1);    
         
        //cout << y << "\n";
        cache[i] = max(val1, val2); 
        return max(val1, val2);
    }

    int longestCommonSubsequence(string text1, string text2) {    
        int maxi = 0;
        cache.assign(text1.size(),-1);
        for(int i = 0; i < text1.size(); ++i){
            if(cache[i] != -1) continue;
            int val = helper(text1, text2, i);
            if (val > maxi) maxi = val;
        }
        return maxi;
    }

    */

    int helper(string text1, string text2, int i, int k) {
        if(i > text1.size() - 1) return 0;
        if (cache[i][k] != -1) return cache[i][k];
        int val1 = 0, val2 = 0, j = 0;
        char y = text1[i];
        
        while(j < text2.size()){
            if(y != text2[j] and j == text2.size() - 1) {
                val1 = 0;
                break;
            }
            if(y != text2[j]) {j++;continue;}
            break; 
        }
        
        if(y == text2[j] and j == text2.size() - 1) {
            val1 = 1;
        }
        
        if(j < text2.size() - 1) val1 = 1 + helper(text1, text2.substr(j+1), i+1,  k + j + 1);
        val2 = helper(text1,text2,i+1,k);
        int max_val = max(val1,val2);
        cache[i][k] = max_val;
        return max_val;
    }

    int longestCommonSubsequence(string text1, string text2) {
        cache.assign(text1.size(),vector<int>(text2.size(),-1));
        return helper(text1, text2, 0,0);
    }
};

