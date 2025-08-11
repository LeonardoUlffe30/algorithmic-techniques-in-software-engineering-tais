/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <climits>
#include <algorithm>
#include <queue>

 /*@ <answer>
 *
 * costos(i,j) = costo mínimo desde la i hasta la j
 *
 * costos(i, j) = min(costos(i, j), costos(i,k) + costos(k,j)) siendo i + 1 <= k < j
 *
 * Coste en tiempo O(N^2 * K)
 * Coste en espacio adicional O(1)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

struct Bateria {
    int id;
    int tiempo;
    int capacidad;
};

bool operator<(const Bateria& a, const Bateria& b) { // a es elemento existente y b se compara con a para determinar su prioridad
    if (a.tiempo == b.tiempo)
        return b.id < a.id;
    return b.tiempo < a.tiempo;
}

void resolver(priority_queue<Bateria>& pq, vector<Bateria>& repuestos, int Z, int T) {
    int acceso = 0;
    while (!pq.empty() && pq.top().tiempo <= T) {
        Bateria b = pq.top(); pq.pop();
        if (b.capacidad - Z > 0) {
            b.capacidad -= Z;
            b.tiempo += b.capacidad;
            pq.push(b);
        }
        else {
            if (acceso < repuestos.size()) {
                pq.push({repuestos[acceso].id, repuestos[acceso].tiempo + b.tiempo, repuestos[acceso].capacidad});
                acceso++;
            }
        }
    }
}

bool resuelveCaso() {
    int B;

    cin >> B;

    if (!cin) return false;

    priority_queue<Bateria> pq;

    int valor;
    for (int i = 0; i < B; i++) {
        cin >> valor;
        pq.push({i + 1, valor, valor });
    }

    int R;
    cin >> R;
    vector<Bateria> repuestos(R);

    for (int i = 0; i < R; i++) {
        cin >> valor;
        repuestos[i] = { i + 1 + B, valor, valor };
    }

    int Z, T;
    cin >> Z >> T;

    resolver(pq, repuestos, Z, T);

    if (pq.size() == B) cout << "CORRECTO\n";
    else if (pq.size() > 0) cout << "FALLO EN EL SISTEMA\n";
    else cout << "ABANDONEN INMEDIATAMENTE LA BASE\n";

    while (!pq.empty()) {
        cout << pq.top().id << " " << pq.top().tiempo << "\n";
        pq.pop();
    }
    cout << "---\n";

    return true;
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (resuelveCaso());

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}