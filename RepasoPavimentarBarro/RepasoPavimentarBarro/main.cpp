/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "ARMKruskal.h"

 /*@ <answer>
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

    GrafoValorado<int> grafo(N);

    int nodo1, nodo2, valor;
    for (int i = 0; i < C; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        grafo.ponArista({ nodo1 - 1, nodo2 - 1, valor });
    }

    ARM_Kruskal<int> arm(grafo);

    if (arm.ARM().size() == grafo.V() - 1) std::cout << arm.costeARM() << "\n";
    else std::cout << "IMPOSIBLE\n";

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