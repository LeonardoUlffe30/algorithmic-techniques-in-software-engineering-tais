/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "Dijkstra.h"

 /*@ <answer>
 * Construimos el grafo con N (vertices) siendo el numero de paginas y M (aristas) siendo el
 * tiempo que tarda de ir de una pagina a otra. Aplicamos el algoritmo de Dijkstra para ver el
 * coste minimo de un nodo origen a un nodo destino siempre y cuando exista camino.
 * Coste M * log N donde M son el tiempo de ir una pagina a otra y N son el numero de paginas
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

bool resuelveCaso() {
    int N, M;

    std::cin >> N;

    if (N == 0)
        return false;

    DigrafoValorado<int> digrafo(N);
    std::vector<int> v;

    int valor;
    for (int i = 0; i < N; i++) {
        std::cin >> valor;
        v.push_back(valor);
    }

    std::cin >> M;
    int nodo1, nodo2;
    for (int i = 0; i < M; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        digrafo.ponArista({ nodo1 - 1, nodo2 - 1, valor + v[nodo1 - 1]});
    }

    Dijkstra<int> dij(digrafo, 0);

    if (dij.hayCamino(N - 1))
        std::cout << dij.distancia(N - 1) + v[N - 1] << "\n";
    else
        std::cout << "IMPOSIBLE\n";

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