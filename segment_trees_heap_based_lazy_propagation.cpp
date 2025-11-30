// Segment Tree CON lazy propagation
#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using na    cout << "Tiempo de construccion: " << tiempo_construccion << " ms\n";
    cout << "Tiempo de updates: " << tiempo_updates << " ms\n";
    cout << "Tiempo de queries: " << tiempo_queries << " ms\n";
    cout << "Tiempo total: " << (tiempo_updates + tiempo_queries) << " ms\n";
    cout << "Suma total: " << suma_total << "\n";ce chrono;

class SegmentTreeLazy {
    vector<long long> tree, lazy;
    int n;

    void build(vector<long long>& arr, int node, int start, int end) {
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
    SegmentTreeLazy(vector<long long> arr) {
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

    cout << "=== SEGMENT TREE (con lazy propagation) ===\n";
    cout << "Tamanio: " << N << " elementos\n";
    cout << "Operaciones: " << NUM_UPDATES << " updates, " << NUM_QUERIES << " queries\n\n";

    // Crear array [0, 1, 2, ..., 999999]
    vector<long long> data(N);
    for (int i = 0; i < N; i++) {
        data[i] = i;
    }

    // Construcción
    auto inicio = high_resolution_clock::now();
    SegmentTreeLazy seg_lazy(data);
    auto fin = high_resolution_clock::now();
    int tiempo_construccion = duration_cast<milliseconds>(fin - inicio).count();

    // Updates sobre rangos de 10,000 elementos
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_UPDATES; i++) {
        int l = (i * 10007) % (N - 10000);
        int r = l + 9999;
        seg_lazy.updateRange(l, r, 10);
    }
    fin = high_resolution_clock::now();
    int tiempo_updates = duration_cast<milliseconds>(fin - inicio).count();

    // Queries sobre rangos de 50,000 elementos
    long long suma_total = 0;
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_QUERIES; i++) {
        int l = (i * 20011) % (N - 50000);
        int r = l + 49999;
        suma_total += seg_lazy.queryRange(l, r);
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

