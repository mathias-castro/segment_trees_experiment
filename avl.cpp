// AVL Tree augmentado con sumas de subárbol para operaciones de rango

#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>
#include <algorithm>

using namespace std;
using namespace chrono;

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
    size_t nodeCount;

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

        // Left Left
        if (balance > 1 && index < node->left->index)
            return rotateRight(node);

        // Right Right
        if (balance < -1 && index > node->right->index)
            return rotateLeft(node);

        // Left Right
        if (balance > 1 && index > node->left->index) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Right Left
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

    // Suma prefijo: suma desde índice 0 hasta p (inclusive)
    // Implementación según algoritmo PREFIX_SUM_AVL del informe
    long long prefixSum(AVLNode* node, int p) {
        if (!node) return 0;
        
        long long suma = 0;
        AVLNode* u = node;
        
        while (u != nullptr) {
            if (p < u->index) {
                // Ir a la izquierda, no sumar nada aún
                u = u->left;
            } else if (p > u->index) {
                // Ir a la derecha, sumar valor actual + todo el subárbol izquierdo
                suma += u->value;
                if (u->left != nullptr) {
                    suma += u->left->subtreeSum;
                }
                u = u->right;
            } else {
                // p == u->index: encontrado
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

    size_t calculateMemory(AVLNode* node) {
        if (!node) return 0;
        return sizeof(AVLNode) + calculateMemory(node->left) + calculateMemory(node->right);
    }

public:
    AVLTree() : root(nullptr), nodeCount(0) {}

    ~AVLTree() {
        deleteTree(root);
    }

    void insert(int index, long long value) {
        root = insert(root, index, value);
        nodeCount++;
    }

    void updateRange(int l, int r, long long delta) {
        for (int i = l; i <= r; i++) {
            AVLNode* node = findNode(root, i);
            if (node) {
                node->value += delta;
                // Reconstruir sumas desde el nodo hasta la raíz
                root = insert(root, i, node->value);
            }
        }
    }

    long long queryRange(int l, int r) {
        // Suma en rango según algoritmo RANGE_SUM_AVL del informe:
        // RANGE_SUM(l, r) = PREFIX_SUM(r) - PREFIX_SUM(l-1)
        long long suma_r = prefixSum(root, r);
        long long suma_l = (l > 0) ? prefixSum(root, l - 1) : 0;
        return suma_r - suma_l;
    }

    size_t getMemoryUsage() {
        return sizeof(AVLTree) + calculateMemory(root);
    }
};

int main() {
    const int N = 1000000;  // 10^6 elementos
    const int NUM_OPS = 10000;  // Número de operaciones

    cout << "=== AVL TREE AUGMENTADO ===" << endl;
    cout << "Tamaño del arreglo: " << N << endl;
    cout << "Número de operaciones: " << NUM_OPS << endl << endl;

    // Generación del arreglo inicial
    vector<long long> data(N);
    mt19937 rng(42);
    uniform_int_distribution<long long> dist(1, 100);
    
    for (int i = 0; i < N; i++) {
        data[i] = dist(rng);
    }

    // Construcción
    auto start = high_resolution_clock::now();
    AVLTree avl;
    for (int i = 0; i < N; i++) {
        avl.insert(i, data[i]);
    }
    auto end = high_resolution_clock::now();
    auto constructionTime = duration_cast<milliseconds>(end - start).count();

    cout << "Tiempo de construcción: " << constructionTime << " ms" << endl;
    cout << "Memoria aproximada: " << fixed << setprecision(2) 
         << avl.getMemoryUsage() / (1024.0 * 1024.0) << " MB" << endl << endl;

    // Generar operaciones de prueba (mismo seed para todas las estructuras)
    vector<tuple<int, int, int, long long>> operations;
    uniform_int_distribution<int> pos_dist(0, N - 1);
    uniform_int_distribution<long long> delta_dist(-50, 50);
    uniform_int_distribution<int> op_type(0, 1);

    for (int i = 0; i < NUM_OPS; i++) {
        int l = pos_dist(rng);
        int r = pos_dist(rng);
        if (l > r) swap(l, r);
        
        int type = op_type(rng);
        long long delta = delta_dist(rng);
        operations.push_back({type, l, r, delta});
    }

    // Ejecutar operaciones
    long long totalSum = 0;
    start = high_resolution_clock::now();
    
    for (const auto& op : operations) {
        int type = get<0>(op);
        int l = get<1>(op);
        int r = get<2>(op);
        long long delta = get<3>(op);

        if (type == 0) {
            avl.updateRange(l, r, delta);
        } else {
            totalSum += avl.queryRange(l, r);
        }
    }
    
    end = high_resolution_clock::now();
    auto operationsTime = duration_cast<milliseconds>(end - start).count();

    cout << "Tiempo de operaciones: " << operationsTime << " ms" << endl;
    cout << "Checksum (suma de queries): " << totalSum << endl;
    cout << "Tiempo total: " << (constructionTime + operationsTime) << " ms" << endl;

    return 0;
}
