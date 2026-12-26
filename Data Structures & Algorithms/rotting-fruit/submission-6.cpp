class Solution {
    int contaminated = 0;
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
            for(const auto& p : Nei){
                if( p.first < grid.size() and p.second < grid[0].size() ){
                    if(grid[p.first][p.second] == 1){
                        contaminated++;
                        grid[p.first][p.second] = 2;
                        next_level.push_back(p);
                    }
                }
            }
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
        int count_1 = 0;
        int only_0 = true;
        for (int i = 0 ; i < n ; ++i){
            for (int j = 0; j < row; ++j){
                if(grid[i][j] == 2){
                    pair<int,int> p(i,j);
                    level.push_back(p);;
                    only_0 = false;
                }
                if(grid[i][j] == 1) {
                    only_0 = false;
                    count_1++;
                }
            }
        }
        int bfs_val = bfs(grid, level, 0) - 1;        
        if(only_0) return 0;
        if(contaminated < count_1) return -1;
        // checks if there is still a 1

        return bfs_val;
    }

};
