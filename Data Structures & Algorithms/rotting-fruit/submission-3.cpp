class Solution {
    struct PairHash{
        size_t operator()(const pair<int, int>& p) const {
            return hash<int>{}(p.first) ^ (hash<int>{}(p.second) << 1);
        }
    };
    unordered_set<pair<int,int>, PairHash> hash_set;
    bool is_landloced = false;
public:
    vector<pair<int,int>> neighbors(int i, int j){
        if(i-1<0 and j-1<0) return {{i+1,j},{i,j+1}};
        if(i-1<0) return {{i+1,j},{i,j-1},{i,j+1}};
        if(j-1<0) return {{i-1,j},{i+1,j},{i,j+1}};
        return {{i-1,j},{i+1,j},{i,j-1},{i,j+1}};
    }
    int bfs(vector<vector<int>>& grid, vector<pair<int,int>> level, int lev){
        if(level.empty()) return lev;
        vector<pair<int,int>> next_level;
        for(const auto& p_cur : level){
            vector<pair<int,int>> Nei = neighbors(p_cur.first, p_cur.second);
            int c = 0;
            // check if all neighbors are 0;
            for(const auto& p : Nei){
                if( p.first < grid.size() and p.second < grid[0].size() ){
                    if(grid[p.first][p.second] == 0) c++; 
                    if(grid[p.first][p.second] == 1){
                        grid[p.first][p.second] = 2;
                        next_level.push_back(p);
                        cout << "reached here"<<"\n";
                    }
                }
            }
            if (c == 8)  is_landloced = true;
        } 
        return bfs(grid, next_level, lev+1);
    }
    int orangesRotting(vector<vector<int>>& grid) {
        // if no 2 or all neighbors of 2 are 0 or all neighbors of 1 are 0 -> -1
        // search for all the rotten piece 
        // contaminate their neibors -> enter to hash_set (bfs on each one )
        // repeat until no piece equals 1  -> return level vel
        vector<pair<int,int>> level;
        int n = grid.size(), row = grid[0].size();
        vector<int> val;
        int test;
        int only_i = true;
        for (int i = 0 ; i < n ; ++i){
            for (int j = 0; j < row; ++j){
                if(grid[i][j] == 2){
                    pair<int,int> p(i,j);
                    level.push_back(p);
                    // int bfs_val = bfs(grid, level, 0) - 1;
                    // val.push_back(bfs_val);
                    only_i = false;
                }
                if(grid[i][j] == 1) only_i = false;
            }
        }
        
        int bfs_val = bfs(grid, level, 0) - 1;        

        if(only_i) return 0;
        // checks if there is still a 1
        for (int i = 0 ; i < n ; ++i){
            for (int j = 0; j < row; ++j){
                if(grid[i][j] == 1){
                    return -1;
                }
            }
        }
        if (is_landloced) return -1;
        sort(val.begin(), val.end());
        for(int i = 0 ; i < val.size() ; ++i){
            cout << val[i]<< "\n";
        }
        return bfs_val;
    }

};
