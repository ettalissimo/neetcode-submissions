class Solution {
    struct PairHash {
        size_t operator()(const pair<int, int>& p) const {
            return hash<int>{}(p.first) ^ (hash<int>{}(p.second) << 1);
        }
    };
    unordered_set<pair<int,int>, PairHash> hash_set;
    deque<pair<int,int>> q;
    vector<vector<pair<int,int>>> Levels;


public:

    vector<pair<int,int>> neighbors(int i, int j){
        if(i-1<0 and j-1<0) return {{i+1,j},{i,j+1},{i+1,j+1}};
        if(i-1<0) return {{i+1,j},{i,j-1},{i,j+1},{i+1,j+1},{i+1,j-1}};
        if(j-1<0) return {{i-1,j},{i+1,j},{i,j+1},{i-1,j+1},{i+1,j+1}};
        return {{i-1,j},{i+1,j},{i,j-1},{i,j+1},{i+1,j+1},{i+1,j-1},{i-1,j-1},{i-1,j+1}};
    }

    // Do a bfs 

    int bfs(vector<vector<int>>& grid, vector<pair<int,int>>& level, int lev) {
        if(level.empty()) return -1; // last case
        vector<pair<int,int>> next_level;
        pair<int,int> last_element(grid.size()-1,grid.size()-1);


        // pair<int,int> p_cur = q.back();
        // q.pop_back();
        // levels
        for(const auto& p_cur : level){
            if(find(level.begin(),level.end(),last_element) != level.end()) return lev;
            vector<pair<int,int>> Nei = neighbors(p_cur.first, p_cur.second);
            for(const auto& p : Nei){
                if(p.first < grid.size() and p.second < grid[0].size() and  grid[p.first][p.second] == 0 and !hash_set.contains(p)){
                    // q.push_back(p);
                    hash_set.insert(p);
                    next_level.push_back(p);
                }
            }
        }
        return bfs(grid, next_level, lev+1);
    }

    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int len = 0, n = grid.size();
        if(grid[n-1][n-1] != 0 || grid[0][0] != 0) return -1; 
        pair<int,int> p(0,0);
        vector<pair<int,int>> level;
        level.push_back(p);
        return bfs(grid,level,1);
    }
};