/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "Grafo.h"

using namespace std;

/*@ <answer>
 * O(N + M) donde N es el numero de personas y M el numero de relaciones de amistad
 @ </answer> */

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class MaximaCompConexa {
private:
    vector<bool> visit;
    int maxim;

    int dfs(const Grafo& g, int v) {
        visit[v] = true;
        int tam = 1;
        for (int w : g.ady(v)) {
            if (!visit[w])
                tam += dfs(g, w);
        }
        return tam;
    }

public:
    MaximaCompConexa(const Grafo& g) : visit(g.V(), false), maxim(0) {
        for (int i = 0; i < g.V(); i++) {
            if (!visit[i]) {
                int tam = dfs(g, i);
                maxim = std::max(maxim, tam);
            }
        }
    }

    int maximo() const {
        return maxim;
    }
};

void resuelveCaso() { // O(N + M)
    int N, M;

    std::cin >> N >> M;

    Grafo g(N); // 0....N-1
    int nodo1, nodo2;
    for (int i = 0; i < M; i++) {
        std::cin >> nodo1 >> nodo2;
        g.ponArista(nodo1 - 1, nodo2 - 1);
    }

    MaximaCompConexa mcc(g);
    std::cout << mcc.maximo() << "\n";
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}