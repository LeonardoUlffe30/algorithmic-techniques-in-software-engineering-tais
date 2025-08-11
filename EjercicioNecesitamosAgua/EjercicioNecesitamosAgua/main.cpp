/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include "DigrafoValorado.h"
#include "Dijkstra.h"
#include "PriorityQueue.h"

 /*@ <answer>
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;
struct Ventaja {
    int64_t puebloP1; // pueblo planta 1
    int64_t puebloP2; // pueblo planta 2
};

bool operator>(const Ventaja& a, const Ventaja& b) { // De mayor a menor ventaja de P2 sobre P1
    return (a.puebloP1 - a.puebloP2) > (b.puebloP1 - b.puebloP2);
}

int64_t resolver(const DigrafoValorado<int64_t>& g, const int N) {
    Dijkstra<int64_t> p1(g, 0);
    Dijkstra<int64_t> p2(g, g.V() - 1);
    
    int64_t sum = 0;

    PriorityQueue<Ventaja, greater<Ventaja>> pq;
    for (int i = 1; i < g.V()-1; i++) { // 6 - 2 plantas y 4 pueblos -> [1..
        pq.push({ p1.distancia(i), p2.distancia(i) });
    }

    while (!pq.empty()) {
        if (pq.size() > (g.V()-2) / 2) {
            sum += pq.top().puebloP2;
        }
        else {
            sum += pq.top().puebloP1;
        }
        pq.pop();
    }

    return sum * 2;
}

bool resuelveCaso() {
    int N, M;

    std::cin >> N >> M;

    if (!std::cin)
        return false;

    int nodo1, nodo2;
    int64_t valor;
    DigrafoValorado<int64_t> g(N);
    for (int i = 0; i < M; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        g.ponArista({ nodo1 - 1, nodo2 - 1, valor });
        g.ponArista({ nodo2 - 1, nodo1 - 1, valor });
    }

    std::cout << resolver(g, N) << endl;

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