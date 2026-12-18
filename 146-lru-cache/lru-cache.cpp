class LRUCache {
    struct Node { int k, v; Node *prev, *next; };
    int cap;
    unordered_map<int, Node*> mp;
    Node *head, *tail;

    void remove(Node* n) { n->prev->next = n->next; n->next->prev = n->prev; }
    void addFront(Node* n) {
        n->next = head->next; n->prev = head;
        head->next->prev = n; head->next = n;
    }
public:
    LRUCache(int capacity) : cap(capacity) {
        head = new Node{0,0,nullptr,nullptr};
        tail = new Node{0,0,nullptr,nullptr};
        head->next = tail; tail->prev = head;
    }
    int get(int key) {
        if (!mp.count(key)) return -1;
        Node* n = mp[key];
        remove(n); addFront(n);
        return n->v;
    }
    void put(int key, int value) {
        if (mp.count(key)) {
            Node* n = mp[key];
            n->v = value;
            remove(n); addFront(n);
            return;
        }
        if ((int)mp.size() == cap) {
            Node* lru = tail->prev;
            remove(lru); mp.erase(lru->k); delete lru;
        }
        Node* n = new Node{key, value, nullptr, nullptr};
        mp[key] = n; addFront(n);
    }
};