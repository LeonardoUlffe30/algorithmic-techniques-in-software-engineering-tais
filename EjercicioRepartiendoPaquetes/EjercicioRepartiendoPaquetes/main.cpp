/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <limits>
#include <queue>
#include "DigrafoValorado.h"
#include "IndexPQ.h"

 /*@ <answer>
 * Coste (C * log N) donde C es el numero de conexiones entre casas (aristas) y 
 * N el numero de casas (vertices)
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

class Dijkstra {
public:
    Dijkstra(DigrafoValorado<int> const& g, int orig) : origen(orig), // modificar para minimo de longitud
        dist(g.V(), INF), pq(g.V()) {
        dist[origen] = 0;
        pq.push(origen, 0);
        while (!pq.empty()) {
            int v = pq.top().elem; pq.pop();
            for (auto a : g.ady(v))
                relajar(a);
        }
    }

    bool hayCamino(int v) const { return dist[v] != INF; }
    int distancia(int v) const { 
        return (dist[v] == INF) ? -1 : dist[v];
    }
private:
    const int INF = std::numeric_limits<int>::max();
    int origen;
    std::vector<int> dist;
    IndexPQ<int> pq;
    void relajar(AristaDirigida<int> a) {
        int v = a.desde(), w = a.hasta();
        if (dist[w] > dist[v] + a.valor()) {
            dist[w] = dist[v] + a.valor();
            pq.update(w, dist[w]);
        }
    }
};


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
    }

    int origen, nDestinos, destino;
    std::cin >> origen >> nDestinos;
    Dijkstra ida(digrafo, origen - 1), vuelta(digrafo.inverso(), origen - 1);

    int sumTotal = 0;
    while (nDestinos--) {
        std::cin >> destino;
        if (sumTotal != -1) {
            int sumIda = ida.distancia(destino - 1), sumVuelta = vuelta.distancia(destino - 1);
            if (sumIda == -1 || sumVuelta == -1) sumTotal = -1;
            else sumTotal += sumIda + sumVuelta;
        }
    }
    if (sumTotal == -1) std::cout << "Imposible\n";
    else std::cout << sumTotal << '\n';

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