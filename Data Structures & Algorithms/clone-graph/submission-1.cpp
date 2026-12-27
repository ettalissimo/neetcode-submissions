/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
    unordered_set<int> hash_set_in, hash_set_out;
    // vector<vector<Node*>> inter;
    unordered_map<int,vector<Node*>> inter;
    unordered_map<int,Node*> hash_map;
public:
    void represent(Node* node) {
        hash_set_in.insert(node->val);
        inter.insert({node->val, node->neighbors});
        for(Node* cur : node->neighbors){
            if(!hash_set_in.contains(cur->val)){
                represent(cur);
            }
        }
        return;
    }
    Node* cloneGraph(Node* node) {
        if (!node) return node;
        represent(node);
        deque<Node*> q;
        Node* root = new Node(node->val);
        Node* new_node = root;
        hash_set_out.insert(node->val);
        q.push_back(new_node);
        hash_map.insert({new_node->val,new_node});
        while(!q.empty()){
            new_node = q.back();
            cout << new_node->val << "\n";
            q.pop_back();
            for(Node* n : inter[new_node->val]){
                if (!hash_set_out.contains(n->val)){
                    hash_set_out.insert(n->val);
                    Node* cur = new Node(n->val);
                    new_node->neighbors.push_back(cur);
                    hash_map.insert({cur->val,cur});
                    q.push_back(cur);
                    continue;
                }
                new_node->neighbors.push_back(hash_map[n->val]);
            }
            
        }
        return root;
    }
};
