/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "DigrafoValorado.h"
#include "Dijkstra.h"
#include "tuple"

 /*@ <answer>
 * Coste (C * log N) donde C es el numero de calles entre interseccion y N el numero
 * de intersecciones
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

class CaminoMasCorto {
private:
    std::vector<bool> visit;
    std::vector<int> ant;
    std::vector<int> dist;
    int s;

    void bfs(DigrafoValorado<int> const& g) {
        std::queue<int> q;
        dist[s] = 0; visit[s] = true;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (auto w : g.ady(v)) {
                if (!visit[w.hasta()]) {
                    ant[w.hasta()] = v;
                    dist[w.hasta()] = dist[v] + 1;
                    visit[w.hasta()] = true;
                    q.push(w.hasta());
                }
            }
        }
    }
public:
    CaminoMasCorto(DigrafoValorado<int> const& g, int s) : visit(g.V(), false), ant(g.V()), dist(g.V()), s(s) {
        bfs(g);
    }

    // ¿Hay camino del origen a v?
    bool hayCamino(int v) const {
        return visit[v];
    }

    // numero de aristas entre s y v
    int distancia(int v) const {
        return dist[v];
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
        digrafo.ponArista({ nodo2 - 1, nodo1 - 1, valor });
    }

    int K;
    std::cin >> K;

    for (int i = 0; i < K; i++) {
        std::cin >> nodo1 >> nodo2;

        Dijkstra<int> dij(digrafo, nodo1 - 1);
        CaminoMasCorto cmc(digrafo, nodo1 - 1);

        if (dij.hayCamino(nodo2 - 1)) {
            std::cout << dij.distancia(nodo2 - 1) << " ";
            if (cmc.distancia(nodo2 - 1) == dij.numAristas(nodo2 - 1))
                std::cout << "SI";
            else
                std::cout << "NO";
        }
        else
            std::cout << "SIN CAMINO";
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