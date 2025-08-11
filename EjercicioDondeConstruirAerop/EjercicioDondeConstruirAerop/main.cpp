/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "ConjuntosDisjuntos.h"
#include "PriorityQueue.h"
#include "GrafoValorado.h"

 /*@ <answer>
  @ </answer> */


  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

int kruskal(const GrafoValorado<int>& g, int A, int N, int& aeropuertos) {
    int coste_total = 0;
    PriorityQueue<Arista<int>> pq(g.aristas());
    ConjuntosDisjuntos cjtos(g.V());
    while (!pq.empty()) {
        Arista<int> arista = pq.top(); pq.pop();
        int u = arista.uno(), v = arista.otro(u);
        int coste_carretera = arista.valor();

        if (!cjtos.unidos(u, v)) {
            if (coste_carretera + A < A*2) {
                cjtos.unir(u, v);  
                coste_total += coste_carretera;
                aeropuertos--;  // Reducimos el número de aeropuertos porque conectamos dos componentes
            }
        }
    }
    return coste_total + aeropuertos * A;
}

bool resuelveCaso() {
    int N, M, A;

    std::cin >> N >> M >> A;

    if (!std::cin)
        return false;

    GrafoValorado<int> grafo(N);

    int nodo1, nodo2, valor;
    for (int i = 0; i < M; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        grafo.ponArista({ nodo1 - 1, nodo2 - 1, valor });
    }
    
    int aeropuertos = N;

    // todos los nodos empiezan con un aeropuerto cada uno que se va reduciendo a medida que se conectan mediante carretera entre dos pueblos
    std::cout << kruskal(grafo, A, N, aeropuertos) << " " << aeropuertos << std::endl;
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