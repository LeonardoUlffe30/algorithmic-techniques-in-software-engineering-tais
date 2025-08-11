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
 * El problema pide encontrar la autonomia minima del coche para trasladarse entre cualquier par de ciudades. Dicho
 * problema lo modelamos como un grafo valorado en el que los vertices son las N ciudades y las aristas son las carreteras
 * entre ciudades cuyo valor es un longitud. Para resolverlo, aplicamos el algoritmo de kruskal que nos permite hallar el
 * arbol de expansion minimo evitando ciclos y ahí podemos calcular el maximo valor
 *
 * Coste en tiempo O(M*log M)
 * Coste en espacio adicional O(M)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

int autonomia(GrafoValorado<int>& grafo) {
    PriorityQueue<Arista<int>> pq(grafo.aristas());
    ConjuntosDisjuntos cj(grafo.V());
    int maximo = 0;
    while (!pq.empty()) {
        auto a = pq.top(); pq.pop();
        int v = a.uno(), w = a.otro(v);
    
        if (!cj.unidos(v, w)) {
            cj.unir(v, w);
            maximo = max(maximo, a.valor());
            if (cj.num_cjtos() == 1) break;
        }
    }
    return cj.num_cjtos() == 1 ? maximo : -1;
}

bool resuelveCaso() {
    GrafoValorado<int> grafo(cin, 1);

    if (!cin) return false;

    int maximo = autonomia(grafo);
    maximo != -1 ? cout << maximo << "\n" : cout << "Imposible\n";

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