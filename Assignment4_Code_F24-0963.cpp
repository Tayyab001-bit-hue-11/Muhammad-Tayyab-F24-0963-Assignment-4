// ============================================================================
//  University of Haripur | Department of Information Technology
//  Data Structures and Algorithms (Post-Midterm) - ASSIGNMENT 4
//  Project: University/City Information and Navigation System
//  Student Name : Muhammad Tayyab
//  Roll Number  : F24-0963  (BSDS - A)
//  Parameters   : RR = 63, T = 6, U = 3
//                 Hash table size m = 11 + (63 mod 5) = 14
//                 Hash function h(key) = (ASCII_sum(key) + 63) mod 14
//                 BST keys: key_i = (63 + 13 * i) mod 100  (i = 0..9)
//                 Graph Start = 63 mod 7 = 0
//                 Graph Destination = (63 + 3) mod 7 = 3
//  Allowed Headers Only: <iostream>, <string>, <ctime>
//  No STL containers or pre-built DSA algorithms are used.
// ============================================================================

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// --------------------------- Global Constants -------------------------------
const int RR = 63;
const int T_VAL = 6;
const int U_VAL = 3;
const int HASH_SIZE = 14;         // m = 11 + (63 % 5)
const int NUM_PLACES = 10;        // 10 unique Haripur locations
const int NUM_BST_KEYS = 10;      // i = 0..9
const int NUM_VERTICES = 7;       // vertices 0..6
const int START_VERTEX = 0;       // 63 % 7
const int DEST_VERTEX = 3;        // (63 + 3) % 7
const int NUM_COURSES = 6;        // Part 5 DAG vertices 0..5
const int INF_DIST = 1000000000;  // Sentinel infinity (in tenths of km)

// -------------------------- Helper Functions --------------------------------
void printCurrentDateTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    int day = ltm->tm_mday;
    int mon = 1 + ltm->tm_mon;
    int year = 1900 + ltm->tm_year;
    int hour = ltm->tm_hour;
    int min = ltm->tm_min;
    int sec = ltm->tm_sec;

    if (day < 10) cout << "0";
    cout << day << "-";
    if (mon < 10) cout << "0";
    cout << mon << "-" << year << " ";
    if (hour < 10) cout << "0";
    cout << hour << ":";
    if (min < 10) cout << "0";
    cout << min << ":";
    if (sec < 10) cout << "0";
    cout << sec;
}

void printBanner() {
    cout << "=================================================================\n";
    cout << "                DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                         ASSIGNMENT 4\n";
    cout << "   University/City Information and Navigation System (Haripur)\n";
    cout << "-----------------------------------------------------------------\n";
    cout << " Student Name : Muhammad Tayyab\n";
    cout << " Roll Number  : F24-0963\n";
    cout << " Date & Time  : ";
    printCurrentDateTime();
    cout << "\n";
    cout << " Parameters   : RR=63 | T=6 | U=3 | m=14 | Start=0 | Dest=3\n";
    cout << "=================================================================\n";
}

// Formats integer tenths of km (e.g., 57 -> "5.7 km") without <iomanip>
void printKm(int tenths) {
    int whole = tenths / 10;
    int frac = tenths % 10;
    if (frac < 0) frac = -frac;
    cout << whole << "." << frac << " km";
}

// Formats ratio numerator/denominator to 2 decimal places without <iomanip>
void printTwoDecimals(int num, int den) {
    int scaled = (num * 100 + den / 2) / den;
    int whole = scaled / 100;
    int frac = scaled % 100;
    cout << whole << ".";
    if (frac < 10) cout << "0";
    cout << frac;
}

string toLowerString(const string& s) {
    string res = s;
    for (int i = 0; i < (int)res.length(); i++) {
        if (res[i] >= 'A' && res[i] <= 'Z') {
            res[i] = static_cast<char>(res[i] + 32);
        }
    }
    return res;
}

int computeAsciiSum(const string& key) {
    int sum = 0;
    for (int i = 0; i < (int)key.length(); i++) {
        sum += static_cast<unsigned char>(key[i]);
    }
    return sum;
}

int hashFunction(const string& key) {
    return (computeAsciiSum(key) + RR) % HASH_SIZE;
}

// ============================================================================
// PART 1: HASH TABLES (SEPARATE CHAINING & LINEAR PROBING)
// ============================================================================
struct HashNode {
    string key;
    HashNode* next;
    HashNode(const string& k) : key(k), next(nullptr) {}
};

class ChainingHashTable {
private:
    HashNode* table[HASH_SIZE];
    int itemCount;
    int collisionKeys;

public:
    ChainingHashTable() : itemCount(0), collisionKeys(0) {
        for (int i = 0; i < HASH_SIZE; i++) table[i] = nullptr;
    }

    ~ChainingHashTable() { clear(); }

    void clear() {
        for (int i = 0; i < HASH_SIZE; i++) {
            HashNode* cur = table[i];
            while (cur != nullptr) {
                HashNode* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
            table[i] = nullptr;
        }
        itemCount = 0;
        collisionKeys = 0;
    }

    bool insert(const string& key, int& outIndex, bool& outCollided) {
        outIndex = hashFunction(key);
        outCollided = (table[outIndex] != nullptr);

        // Append at tail to preserve insertion order in chain
        HashNode* node = new HashNode(key);
        if (table[outIndex] == nullptr) {
            table[outIndex] = node;
        } else {
            HashNode* cur = table[outIndex];
            while (cur->next != nullptr) {
                if (cur->key == key) { delete node; return false; }
                cur = cur->next;
            }
            if (cur->key == key) { delete node; return false; }
            cur->next = node;
            collisionKeys++;
        }
        itemCount++;
        return true;
    }

    int search(const string& key, int& outSteps) const {
        int idx = hashFunction(key);
        outSteps = 0;
        HashNode* cur = table[idx];
        while (cur != nullptr) {
            outSteps++;
            if (cur->key == key) return idx;
            cur = cur->next;
        }
        return -1;
    }

    bool removeKey(const string& key) {
        int idx = hashFunction(key);
        HashNode* cur = table[idx];
        HashNode* prev = nullptr;
        while (cur != nullptr) {
            if (cur->key == key) {
                if (prev == nullptr) table[idx] = cur->next;
                else prev->next = cur->next;
                delete cur;
                itemCount--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    int getCount() const { return itemCount; }
    int getCollisionKeys() const { return collisionKeys; }

    void printLoadFactor() const {
        cout << "Load Factor = " << itemCount << " / " << HASH_SIZE << " = ";
        printTwoDecimals(itemCount, HASH_SIZE);
        cout << "\n";
    }

    void display() const {
        cout << "Index | Chain\n";
        cout << "------+------------------------------------------------------------------\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  ";
            if (i < 10) cout << " ";
            cout << i << "  | ";
            if (table[i] == nullptr) {
                cout << "EMPTY\n";
            } else {
                HashNode* cur = table[i];
                while (cur != nullptr) {
                    cout << cur->key;
                    if (cur->next != nullptr) cout << " -> ";
                    cur = cur->next;
                }
                cout << "\n";
            }
        }
    }
};

class LinearProbingHashTable {
private:
    string slots[HASH_SIZE];
    int state[HASH_SIZE]; // 0 = EMPTY, 1 = OCCUPIED, 2 = DELETED
    int itemCount;
    int totalInsertionCollisions;

public:
    LinearProbingHashTable() : itemCount(0), totalInsertionCollisions(0) {
        for (int i = 0; i < HASH_SIZE; i++) {
            slots[i] = "";
            state[i] = 0;
        }
    }

    void clear() {
        for (int i = 0; i < HASH_SIZE; i++) {
            slots[i] = "";
            state[i] = 0;
        }
        itemCount = 0;
        totalInsertionCollisions = 0;
    }

    bool insert(const string& key, int& homeIndex, int& finalIndex, int& probes) {
        if (itemCount >= HASH_SIZE) return false;
        homeIndex = hashFunction(key);
        probes = 0;
        int idx = homeIndex;
        while (state[idx] == 1) {
            probes++;
            totalInsertionCollisions++;
            idx = (idx + 1) % HASH_SIZE;
        }
        slots[idx] = key;
        state[idx] = 1;
        finalIndex = idx;
        itemCount++;
        return true;
    }

    int getTotalCollisions() const { return totalInsertionCollisions; }

    void display() const {
        cout << "Index | Key (Home Index)\n";
        cout << "------+------------------------------------------------------------------\n";
        for (int i = 0; i < HASH_SIZE; i++) {
            cout << "  ";
            if (i < 10) cout << " ";
            cout << i << "  | ";
            if (state[i] == 0) {
                cout << "EMPTY\n";
            } else if (state[i] == 2) {
                cout << "DELETED\n";
            } else {
                cout << slots[i] << " (h=" << hashFunction(slots[i]) << ")\n";
            }
        }
    }
};

void runPart1() {
    const string places[NUM_PLACES] = {
        "Home of Muhammad Tayyab",
        "University of Haripur",
        "DHQ Hospital Haripur",
        "Italian Mall Haripur",
        "Haripur Railway Station",
        "Sheranwala Gate",
        "District Session Court Haripur",
        "Khalabat Township",
        "Main Bazar Haripur",
        "TIP Housing Colony"
    };

    cout << "\n==================== PART 1: HASH TABLE & COLLISIONS ====================\n";
    cout << "Hash table size m = " << HASH_SIZE
         << " | Formula: h(key) = (ASCII_sum(key) + " << RR << ") mod " << HASH_SIZE << "\n\n";

    // --- Part 1B: Separate Chaining ---
    cout << "--- 1B. Separate Chaining (Linked List per Bucket) ---\n";
    ChainingHashTable cht;
    cout << "Insertion Log:\n";
    for (int i = 0; i < NUM_PLACES; i++) {
        int asciiSum = computeAsciiSum(places[i]);
        int idx = 0;
        bool collided = false;
        cht.insert(places[i], idx, collided);
        cout << "  " << (i + 1 < 10 ? " " : "") << (i + 1) << ". " << places[i]
             << " | ASCII=" << asciiSum << " | h=(" << asciiSum << "+" << RR << ")%14 = "
             << idx << (collided ? "  [COLLISION]" : "") << "\n";
    }

    cout << "\nComplete Chaining Hash Table (Initial):\n";
    cht.display();
    cout << "Keys producing collisions (landed on non-empty bucket): "
         << cht.getCollisionKeys() << " (at bucket 11)\n";
    cht.printLoadFactor();

    // Search existing key (at tail of bucket 11 collision chain)
    string existingKey = "Khalabat Township";
    int steps = 0;
    int foundIdx = cht.search(existingKey, steps);
    cout << "\nSearch (Existing) \"" << existingKey << "\": ";
    if (foundIdx != -1) {
        cout << "FOUND at bucket " << foundIdx << " in " << steps << " comparison(s).\n";
    } else {
        cout << "NOT FOUND.\n";
    }

    // Search missing key
    string missingKey = "Islamabad Airport";
    foundIdx = cht.search(missingKey, steps);
    cout << "Search (Missing)  \"" << missingKey << "\": ";
    if (foundIdx != -1) {
        cout << "FOUND at bucket " << foundIdx << ".\n";
    } else {
        cout << "NOT FOUND (bucket " << hashFunction(missingKey) << " checked, "
             << steps << " comparison(s)).\n";
    }

    // Delete existing key (middle node inside collision chain at bucket 11)
    string deleteKey = "District Session Court Haripur";
    bool deleted = cht.removeKey(deleteKey);
    cout << "\nDelete \"" << deleteKey << "\": " << (deleted ? "DELETED" : "NOT FOUND") << "\n";
    cout << "Updated Chaining Hash Table:\n";
    cht.display();
    cht.printLoadFactor();

    // --- Part 1C: Linear Probing ---
    cout << "\n--- 1C. Linear Probing (Open Addressing) ---\n";
    LinearProbingHashTable lpt;
    cout << "Insertion & Probe Log:\n";
    for (int i = 0; i < NUM_PLACES; i++) {
        int home = 0, fin = 0, probes = 0;
        lpt.insert(places[i], home, fin, probes);
        cout << "  " << (i + 1 < 10 ? " " : "") << (i + 1) << ". " << places[i]
             << " | home=" << home << " | final=" << fin
             << " | collision probes=" << probes
             << (probes > 0 ? "  [COLLIDED]" : "") << "\n";
    }

    cout << "\nComplete Linear Probing Hash Table:\n";
    lpt.display();
    cout << "Total Linear Probing insertion collisions: " << lpt.getTotalCollisions() << "\n";

    cout << "\nComparison (Chaining vs. Linear Probing):\n";
    cout << "Separate chaining produced fewer insertion collisions (2 colliding keys vs. 5\n";
    cout << "probe collisions in linear probing). In chaining, all three keys hashing to\n";
    cout << "bucket 11 stay inside bucket 11's linked list without affecting other slots.\n";
    cout << "In linear probing, occupying bucket 12 (Sheranwala Gate) caused primary\n";
    cout << "clustering, forcing subsequent keys to probe across slots 11, 12, 13, and\n";
    cout << "wrap around to index 0.\n";
}

// ============================================================================
// PART 2: BINARY SEARCH TREE (BST)
// ============================================================================
struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BST {
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, int key) {
        if (node == nullptr) return new BSTNode(key);
        if (key < node->key) node->left = insertNode(node->left, key);
        else if (key > node->key) node->right = insertNode(node->right, key);
        return node;
    }

    void inorder(BSTNode* node) const {
        if (!node) return;
        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }

    void preorder(BSTNode* node) const {
        if (!node) return;
        cout << node->key << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(BSTNode* node) const {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->key << " ";
    }

    int height(BSTNode* node) const {
        if (!node) return -1;
        int lh = height(node->left);
        int rh = height(node->right);
        return 1 + (lh > rh ? lh : rh);
    }

    BSTNode* findMinNode(BSTNode* node) const {
        if (!node) return nullptr;
        while (node->left != nullptr) node = node->left;
        return node;
    }

    BSTNode* findMaxNode(BSTNode* node) const {
        if (!node) return nullptr;
        while (node->right != nullptr) node = node->right;
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, int key, bool& deleted) {
        if (!node) return nullptr;
        if (key < node->key) {
            node->left = deleteNode(node->left, key, deleted);
        } else if (key > node->key) {
            node->right = deleteNode(node->right, key, deleted);
        } else {
            deleted = true;
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            // Two children: replace with inorder successor
            BSTNode* succ = findMinNode(node->right);
            node->key = succ->key;
            bool dummy = false;
            node->right = deleteNode(node->right, succ->key, dummy);
        }
        return node;
    }

    void printSideways(BSTNode* node, int depth) const {
        if (!node) return;
        printSideways(node->right, depth + 1);
        for (int i = 0; i < depth; i++) cout << "      ";
        cout << node->key << "\n";
        printSideways(node->left, depth + 1);
    }

    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(int key) { root = insertNode(root, key); }
    int getRootKey() const { return root ? root->key : -1; }
    void printInorder() const { inorder(root); cout << "\n"; }
    void printPreorder() const { preorder(root); cout << "\n"; }
    void printPostorder() const { postorder(root); cout << "\n"; }
    int getHeight() const { return height(root); }
    int getMin() const { return findMinNode(root)->key; }
    int getMax() const { return findMaxNode(root)->key; }
    int getRootSuccessor() const {
        if (root && root->right) return findMinNode(root->right)->key;
        return -1;
    }

    bool searchWithTrace(int key) const {
        BSTNode* cur = root;
        int depth = 0;
        cout << "Search path for " << key << ": ";
        while (cur != nullptr) {
            cout << cur->key;
            if (key == cur->key) {
                cout << "  -> FOUND at depth " << depth << "\n";
                return true;
            }
            cout << " -> ";
            cur = (key < cur->key) ? cur->left : cur->right;
            depth++;
        }
        cout << "NULL  -> NOT FOUND\n";
        return false;
    }

    bool remove(int key) {
        bool deleted = false;
        root = deleteNode(root, key, deleted);
        return deleted;
    }

    void displayStructure() const {
        cout << "(Rotated 90 deg CCW: right subtree on top, left subtree on bottom)\n";
        printSideways(root, 0);
    }
};

void runPart2() {
    cout << "\n==================== PART 2: BINARY SEARCH TREE (BST) ===================\n";
    int keys[NUM_BST_KEYS];
    cout << "Formula: key_i = (" << RR << " + 13 * i) mod 100  for i = 0..9\n";
    cout << "Keys before insertion: ";
    for (int i = 0; i < NUM_BST_KEYS; i++) {
        keys[i] = (RR + 13 * i) % 100;
        cout << keys[i] << (i < NUM_BST_KEYS - 1 ? ", " : "\n");
    }

    BST tree;
    for (int i = 0; i < NUM_BST_KEYS; i++) tree.insert(keys[i]);

    cout << "\nResulting BST Structure (Before Root Deletion):\n";
    tree.displayStructure();

    cout << "\nTraversals:\n";
    cout << "  Inorder   : "; tree.printInorder();
    cout << "  Preorder  : "; tree.printPreorder();
    cout << "  Postorder : "; tree.printPostorder();

    cout << "\nHeight (edges, single node = 0, empty = -1): " << tree.getHeight() << "\n";
    cout << "Smallest Key : " << tree.getMin() << "\n";
    cout << "Largest Key  : " << tree.getMax() << "\n";

    cout << "\nSearching for key_5 (" << keys[5] << "):\n  ";
    tree.searchWithTrace(keys[5]);

    int succ = tree.getRootSuccessor();
    cout << "\nDeleting Root key_0 (" << keys[0] << ") using Inorder Successor ("
         << succ << ")...\n";
    tree.remove(keys[0]);

    cout << "\nUpdated BST Structure (After Deleting Root " << keys[0] << "):\n";
    tree.displayStructure();
    cout << "Updated Root Key  : " << tree.getRootKey() << "\n";
    cout << "Updated Inorder   : "; tree.printInorder();
    cout << "Updated Height    : " << tree.getHeight() << "\n";
}

// ============================================================================
// PART 3 & PART 4: WEIGHTED UNDIRECTED GRAPH, BFS, DFS, MIN-HEAP & DIJKSTRA
// ============================================================================
struct AdjNode {
    int to;
    int weightTenths; // distance in tenths of km (e.g. 57 = 5.7 km)
    AdjNode* next;
    AdjNode(int v, int w) : to(v), weightTenths(w), next(nullptr) {}
};

struct HeapItem {
    int distTenths;
    int vertex;
};

// Array-based Binary Min-Heap: smaller distance first, tie-break smaller vertex
class MinHeap {
private:
    static const int MAX_HEAP = 128;
    HeapItem arr[MAX_HEAP];
    int heapSize;

    bool isLess(const HeapItem& a, const HeapItem& b) const {
        if (a.distTenths != b.distTenths) return a.distTenths < b.distTenths;
        return a.vertex < b.vertex;
    }

    void swapItems(int i, int j) {
        HeapItem tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

public:
    MinHeap() : heapSize(0) {}
    bool isEmpty() const { return heapSize == 0; }
    int size() const { return heapSize; }

    bool insert(int distTenths, int vertex) {
        if (heapSize >= MAX_HEAP) return false;
        arr[heapSize].distTenths = distTenths;
        arr[heapSize].vertex = vertex;
        int i = heapSize;
        heapSize++;
        while (i > 0) {
            int p = (i - 1) / 2;
            if (isLess(arr[i], arr[p])) {
                swapItems(i, p);
                i = p;
            } else {
                break;
            }
        }
        return true;
    }

    HeapItem extractMin() {
        HeapItem top = arr[0];
        heapSize--;
        if (heapSize > 0) {
            arr[0] = arr[heapSize];
            int i = 0;
            while (true) {
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                int smallest = i;
                if (left < heapSize && isLess(arr[left], arr[smallest])) smallest = left;
                if (right < heapSize && isLess(arr[right], arr[smallest])) smallest = right;
                if (smallest != i) {
                    swapItems(i, smallest);
                    i = smallest;
                } else {
                    break;
                }
            }
        }
        return top;
    }

    void display() const {
        cout << "Heap[" << heapSize << "]: [";
        for (int i = 0; i < heapSize; i++) {
            cout << "(";
            printKm(arr[i].distTenths);
            cout << ", v" << arr[i].vertex << ")";
            if (i < heapSize - 1) cout << ", ";
        }
        cout << "]";
    }
};

// Simple custom array-based circular queue for BFS and Kahn's Algorithm
class ArrayQueue {
private:
    static const int MAX_Q = 64;
    int data[MAX_Q];
    int frontIdx;
    int rearIdx;
    int count;

public:
    ArrayQueue() : frontIdx(0), rearIdx(0), count(0) {}
    bool isEmpty() const { return count == 0; }
    bool push(int val) {
        if (count >= MAX_Q) return false;
        data[rearIdx] = val;
        rearIdx = (rearIdx + 1) % MAX_Q;
        count++;
        return true;
    }
    int pop() {
        int val = data[frontIdx];
        frontIdx = (frontIdx + 1) % MAX_Q;
        count--;
        return val;
    }
};

class CityGraph {
private:
    string names[NUM_VERTICES];
    AdjNode* adj[NUM_VERTICES];

    // Insert neighbor maintaining alphabetical order of location names
    void insertSortedNeighbor(int u, int v, int weightTenths) {
        AdjNode* node = new AdjNode(v, weightTenths);
        string vKey = toLowerString(names[v]);
        if (adj[u] == nullptr || vKey < toLowerString(names[adj[u]->to])) {
            node->next = adj[u];
            adj[u] = node;
            return;
        }
        AdjNode* cur = adj[u];
        while (cur->next != nullptr && toLowerString(names[cur->next->to]) < vKey) {
            cur = cur->next;
        }
        node->next = cur->next;
        cur->next = node;
    }

    void dfsHelper(int u, bool visited[], int order[], int& idx) const {
        visited[u] = true;
        order[idx++] = u;
        AdjNode* cur = adj[u];
        while (cur != nullptr) {
            if (!visited[cur->to]) {
                dfsHelper(cur->to, visited, order, idx);
            }
            cur = cur->next;
        }
    }

public:
    CityGraph() {
        names[0] = "University of Haripur";
        names[1] = "DHQ Hospital Haripur";
        names[2] = "Italian Mall Haripur";
        names[3] = "Haripur Railway Station";
        names[4] = "Sheranwala Gate";
        names[5] = "District Session Court Haripur";
        names[6] = "Khalabat Township";
        for (int i = 0; i < NUM_VERTICES; i++) adj[i] = nullptr;

        // 12 Undirected, Weighted Edges (Google Maps Driving Mode, km -> tenths)
        addUndirectedEdge(0, 1, 57); // 5.7 km
        addUndirectedEdge(0, 2, 47); // 4.7 km
        addUndirectedEdge(0, 5, 33); // 3.3 km
        addUndirectedEdge(1, 2, 34); // 3.4 km
        addUndirectedEdge(1, 4, 22); // 2.2 km
        addUndirectedEdge(2, 4, 23); // 2.3 km
        addUndirectedEdge(2, 5, 43); // 4.3 km
        addUndirectedEdge(4, 3, 30); // 3.0 km
        addUndirectedEdge(5, 3, 51); // 5.1 km
        addUndirectedEdge(0, 6, 97); // 9.7 km
        addUndirectedEdge(6, 3, 81); // 8.1 km
        addUndirectedEdge(1, 6, 43); // 4.3 km
    }

    ~CityGraph() {
        for (int i = 0; i < NUM_VERTICES; i++) {
            AdjNode* cur = adj[i];
            while (cur != nullptr) {
                AdjNode* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
        }
    }

    void addUndirectedEdge(int u, int v, int weightTenths) {
        if (u == v) return; // no self-loops
        insertSortedNeighbor(u, v, weightTenths);
        insertSortedNeighbor(v, u, weightTenths);
    }

    void displayVerticesAndAdjacency() const {
        cout << "Travel Mode: Driving (Google Maps road distances in Haripur, Pakistan)\n";
        cout << "Total Vertices: " << NUM_VERTICES << " | Total Undirected Edges: 12\n\n";
        cout << "Vertices:\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  " << i << " : " << names[i];
            if (i == START_VERTEX) cout << "  [START]";
            if (i == DEST_VERTEX) cout << "  [DESTINATION]";
            cout << "\n";
        }
        cout << "\nAdjacency List (neighbors sorted alphabetically by location name):\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  [" << i << "] " << names[i] << " -> ";
            AdjNode* cur = adj[i];
            while (cur != nullptr) {
                cout << names[cur->to] << " (v" << cur->to << ", ";
                printKm(cur->weightTenths);
                cout << ")";
                if (cur->next != nullptr) cout << " | ";
                cur = cur->next;
            }
            cout << "\n";
        }
    }

    void runBFS(int start) const {
        bool visited[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) visited[i] = false;
        ArrayQueue q;
        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal Order (starting at v" << start << ", alphabetical neighbor order):\n  ";
        bool first = true;
        while (!q.isEmpty()) {
            int u = q.pop();
            if (!first) cout << " -> ";
            cout << u << ":" << names[u];
            first = false;
            AdjNode* cur = adj[u];
            while (cur != nullptr) {
                if (!visited[cur->to]) {
                    visited[cur->to] = true;
                    q.push(cur->to);
                }
                cur = cur->next;
            }
        }
        cout << "\n";
    }

    void runDFS(int start) const {
        bool visited[NUM_VERTICES];
        int order[NUM_VERTICES];
        int idx = 0;
        for (int i = 0; i < NUM_VERTICES; i++) visited[i] = false;
        dfsHelper(start, visited, order, idx);

        cout << "\nDFS Traversal Order (starting at v" << start << ", alphabetical neighbor order):\n  ";
        for (int i = 0; i < idx; i++) {
            if (i > 0) cout << " -> ";
            cout << order[i] << ":" << names[order[i]];
        }
        cout << "\n";
    }

    void runDijkstra(int start, int dest) const {
        int dist[NUM_VERTICES];
        int parent[NUM_VERTICES];
        for (int i = 0; i < NUM_VERTICES; i++) {
            dist[i] = INF_DIST;
            parent[i] = -1;
        }

        MinHeap pq;
        int opCount = 0;
        dist[start] = 0;
        if (pq.insert(0, start)) {
            opCount++;
            if (opCount <= 5) {
                cout << "  Op " << opCount << ": insert(0.0 km, v" << start << ") -> ";
                pq.display();
                cout << "\n";
            }
        }

        while (!pq.isEmpty()) {
            HeapItem cur = pq.extractMin();
            opCount++;
            if (opCount <= 5) {
                cout << "  Op " << opCount << ": extractMin() -> (";
                printKm(cur.distTenths);
                cout << ", v" << cur.vertex << ") -> ";
                pq.display();
                cout << "\n";
            }

            if (cur.distTenths > dist[cur.vertex]) {
                continue; // ignore stale lazy-insertion entry
            }

            AdjNode* edge = adj[cur.vertex];
            while (edge != nullptr) {
                int newDist = dist[cur.vertex] + edge->weightTenths;
                if (newDist < dist[edge->to]) {
                    dist[edge->to] = newDist;
                    parent[edge->to] = cur.vertex;
                    if (pq.insert(newDist, edge->to)) {
                        opCount++;
                        if (opCount <= 5) {
                            cout << "  Op " << opCount << ": insert(";
                            printKm(newDist);
                            cout << ", v" << edge->to << ") -> ";
                            pq.display();
                            cout << "\n";
                        }
                    }
                }
                edge = edge->next;
            }
        }

        cout << "\nShortest Distances from v" << start << " (" << names[start] << "):\n";
        for (int i = 0; i < NUM_VERTICES; i++) {
            cout << "  v" << i << " " << names[i] << " : ";
            if (dist[i] >= INF_DIST) cout << "UNREACHABLE\n";
            else { printKm(dist[i]); cout << "\n"; }
        }

        // Reconstruct path start -> dest
        int path[NUM_VERTICES];
        int pLen = 0;
        int v = dest;
        while (v != -1) {
            path[pLen++] = v;
            v = parent[v];
        }
        cout << "\nShortest Path (v" << start << " -> v" << dest << "):\n  ";
        for (int i = pLen - 1; i >= 0; i--) {
            cout << path[i] << " (" << names[path[i]] << ")";
            if (i > 0) cout << " -> ";
        }
        cout << "\nTotal Distance: ";
        printKm(dist[dest]);
        cout << "\n";
    }
};

void runPart3(const CityGraph& g) {
    cout << "\n=============== PART 3: GRAPH REPRESENTATION, BFS & DFS =================\n";
    g.displayVerticesAndAdjacency();
    g.runBFS(START_VERTEX);
    g.runDFS(START_VERTEX);
}

void runPart4(const CityGraph& g) {
    cout << "\n============ PART 4: DIJKSTRA'S ALGORITHM & BINARY MIN-HEAP =============\n";
    cout << "Lazy-insertion min-heap storing (distance, vertex); ties broken by smaller vertex.\n";
    cout << "\nHeap Execution Evidence (First 5 Successful Heap Operations):\n";
    g.runDijkstra(START_VERTEX, DEST_VERTEX);
    cout << "\nWhy a Min-Heap is Useful in Dijkstra's Algorithm:\n";
    cout << "Without a min-heap, selecting the next unvisited vertex with the smallest\n";
    cout << "tentative distance requires an O(V) linear scan per step, giving O(V^2).\n";
    cout << "A binary min-heap supports insert and extractMin in O(log V) time, keeping\n";
    cout << "the overall complexity at O((V + E) log V), which scales far better on\n";
    cout << "sparse real-world road networks.\n";
}

// ============================================================================
// PART 5: TOPOLOGICAL SORTING (KAHN'S ALGORITHM) & CYCLE DETECTION
// ============================================================================
struct DirNode {
    int to;
    DirNode* next;
    DirNode(int v) : to(v), next(nullptr) {}
};

class CourseDAG {
private:
    string courses[NUM_COURSES];
    DirNode* adj[NUM_COURSES];
    int edgeCount;

public:
    CourseDAG() : edgeCount(0) {
        courses[0] = "Programming Fundamentals";
        courses[1] = "Object-Oriented Programming";
        courses[2] = "Data Structures and Algorithms";
        courses[3] = "Database Systems";
        courses[4] = "Design and Analysis of Algorithms";
        courses[5] = "Software Engineering";
        for (int i = 0; i < NUM_COURSES; i++) adj[i] = nullptr;
    }

    ~CourseDAG() { clearEdges(); }

    void clearEdges() {
        for (int i = 0; i < NUM_COURSES; i++) {
            DirNode* cur = adj[i];
            while (cur != nullptr) {
                DirNode* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
            adj[i] = nullptr;
        }
        edgeCount = 0;
    }

    void addEdge(int u, int v) {
        DirNode* node = new DirNode(v);
        if (adj[u] == nullptr) {
            adj[u] = node;
        } else {
            DirNode* cur = adj[u];
            while (cur->next != nullptr) cur = cur->next;
            cur->next = node;
        }
        edgeCount++;
    }

    void displayGraph() const {
        cout << "Courses (" << NUM_COURSES << " vertices):\n";
        for (int i = 0; i < NUM_COURSES; i++) {
            cout << "  C" << i << " : " << courses[i] << "\n";
        }
        cout << "\nPrerequisites (" << edgeCount << " directed edges A -> B):\n";
        for (int i = 0; i < NUM_COURSES; i++) {
            DirNode* cur = adj[i];
            while (cur != nullptr) {
                cout << "  C" << i << " (" << courses[i] << ") -> C"
                     << cur->to << " (" << courses[cur->to] << ")\n";
                cur = cur->next;
            }
        }
    }

    void runKahn(const string& title) const {
        cout << "\n--- " << title << " ---\n";
        int indegree[NUM_COURSES];
        for (int i = 0; i < NUM_COURSES; i++) indegree[i] = 0;
        for (int u = 0; u < NUM_COURSES; u++) {
            DirNode* cur = adj[u];
            while (cur != nullptr) {
                indegree[cur->to]++;
                cur = cur->next;
            }
        }

        cout << "Initial Indegrees: ";
        for (int i = 0; i < NUM_COURSES; i++) {
            cout << "C" << i << "=" << indegree[i] << (i < NUM_COURSES - 1 ? ", " : "\n");
        }

        ArrayQueue q;
        for (int i = 0; i < NUM_COURSES; i++) {
            if (indegree[i] == 0) q.push(i);
        }

        int order[NUM_COURSES];
        int processed = 0;
        cout << "Processing Steps:\n";
        while (!q.isEmpty()) {
            int u = q.pop();
            order[processed++] = u;
            cout << "  Step " << processed << ": Pop C" << u << " (" << courses[u] << ")";
            DirNode* cur = adj[u];
            bool updated = false;
            while (cur != nullptr) {
                indegree[cur->to]--;
                if (!updated) { cout << " | Updated:"; updated = true; }
                cout << " C" << cur->to << "->" << indegree[cur->to];
                if (indegree[cur->to] == 0) {
                    q.push(cur->to);
                    cout << "(enqueued)";
                }
                cur = cur->next;
            }
            cout << "\n";
        }

        cout << "Total vertices processed: " << processed << " / " << NUM_COURSES << "\n";
        if (processed < NUM_COURSES) {
            cout << "RESULT: CYCLE DETECTED! No valid topological ordering exists.\n";
        } else {
            cout << "Valid Topological Ordering:\n  ";
            for (int i = 0; i < processed; i++) {
                cout << "C" << order[i] << " (" << courses[order[i]] << ")";
                if (i < processed - 1) cout << " -> ";
            }
            cout << "\n";
        }
    }
};

void runPart5() {
    cout << "\n========= PART 5: TOPOLOGICAL SORT (KAHN) & CYCLE DETECTION =============\n";
    CourseDAG dag;
    dag.addEdge(0, 1); // PF -> OOP
    dag.addEdge(0, 3); // PF -> Database Systems
    dag.addEdge(1, 2); // OOP -> DSA
    dag.addEdge(1, 3); // OOP -> Database Systems
    dag.addEdge(2, 4); // DSA -> Algorithms
    dag.addEdge(2, 5); // DSA -> Software Engineering
    dag.addEdge(3, 5); // Database Systems -> Software Engineering

    dag.displayGraph();
    dag.runKahn("Case A: Original Acyclic Graph (DAG)");

    cout << "\nAdding reverse edge C2 -> C1 (DSA -> OOP) to create a cycle with C1 -> C2...\n";
    dag.addEdge(2, 1);
    dag.runKahn("Case B: Graph With Cycle (Reverse Edge C2 -> C1 Added)");
}

// ============================================================================
// MAIN MENU
// ============================================================================
int main() {
    printBanner();
    CityGraph graph;
    int choice = -1;

    do {
        cout << "\n--------------------------- MAIN MENU ---------------------------\n";
        cout << "1. Part 1 - Hash Table (Chaining & Linear Probing)\n";
        cout << "2. Part 2 - Binary Search Tree (BST)\n";
        cout << "3. Part 3 - City Graph, BFS & DFS (Haripur)\n";
        cout << "4. Part 4 - Dijkstra's Shortest Path & Min-Heap\n";
        cout << "5. Part 5 - Topological Sort (Kahn's Algorithm) & Cycle Detection\n";
        cout << "6. Run ALL Parts (1 to 5)\n";
        cout << "7. Display Program Identification Banner\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1: runPart1(); break;
            case 2: runPart2(); break;
            case 3: runPart3(graph); break;
            case 4: runPart4(graph); break;
            case 5: runPart5(); break;
            case 6:
                runPart1();
                runPart2();
                runPart3(graph);
                runPart4(graph);
                runPart5();
                break;
            case 7: printBanner(); break;
            case 0: cout << "Exiting Assignment 4. Goodbye!\n"; break;
            default: cout << "Invalid choice. Please enter 0-7.\n";
        }
    } while (choice != 0);

    return 0;
}
