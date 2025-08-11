/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "Digrafo.h"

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

class Tablero {
private:
    std::vector<bool> visit;
    std::vector<int> distancia;
    std::queue<int> cola;
    int k;

    int bfs(const Digrafo& g, int origen, int destino) {
        visit[origen] = true;
        distancia[origen] = 0;
        cola.push(origen);

        while (!cola.empty()) {
            int v = cola.front();
            cola.pop();
            for (int i = 1; i <= k; i++) { // k valores del dado
                int w = v + i;
                if (w > destino) w = destino;
                if (!g.ady(w).empty()) w = g.ady(w)[0]; // si hay serpiente o escalera
                if (!visit[w]) {
                    visit[w] = true;
                    distancia[w] = distancia[v] + 1;
                    if (w == destino) return distancia[w];
                    else cola.push(w);
                }
            }
        }
    }
public:
    Tablero(const Digrafo& g, int k) : visit(g.V(), false), distancia(g.V(), 0) {
        this->k = k;
        std::cout << bfs(g, 0, g.V() - 1) << "\n";
    }
};

bool resuelveCaso() {
    int N, K, S, E;

    std::cin >> N >> K >> S >> E;

    if (N == 0 && K == 0 && S == 0 && E == 0)
        return false;

    Digrafo g(N * N);

    int nodo1, nodo2;
    for (int i = 0; i < S; i++) {
        std::cin >> nodo1 >> nodo2;
        g.ponArista(nodo1 - 1, nodo2 - 1);
    }
    
    for (int i = 0; i < E; i++) {
        std::cin >> nodo1 >> nodo2;
        g.ponArista(nodo1 - 1, nodo2 - 1);
    }

    Tablero tablero(g, K);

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