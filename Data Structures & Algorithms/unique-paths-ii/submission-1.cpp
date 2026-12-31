class Solution {
    vector<vector<int>> cache;
public:
    int bfs(vector<vector<int>>& grid, int i, int j){
        if(i == grid.size()-1 && j == grid[0].size()-1){ 
            if(grid[i][j] == 1) return -1;    
            return 1;
        }
        if(cache[i][j] != 0) return cache[i][j];
        if(grid[i][j] == 1){
            cache[i][j] = -1;
            return -1;
        }
        int right = -1, left = -1;
        if(j < grid[0].size() - 1) right = bfs(grid,i,j+1);
        if(i < grid.size() -1 ) left = bfs(grid,i+1,j);
        if (right == -1 and left ==-1) {
            cache[i][j] = -1;
            return -1;
        }
        if (right == -1) {
            cache[i][j] = left;
            return left;
        }
        if (left == -1){ 
            cache[i][j] = right;
            return right;
        }
        cache[i][j] = right + left;
        return right + left;
    }

    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        cache.resize(obstacleGrid.size(), vector<int>(obstacleGrid[0].size(), 0));
        int val = bfs(obstacleGrid,0,0);
        if (val == -1) return 0;
        return val;
    }
};
/*

    [0,0,0]
    [0,0,0]
    [0,1,0]

*/
