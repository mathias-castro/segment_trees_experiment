// Comparacion de estructuras de datos para range sum y range update

#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>

using namespace std;
using namespace chrono;

// Fuerza Bruta - Array simple
class FuerzaBruta {
    vector<long long> arr;
public:
    FuerzaBruta(const vector<long long>& data) : arr(data) {}

    void updateRange(int l, int r, long long delta) {
        for (int i = l; i <= r; i++) {
            arr[i] += delta;
        }
    }

    long long queryRange(int l, int r) {
        long long sum = 0;
        for (int i = l; i <= r; i++) {
            sum += arr[i];
        }
        return sum;
    }
};

// AVL Tree con sumas de subarbol
struct AVLNode {
    long long value;
    int index;
    int height;
    long long subtreeSum;
    AVLNode* left;
    AVLNode* right;

    AVLNode(int idx, long long val) : 
        value(val), index(idx), height(1), subtreeSum(val), left(nullptr), right(nullptr) {}
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* node) {
        return node ? node->height : 0;
    }

    long long getSum(AVLNode* node) {
        return node ? node->subtreeSum : 0;
    }

    void updateNode(AVLNode* node) {
        if (node) {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
            node->subtreeSum = node->value + getSum(node->left) + getSum(node->right);
        }
    }

    int getBalance(AVLNode* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateNode(y);
        updateNode(x);
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateNode(x);
        updateNode(y);
        return y;
    }

    AVLNode* insert(AVLNode* node, int index, long long value) {
        if (!node) return new AVLNode(index, value);

        if (index < node->index)
            node->left = insert(node->left, index, value);
        else if (index > node->index)
            node->right = insert(node->right, index, value);
        else {
            node->value = value;
            updateNode(node);
            return node;
        }

        updateNode(node);
        int balance = getBalance(node);

        if (balance > 1 && index < node->left->index)
            return rotateRight(node);
        if (balance < -1 && index > node->right->index)
            return rotateLeft(node);
        if (balance > 1 && index > node->left->index) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && index < node->right->index) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    AVLNode* findNode(AVLNode* node, int index) {
        if (!node) return nullptr;
        if (index == node->index) return node;
        if (index < node->index) return findNode(node->left, index);
        return findNode(node->right, index);
    }

    // Suma prefijo usando el algoritmo PREFIX_SUM
    long long prefixSum(AVLNode* node, int p) {
        if (!node) return 0;
        
        long long suma = 0;
        AVLNode* u = node;
        
        while (u != nullptr) {
            if (p < u->index) {
                u = u->left;
            } else if (p > u->index) {
                suma += u->value;
                if (u->left != nullptr) {
                    suma += u->left->subtreeSum;
                }
                u = u->right;
            } else {
                suma += u->value;
                if (u->left != nullptr) {
                    suma += u->left->subtreeSum;
                }
                return suma;
            }
        }
        
        return suma;
    }

    void deleteTree(AVLNode* node) {
        if (node) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

public:
    AVLTree() : root(nullptr) {}

    ~AVLTree() {
        deleteTree(root);
    }

    AVLTree(const vector<long long>& data) : root(nullptr) {
        for (int i = 0; i < (int)data.size(); i++) {
            root = insert(root, i, data[i]);
        }
    }

    void updateRange(int l, int r, long long delta) {
        for (int i = l; i <= r; i++) {
            AVLNode* node = findNode(root, i);
            if (node) {
                node->value += delta;
                root = insert(root, i, node->value);
            }
        }
    }

    long long queryRange(int l, int r) {
        // RANGE_SUM(l, r) = PREFIX_SUM(r) - PREFIX_SUM(l-1)
        long long suma_r = prefixSum(root, r);
        long long suma_l = (l > 0) ? prefixSum(root, l - 1) : 0;
        return suma_r - suma_l;
    }
};

// Fenwick Tree (Binary Indexed Tree)
class FenwickTree {
    vector<long long> tree1, tree2;
    int n;

    void update(vector<long long>& tree, int i, long long delta) {
        i++; // Fenwick es 1-indexed
        while (i <= n) {
            tree[i] += delta;
            i += i & (-i);
        }
    }

    long long query(vector<long long>& tree, int i) {
        long long sum = 0;
        i++;
        while (i > 0) {
            sum += tree[i];
            i -= i & (-i);
        }
        return sum;
    }

public:
    FenwickTree(const vector<long long>& data) {
        n = data.size();
        tree1.assign(n + 1, 0);
        tree2.assign(n + 1, 0);
        // Inicializar con los valores originales
        for (int i = 0; i < n; i++) {
            updateRange(i, i, data[i]);
        }
    }

    void updateRange(int l, int r, long long delta) {
        // Difference array technique
        update(tree1, l, delta);
        update(tree1, r + 1, -delta);
        update(tree2, l, delta * (l - 1));
        update(tree2, r + 1, -delta * r);
    }

    long long queryRange(int l, int r) {
        long long sumR = query(tree1, r) * r - query(tree2, r);
        long long sumL = (l > 0) ? (query(tree1, l - 1) * (l - 1) - query(tree2, l - 1)) : 0;
        return sumR - sumL;
    }
};

// Segment Tree sin lazy propagation
class SegmentTree {
    vector<long long> tree;
    int n;

    void build(const vector<long long>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }
        int mid = (start + end) / 2;
        build(arr, 2 * node, start, mid);
        build(arr, 2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void updateRange(int node, int start, int end, int l, int r, long long delta) {
        if (r < start || end < l) return;
        
        if (start == end) {
            tree[node] += delta;
            return;
        }
        
        int mid = (start + end) / 2;
        updateRange(2 * node, start, mid, l, r, delta);
        updateRange(2 * node + 1, mid + 1, end, l, r, delta);
        
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    long long queryRange(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return 0;
        if (l <= start && end <= r) return tree[node];
        
        int mid = (start + end) / 2;
        long long izq = queryRange(2 * node, start, mid, l, r);
        long long der = queryRange(2 * node + 1, mid + 1, end, l, r);
        return izq + der;
    }

public:
    SegmentTree(const vector<long long>& arr) {
        n = arr.size();
        tree.assign(4 * n, 0);
        build(arr, 1, 0, n - 1);
    }

    void updateRange(int l, int r, long long delta) {
        updateRange(1, 0, n - 1, l, r, delta);
    }

    long long queryRange(int l, int r) {
        return queryRange(1, 0, n - 1, l, r);
    }
};

// Segment Tree con lazy propagation
class SegmentTreeLazy {
    vector<long long> tree, lazy;
    int n;

    void build(const vector<long long>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }
        int mid = (start + end) / 2;
        build(arr, 2 * node, start, mid);
        build(arr, 2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void push(int node, int start, int end) {
        if (lazy[node] != 0) {
            tree[node] += lazy[node] * (end - start + 1);
            if (start != end) {
                lazy[2 * node] += lazy[node];
                lazy[2 * node + 1] += lazy[node];
            }
            lazy[node] = 0;
        }
    }

    void updateRange(int node, int start, int end, int l, int r, long long delta) {
        push(node, start, end);
        if (r < start || end < l) return;
        
        if (l <= start && end <= r) {
            lazy[node] += delta;
            push(node, start, end);
            return;
        }
        
        int mid = (start + end) / 2;
        updateRange(2 * node, start, mid, l, r, delta);
        updateRange(2 * node + 1, mid + 1, end, l, r, delta);
        
        push(2 * node, start, mid);
        push(2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    long long queryRange(int node, int start, int end, int l, int r) {
        push(node, start, end);
        if (r < start || end < l) return 0;
        if (l <= start && end <= r) return tree[node];
        
        int mid = (start + end) / 2;
        long long izq = queryRange(2 * node, start, mid, l, r);
        long long der = queryRange(2 * node + 1, mid + 1, end, l, r);
        return izq + der;
    }

public:
    SegmentTreeLazy(const vector<long long>& arr) {
        n = arr.size();
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        build(arr, 1, 0, n - 1);
    }

    void updateRange(int l, int r, long long delta) {
        updateRange(1, 0, n - 1, l, r, delta);
    }

    long long queryRange(int l, int r) {
        return queryRange(1, 0, n - 1, l, r);
    }
};

int main() {
    int N = 1000000;
    int NUM_UPDATES = 5000;
    int NUM_QUERIES = 50000;

    cout << "Comparacion de Estructuras de Datos para Range Sum y Range Update\n";
    cout << "==================================================================\n";
    cout << "Tamanio del array: N = " << N << " elementos\n";
    cout << "Array inicial: [0, 1, 2, ..., " << (N-1) << "]\n\n";
    cout << "Operaciones a realizar:\n";
    cout << "  " << NUM_UPDATES << " actualizaciones de rango (cada una sobre 10,000 elementos)\n";
    cout << "  " << NUM_QUERIES << " consultas de rango (cada una sobre 50,000 elementos)\n\n";

    // Crear array [0, 1, 2, ..., 999999]
    vector<long long> data(N);
    for (int i = 0; i < N; i++) {
        data[i] = i;
    }

    cout << "Iniciando experimento...\n\n";

    // ===== FUERZA BRUTA =====
    cout << "1. Fuerza Bruta\n";
    auto inicio = high_resolution_clock::now();
    FuerzaBruta fb(data);
    auto fin = high_resolution_clock::now();
    int tiempo_construccion_fb = duration_cast<milliseconds>(fin - inicio).count();
    
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_UPDATES; i++) {
        int l = (i * 10007) % (N - 10000);
        int r = l + 9999;
        fb.updateRange(l, r, 10);
    }
    fin = high_resolution_clock::now();
    int tiempo_update_fb = duration_cast<milliseconds>(fin - inicio).count();
    
    long long suma_fb = 0;
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_QUERIES; i++) {
        int l = (i * 20011) % (N - 50000);
        int r = l + 49999;
        suma_fb += fb.queryRange(l, r);
    }
    fin = high_resolution_clock::now();
    int tiempo_query_fb = duration_cast<milliseconds>(fin - inicio).count();
    
    cout << "   Construccion: " << tiempo_construccion_fb << " ms\n";
    cout << "   Updates: " << tiempo_update_fb << " ms\n";
    cout << "   Queries: " << tiempo_query_fb << " ms\n";
    cout << "   Total: " << (tiempo_construccion_fb + tiempo_update_fb + tiempo_query_fb) << " ms\n\n";

    // ===== AVL TREE =====
    cout << "2. AVL Tree\n";
    inicio = high_resolution_clock::now();
    AVLTree avl(data);
    fin = high_resolution_clock::now();
    int tiempo_construccion_avl = duration_cast<milliseconds>(fin - inicio).count();
    
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_UPDATES; i++) {
        int l = (i * 10007) % (N - 10000);
        int r = l + 9999;
        avl.updateRange(l, r, 10);
    }
    fin = high_resolution_clock::now();
    int tiempo_update_avl = duration_cast<milliseconds>(fin - inicio).count();
    
    long long suma_avl = 0;
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_QUERIES; i++) {
        int l = (i * 20011) % (N - 50000);
        int r = l + 49999;
        suma_avl += avl.queryRange(l, r);
    }
    fin = high_resolution_clock::now();
    int tiempo_query_avl = duration_cast<milliseconds>(fin - inicio).count();
    
    cout << "   Construccion: " << tiempo_construccion_avl << " ms\n";
    cout << "   Updates: " << tiempo_update_avl << " ms\n";
    cout << "   Queries: " << tiempo_query_avl << " ms\n";
    cout << "   Total: " << (tiempo_construccion_avl + tiempo_update_avl + tiempo_query_avl) << " ms\n\n";

    // ===== FENWICK TREE =====
    cout << "3. Fenwick Tree\n";
    inicio = high_resolution_clock::now();
    FenwickTree fenwick(data);
    fin = high_resolution_clock::now();
    int tiempo_construccion_fenwick = duration_cast<milliseconds>(fin - inicio).count();
    
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_UPDATES; i++) {
        int l = (i * 10007) % (N - 10000);
        int r = l + 9999;
        fenwick.updateRange(l, r, 10);
    }
    fin = high_resolution_clock::now();
    int tiempo_update_fenwick = duration_cast<milliseconds>(fin - inicio).count();
    
    long long suma_fenwick = 0;
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_QUERIES; i++) {
        int l = (i * 20011) % (N - 50000);
        int r = l + 49999;
        suma_fenwick += fenwick.queryRange(l, r);
    }
    fin = high_resolution_clock::now();
    int tiempo_query_fenwick = duration_cast<milliseconds>(fin - inicio).count();
    
    cout << "   Construccion: " << tiempo_construccion_fenwick << " ms\n";
    cout << "   Updates: " << tiempo_update_fenwick << " ms\n";
    cout << "   Queries: " << tiempo_query_fenwick << " ms\n";
    cout << "   Total: " << (tiempo_construccion_fenwick + tiempo_update_fenwick + tiempo_query_fenwick) << " ms\n\n";

    // ===== SEGMENT TREE SIN LAZY =====
    cout << "4. Segment Tree (sin lazy)\n";
    inicio = high_resolution_clock::now();
    SegmentTree seg(data);
    fin = high_resolution_clock::now();
    int tiempo_construccion_seg = duration_cast<milliseconds>(fin - inicio).count();
    
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_UPDATES; i++) {
        int l = (i * 10007) % (N - 10000);
        int r = l + 9999;
        seg.updateRange(l, r, 10);
    }
    fin = high_resolution_clock::now();
    int tiempo_update_seg = duration_cast<milliseconds>(fin - inicio).count();
    
    long long suma_seg = 0;
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_QUERIES; i++) {
        int l = (i * 20011) % (N - 50000);
        int r = l + 49999;
        suma_seg += seg.queryRange(l, r);
    }
    fin = high_resolution_clock::now();
    int tiempo_query_seg = duration_cast<milliseconds>(fin - inicio).count();
    
    cout << "   Construccion: " << tiempo_construccion_seg << " ms\n";
    cout << "   Updates: " << tiempo_update_seg << " ms\n";
    cout << "   Queries: " << tiempo_query_seg << " ms\n";
    cout << "   Total: " << (tiempo_construccion_seg + tiempo_update_seg + tiempo_query_seg) << " ms\n\n";

    // ===== SEGMENT TREE CON LAZY =====
    cout << "5. Segment Tree (con lazy)\n";
    inicio = high_resolution_clock::now();
    SegmentTreeLazy seg_lazy(data);
    fin = high_resolution_clock::now();
    int tiempo_construccion_lazy = duration_cast<milliseconds>(fin - inicio).count();
    
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_UPDATES; i++) {
        int l = (i * 10007) % (N - 10000);
        int r = l + 9999;
        seg_lazy.updateRange(l, r, 10);
    }
    fin = high_resolution_clock::now();
    int tiempo_update_lazy = duration_cast<milliseconds>(fin - inicio).count();
    
    long long suma_lazy = 0;
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_QUERIES; i++) {
        int l = (i * 20011) % (N - 50000);
        int r = l + 49999;
        suma_lazy += seg_lazy.queryRange(l, r);
    }
    fin = high_resolution_clock::now();
    int tiempo_query_lazy = duration_cast<milliseconds>(fin - inicio).count();
    
    cout << "   Construccion: " << tiempo_construccion_lazy << " ms\n";
    cout << "   Updates: " << tiempo_update_lazy << " ms\n";
    cout << "   Queries: " << tiempo_query_lazy << " ms\n";
    cout << "   Total: " << (tiempo_construccion_lazy + tiempo_update_lazy + tiempo_query_lazy) << " ms\n\n";

    // Resumen
    cout << "==================================================================\n";
    cout << "RESUMEN\n";
    cout << "==================================================================\n";
    cout << "\nTiempos de actualizacion de rango (5,000 operaciones):\n";
    cout << "  Fuerza Bruta:        " << tiempo_update_fb << " ms\n";
    cout << "  AVL Tree:            " << tiempo_update_avl << " ms\n";
    cout << "  Fenwick Tree:        " << tiempo_update_fenwick << " ms\n";
    cout << "  Segment Tree:        " << tiempo_update_seg << " ms\n";
    cout << "  Segment Tree (lazy): " << tiempo_update_lazy << " ms\n";
    
    cout << "\nTiempos de consulta de rango (50,000 operaciones):\n";
    cout << "  Fuerza Bruta:        " << tiempo_query_fb << " ms\n";
    cout << "  AVL Tree:            " << tiempo_query_avl << " ms\n";
    cout << "  Fenwick Tree:        " << tiempo_query_fenwick << " ms\n";
    cout << "  Segment Tree:        " << tiempo_query_seg << " ms\n";
    cout << "  Segment Tree (lazy): " << tiempo_query_lazy << " ms\n";
    
    cout << "\nTiempo total (construccion + updates + queries):\n";
    int total_fb = tiempo_construccion_fb + tiempo_update_fb + tiempo_query_fb;
    int total_avl = tiempo_construccion_avl + tiempo_update_avl + tiempo_query_avl;
    int total_fenwick = tiempo_construccion_fenwick + tiempo_update_fenwick + tiempo_query_fenwick;
    int total_seg = tiempo_construccion_seg + tiempo_update_seg + tiempo_query_seg;
    int total_lazy = tiempo_construccion_lazy + tiempo_update_lazy + tiempo_query_lazy;
    
    cout << "  Fuerza Bruta:        " << total_fb << " ms\n";
    cout << "  AVL Tree:            " << total_avl << " ms\n";
    cout << "  Fenwick Tree:        " << total_fenwick << " ms\n";
    cout << "  Segment Tree:        " << total_seg << " ms\n";
    cout << "  Segment Tree (lazy): " << total_lazy << " ms\n";

    // Verificacion
    cout << "\n==================================================================\n";
    cout << "VERIFICACION DE CORRECTITUD\n";
    cout << "==================================================================\n";
    cout << "Suma total de las consultas:\n";
    cout << "  Fuerza Bruta:        " << suma_fb << "\n";
    cout << "  AVL Tree:            " << suma_avl << "\n";
    cout << "  Fenwick Tree:        " << suma_fenwick << "\n";
    cout << "  Segment Tree:        " << suma_seg << "\n";
    cout << "  Segment Tree (lazy): " << suma_lazy << "\n";

    return 0;
}
