class Solution {
private:
    struct PairHash {
        size_t operator()(const pair<int, int>& p) const {
            return hash<int>{}(p.first) ^ (hash<int>{}(p.second) << 1);
        }
    };
    unordered_set<pair<int,int>, PairHash> hash_set;
    int con = 0;

public:
    vector<pair<int,int>> neighbors(int i, int j){
        if(i-1<0 and j-1<0) return {{i+1,j},{i,j+1}};
        if(i-1<0) return {{i+1,j},{i,j-1},{i,j+1}};
        if(j-1<0) return {{i-1,j},{i+1,j},{i,j+1}};
        return {{i-1,j},{i+1,j},{i,j-1},{i,j+1}};
    }

    int helper(vector<vector<int>>& grid, int i, int j){
        int area = 1;
        hash_set.insert({i,j});
        vector<pair<int,int>> adj = neighbors(i,j);
        for(int k = 0; k < adj.size(); k++){
            int index_r = adj[k].first, index_c = adj[k].second;
            if(index_r < grid.size() and 
               index_c < grid[0].size() and 
               !hash_set.contains({index_r,index_c}) and 
               grid[index_r][index_c] == 1){

               int c = helper(grid, index_r, index_c);
               area += c;

            }
        }
        return area;
    }

    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int i = 0, j = 0, max_area = 0;
        while(i < grid.size() and j < grid[0].size()) {
            if (grid[i][j] == 1 and !hash_set.contains({i,j})){
                int val_area = helper(grid, i, j);
                // if (val == 1) con++;
                if (val_area > max_area) max_area = val_area;
                //cout <<"for : "<<i <<" "<<j<<" val is " << val <<"\n";
            }
            //move to next point
            if (j == grid[0].size()-1) { i++; j=0; continue;}
            j++;
        }
        return max_area;
    }
};
