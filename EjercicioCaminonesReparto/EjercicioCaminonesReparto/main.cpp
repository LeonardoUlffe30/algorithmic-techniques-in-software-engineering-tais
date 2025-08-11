/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "GrafoValorado.h"

using namespace std;

/*@ <answer>
 * Construimos el digrafo de N=100 vertices (0..99) y las aristas según el numero
 * de serpientes y escaleras exista.
 * Luego hacemos un recorrido en anchura con el objetivo de hallar el numero
 * de pasos minimos para llegar a la meta (vertice 99). En dicho recorrido
 * evaluamos para cada tirada del dado si cae en una serpiente, escalera o si
 * llega a la meta
 * Coste (V + A)
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Camiones {
private:
    vector<bool> visit;
    int origen;
    int destino;
    int umbral;
    void dfs(GrafoValorado<int>& gv, int origen) {
        visit[origen] = true;
        for (auto a : gv.ady(origen)) {
            if (a.valor() >= umbral) {
                int w = a.otro(origen);
                if (!visit[w])
                    dfs(gv, w);
            }
        }
    }
public:
    Camiones(GrafoValorado<int>& gv, int origen, int destino, int umbral) : visit(gv.V(), false) {
        this->origen = origen;
        this->destino = destino;
        this->umbral = umbral;
        dfs(gv, origen);
    }

    bool visitado(int v) const {
        return visit[v];
    }
};

bool resuelveCaso() {
    int V, E;

    std::cin >> V >> E;

    if (!std::cin)
        return false;

    GrafoValorado<int> gv(V);

    int nodo1, nodo2, valor;
    for (int i = 0; i < E; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        gv.ponArista({ nodo1 - 1, nodo2 - 1, valor });
    }

    int K;
    std::cin >> K;

    for (int i = 0; i < K; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        Camiones cm(gv, nodo1 - 1, nodo2 - 1, valor);
        if (cm.visitado(nodo2 - 1)) std::cout << "SI";
        else std::cout << "NO";
        std::cout << "\n";
    }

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