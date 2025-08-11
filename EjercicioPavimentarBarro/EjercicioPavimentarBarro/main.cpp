/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <climits>
#include "GrafoValorado.h"
#include "ConjuntosDisjuntos.h"
#include "PriorityQueue.h"

 /*@ <answer>
 * El problema pide encontrar el minimo coste de pavimentar todas las calles necesarias para ir a cualquier par de ciudades. Para ello,
 * modelamos el problema como un grafo valorado en el que los vertices N son las ciudades y las aristas C son las calles entre ciudades
 * cuyo valor es el coste de pavimentarla. Para resolverlo, realizamos el algoritmo de kruskal que nos permite encontrar el arbol de 
 * expansion minimo sin ciclos y cuya suma de costes sea minimo.
 *
 * Coste en tiempo O(C*log C)
 * Coste en espacio adicional O(C)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;
class Pavimentar {
public:
    Pavimentar(GrafoValorado<int>& grafo) : pq(grafo.aristas()), cj(grafo.V()), coste(0) {
        while (!pq.empty()) {
            auto a = pq.top(); pq.pop();
            int v = a.uno(), w = a.otro(v);

            if (!cj.unidos(v, w)) {
                cj.unir(v, w);
                coste += a.valor();
                if (cj.num_cjtos() == 1) break;
            }
        }
    }

    bool sePuede() {
        return cj.num_cjtos() == 1;
    }

    int minCoste() {
        return coste;
    }

private:
    PriorityQueue<Arista<int>> pq;
    ConjuntosDisjuntos cj;
    int coste;

};
bool resuelveCaso() {
    GrafoValorado<int> grafo(cin, 1);

    if (!cin) return false;

    Pavimentar pavimentar(grafo);

    pavimentar.sePuede() ? cout << pavimentar.minCoste() << "\n" : cout << "Imposible\n";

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