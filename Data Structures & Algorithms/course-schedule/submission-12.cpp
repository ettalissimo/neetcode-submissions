class Solution {
    unordered_set<int> hash_set;
    // Hash_set is a cache we insert in it all the elements that we visited and that we are sure that they dont lead to a cycle
public:
    bool dfs(int i, vector<vector<int>>& adj, unordered_set<int>& path){
        if(hash_set.contains(i)) return true;
        if(adj[i].empty()) {
            hash_set.insert(i);
            return true;
        }
        for(int e : adj[i]){
            if(path.contains(e)) return false;
            if(hash_set.contains(e)) continue;
            unordered_set<int> buref = path;
            buref.insert(e);
            bool val = dfs(e,adj,buref);
            if(!val) return false;
        }
        hash_set.insert(i);
        return true;
    }
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        hash_set.clear();
        vector<vector<int>> adj(numCourses);
        for(const auto& e: prerequisites){
            adj[e[0]].push_back(e[1]);
        }
        // Detecting the Cycle

        for(int i = 0; i<numCourses; ++i){
            if (hash_set.contains(i)) continue;

            unordered_set<int> path = {i};
            bool val = dfs(i,adj,path);
            if(!val) return false; 
        }
        // Should we do bfs or dfs ?
        // when to use recursive and when to use iterative dfs
        // what are the uses of bfs and dfs
        // how to combine either of them with other ideas -> for example the branching and tracking new branches?
        return true;
    }
};

/*

// Something Wrong Here!!!
    void findCycle(unordered_set<int>& cycle, vector<vector<int>>& adj, int i, int numCourses){
        if(i > numCourses) return;
        cout << i << "\n";
        if(adj[i].empty()){
            for(int e : cycle){
                cache.insert({e,true});
            }
            return;
        }
        for (int element : adj[i]){
            unordered_set<int> new_cycle = cycle;
            if(cache.contains(element)) return;
            if(new_cycle.contains(element)) {
                can = false;
                return;
            }
            new_cycle.insert(element);
            findCycle(new_cycle,adj,element,numCourses);
        }
    }
        // unordered_map<int,vector<int>> hash_map; 

        // cases where its false -> cycle.

        // Building the Map
        for (const auto& e : prerequisites){
            if(hash_map.contains(e[0])){
                hash_map[e[0]].push_back(e[1]);
                continue;
            }
            vector<int> tmp;
            tmp.push_back(e[1]);
            hash_map.insert({e[0],tmp});
        }

        // start from a node see his neighbors from each neighbor 
        for(int i = 0; i < numCourses; ++i){
            for(int x : hash_map[i]){
                if(x == i) return false;
            }
            if(hash_map.contains(i)){
                adj.push_back(hash_map[i]);
                continue;
            }
            vector<int> tmp;
            adj.push_back(tmp);
        }

                
        int k = 0;
        while(can and k < numCourses){
            unordered_set<int> cycle = {k};
            findCycle(cycle,adj,k,numCourses);
            k++;
        }



        ----------------------2 eme J----------------------


                for(int i = 0; i < numCourses; ++i){
            
            if(adj[i].empty()) continue;
            unordered_set<int> hash_set;
            deque<int> m_stack = {i};
            while(!m_stack.empty()){
                int cur = m_stack.back();

                if(hash_set.contains(cur)) return false;
                
                m_stack.pop_back();
                if(adj[cur].empty()) continue;
                hash_set.insert(cur);
                for (int e : adj[cur]){
                    m_stack.push_back(e);
                }
            }
        }


*/
