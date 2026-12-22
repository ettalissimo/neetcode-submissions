class Solution {
    struct PairHash {
        size_t operator()(const pair<int, int>& p) const {
            return hash<int>{}(p.first) ^ (hash<int>{}(p.second) << 1);
        }
    };
    unordered_set<pair<int,int>, PairHash> hash_set;
public:
    vector<pair<int,int>> neighbors(int i, int j){
        if(i-1<0) return {{i+1,j},{i,j-1},{i,j+1}};
        if(j-1<0) return {{i-1,j},{i+1,j},{i,j+1}};
        return {{i-1,j},{i+1,j},{i,j-1},{i,j+1}};
    }
    // to access PAIR: p.first, p.second;
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        hash_set.insert({sr,sc});
        int val = image[sr][sc];
        image[sr][sc] = color;
        vector<pair<int,int>> adj = neighbors(sr,sc);
        for(int i = 0; i < adj.size(); ++i){
            int index_r = adj[i].first, index_c = adj[i].second;
            if(index_r <image.size() and index_c <image[0].size() and image[index_r][index_c] == val and !hash_set.contains({index_r,index_c})){
                floodFill(image, index_r, index_c, color);
            }
        }
        return image;
    }
};