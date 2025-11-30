// Fuerza Bruta - Arreglo simple
#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace chrono;

class FuerzaBruta {
    vector<long long> arr;
public:
    FuerzaBruta(vector<long long> data) {
        arr = data;
    }

    void updateRange(int l, int r, long long delta) {
        for (int i = l; i <= r; i++) {
            arr[i] += delta;
        }
    }

    long long queryRange(int l, int r) {
        long long suma = 0;
        for (int i = l; i <= r; i++) {
            suma += arr[i];
        }
        return suma;
    }
};

int main() {
    int N = 1000000;
    int NUM_UPDATES = 5000;
    int NUM_QUERIES = 50000;

    cout << "=== FUERZA BRUTA ===\n";
    cout << "Tamanio del array: " << N << " elementos\n";
    cout << "Operaciones: " << NUM_UPDATES << " actualizaciones, " << NUM_QUERIES << " consultas\n";
    cout << "Tamano de rango: 10,000 elementos (updates), 50,000 elementos (queries)\n\n";

    // Crear array [0, 1, 2, ..., 9999999]
    vector<long long> data(N);
    for (int i = 0; i < N; i++) {
        data[i] = i;
    }

    // Construcción
    auto inicio = high_resolution_clock::now();
    FuerzaBruta fb(data);
    auto fin = high_resolution_clock::now();
    int tiempo_construccion = duration_cast<milliseconds>(fin - inicio).count();

    // 5,000 UPDATES: cada uno sobre 10,000 elementos (rango MEDIANO)
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_UPDATES; i++) {
        int l = (i * 10007) % (N - 10000);  // 10007 es primo
        int r = l + 9999;  // 10,000 elementos
        fb.updateRange(l, r, 10);
    }
    fin = high_resolution_clock::now();
    int tiempo_updates = duration_cast<milliseconds>(fin - inicio).count();

    // 50,000 QUERIES: cada una sobre 50,000 elementos (rango GRANDE - castiga Fuerza Bruta)
    long long suma_total = 0;
    inicio = high_resolution_clock::now();
    for (int i = 0; i < NUM_QUERIES; i++) {
        int l = (i * 20011) % (N - 50000);  // 20011 es primo
        int r = l + 49999;  // 50,000 elementos
        suma_total += fb.queryRange(l, r);
    }
    fin = high_resolution_clock::now();
    int tiempo_queries = duration_cast<milliseconds>(fin - inicio).count();

    cout << "Tiempo de construccion: " << tiempo_construccion << " ms\n";
    cout << "Tiempo de updates: " << tiempo_updates << " ms\n";
    cout << "Tiempo de queries: " << tiempo_queries << " ms\n";
    cout << "Tiempo total: " << (tiempo_updates + tiempo_queries) << " ms\n";
    cout << "Suma total: " << suma_total << "\n";

    return 0;
}
