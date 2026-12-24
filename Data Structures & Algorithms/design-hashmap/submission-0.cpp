class MyHashMap {
    vector<pair<int,int>> hash_map;
public:
    MyHashMap() {
        
    }
    
    void put(int key, int value) {
        // if key in hash_map -> update its value
        // if not create new pair(k,v) and push_back()
        for (pair<int,int>& p : hash_map){
            // if i dont do & then i create a copy pf pair so i dont update the real hash!!! 
            if (p.first == key){
                p.second = value;
                return;
            }
        }
        pair<int,int> p(key,value);
        hash_map.push_back(p);
        return;
    }
    
    int get(int key) {
        //  if key in hash_map -> return its value
        // else return -1;
        for (pair<int,int> p : hash_map){
            if (p.first == key){
                return p.second;
            }
        }
        return -1;
    }
    
    void remove(int key) {
        //  if key in hash_map -> erase the pair(k,v)
        int c = -1;
        for (int i = 0; i < hash_map.size(); ++i){
            if (hash_map[i].first == key){
                c = i;
                break;
            }
        }
        if(c > -1) hash_map.erase(hash_map.begin()+c);
        return;
    }
};

/**
 * Your MyHashMap object will be instantiated and called as such:
 * MyHashMap* obj = new MyHashMap();
 * obj->put(key,value);
 * int param_2 = obj->get(key);
 * obj->remove(key);
 */