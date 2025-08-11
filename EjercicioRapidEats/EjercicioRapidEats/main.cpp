/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "Dijkstra.h"

 /*@ <answer>
 * Coste O(K * A * log V) K consultas y en cada una de ellas buscamos el coste minimo desde un origen a un destino
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

bool resuelveCaso() {
    int N, C;

    std::cin >> N >> C;

    if (!std::cin)
        return false;

    DigrafoValorado<int> digrafo(N);

    int nodo1, nodo2, valor;
    for (int i = 0; i < C; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        digrafo.ponArista({ nodo1 - 1, nodo2 - 1, valor });
        digrafo.ponArista({ nodo2 - 1, nodo1 - 1, valor });
    }

    int K;
    std::cin >> K;
    for (int i = 0; i < K; i++) {
        std::cin >> nodo1 >> nodo2;
        Dijkstra<int> dij(digrafo, nodo1 - 1);
        if (dij.hayCamino(nodo2 - 1)) {
            std::cout << dij.distancia(nodo2 - 1) << ": ";
            for (auto a : dij.camino(nodo2 - 1)) {
                std::cout << a.desde() + 1 << " -> ";
            }
            std::cout << nodo2;
        }
        else
            std::cout << "NO LLEGA";

        std::cout << "\n";
    }
    std::cout << "---\n";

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