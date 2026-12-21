class LRUCache {
    unordered_map<int,int> cache;
    unordered_map<int,int> hot;
    int last_k = 0, last_v = 0;
    int imp_capacity;

public:
    LRUCache(int capacity) {
        imp_capacity = capacity;
    }
    
    int get(int key) {
        if(!cache.contains(key)) return -1;
        if(!hot.empty() and last_k != key) hot[key] = last_v + 1;
        if(hot.empty() and last_k != key) hot[key] = 0;
        last_k = key;
        last_v = hot[key];
        return cache[key];
    }

    int get_least_hot(unordered_map<int,int>& hot){
        int least_hot = 0;
        int min_v = pow(10,5);
        for(auto& [k,v] : hot){
            if(min_v > v){
                least_hot = k;
                min_v = v;
            }
        }
        return least_hot;
    }
    
    void put(int key, int value) {
        if(cache.contains(key)){   //true
            cache[key]=value;

            if(!hot.empty() and last_k != key) hot[key] = last_v + 1;
            if(hot.empty() and last_k != key) hot[key] = 0;
            last_k = key;
            last_v = hot[key];

            // hot[key]++;
            return;
        }
        if(cache.size() < imp_capacity){
            cache.insert({key, value});

            if(!hot.empty() and last_k != key) hot[key] = last_v + 1;
            if(hot.empty() and last_k != key) hot[key] = 0;
            last_k = key;
            last_v = hot[key];

            return;
        }
        //c [1:10 2:20 ]
        //h [1:2 2:1 ]
        if(cache.size() >= imp_capacity){
            cout << "cache: " << cache.size() << " hot: " << hot.size() << "\n";
            int least_hot = get_least_hot(hot);
            if(least_hot == -1) return ;

            cout << least_hot << "\n";
            cache.erase(least_hot);
            hot.erase(least_hot);

            if(!hot.empty() and last_k != key) hot[key] = last_v + 1;
            if(hot.empty() and last_k != key) hot[key] = 0;
            last_k = key;
            last_v = hot[key];

            cache.insert({key, value});
            return;
        }
    }
};
