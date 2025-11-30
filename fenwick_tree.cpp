// Fenwick Tree (Binary Indexed Tree)
#include <iostream>
#include <vector>
#include <chrono>

usi    cout << "Tiempo de construccion: " << tiempo_construccion << " ms\n";
    cout << "Tiempo de updates: " << tiempo_updates << " ms\n";
    cout << "Tiempo de queries: " << tiempo_queries << " ms\n";
    cout << "Tiempo total: " << (tiempo_updates + tiempo_queries) << " ms\n";
    cout << "Suma total: " << suma_total << "\n";mespace std;
using namespace chrono;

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
        long long suma = 0;
        i++;
        while (i > 0) {
            suma += tree[i];
            i -= i & (-i);
        }
        return suma;
    }

public:
    FenwickTree(vector<long long> data) {
        n = data.size();
        tree1.assign(n + 1, 0);
        tree2.assign(n + 1, 0);
        
        // Inicializar
        for (int i = 0; i < n; i++) {
            updateRange(i, i, data[i]);
        }
    }

    void updateRange(int l, int r, long long delta) {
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

int main() {
    int N = 1000000;
    int NUM_UPDATES = 5000;
    int NUM_QUERIES = 50000;

    cout << "=== FENWICK TREE ===\n";
    cout << "Tamanio: " << N << " elementos\n";
    cout << "Operaciones: " << NUM_UPDATES << " updates, " << NUM_QUERIES << " queries\n\n";

    // Crear array [0, 1, 2, ..., 999999]
    vector<long long> data(N);
    for (int i = 0; i < N; i++) {
        data[i] = i;
    }

    // Construcción
    auto inicio = high_resolution_clock::now();
    FenwickTree fenwick(data);
    auto fin = high_resolution_clock::now();
    int tiempo_construccion = duration_cast<milliseconds>(fin - inicio).count();

    // Updates sobre rangos de 10,000 elementos
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_UPDATES; i++) {
        int l = (i * 10007) % (N - 10000);
        int r = l + 9999;
        fenwick.updateRange(l, r, 10);
    }
    fin = high_resolution_clock::now();
    int tiempo_updates = duration_cast<milliseconds>(fin - inicio).count();

    // Queries sobre rangos de 50,000 elementos
    long long suma_total = 0;
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_QUERIES; i++) {
        int l = (i * 20011) % (N - 50000);
        int r = l + 49999;
        suma_total += fenwick.queryRange(l, r);
    }
    fin = high_resolution_clock::now();
    int tiempo_queries = duration_cast<milliseconds>(fin - inicio).count();

    cout << "Tiempo de construcción: " << tiempo_construccion << " ms\n";
    cout << "Tiempo de updates: " << tiempo_updates << " ms\n";
    cout << "Tiempo de queries: " << tiempo_queries << " ms\n";
    cout << "Tiempo total operaciones: " << (tiempo_updates + tiempo_queries) << " ms\n";
    cout << "Suma total queries: " << suma_total << "\n";

    return 0;
}
