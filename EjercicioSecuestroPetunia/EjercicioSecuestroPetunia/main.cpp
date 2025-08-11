/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "Dijkstra.h"

 /*@ <answer>
 * Coste (B * C * log P) donde C es el numero de carreteras entre pueblos y P el numero de pueblos
 * y B el numero de pueblos que contienen Borriquin que consultaré
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

bool resuelveCaso() {
    int D, P, C; // distancia, pueblos, carreteras

    std::cin >> D >> P >> C;

    if (!std::cin)
        return false;

    DigrafoValorado<int> digrafo(P);

    int nodo1, nodo2, valor;
    for (int i = 0; i < C; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        digrafo.ponArista({ nodo1 - 1, nodo2 - 1, valor });
        digrafo.ponArista({ nodo2 - 1, nodo1 - 1, valor });
    }

    int B; // borriquin
    std::cin >> B;

    int sum = 0;
    std::vector<int> v;
    for (int i = 0; i < B; i++) {
        std::cin >> valor;
        v.push_back(valor - 1);
    }
    Dijkstra<int> dij(digrafo, v, D);
    sum = dij.suma();

    std::cout << sum << "\n";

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