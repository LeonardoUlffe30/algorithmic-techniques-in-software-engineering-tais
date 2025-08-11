/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <queue>
#include "Grafo.h"

using namespace std;

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class CaminoMasCorto {
private:
    std::vector<bool> visit;
    std::vector<int> dist;
    int s; // origen

    // O(10, 000 + 30, 0000) constante
    // si generalizamos con D digitos, el orden sería exponencial O(10^D)
    int bfs(const Grafo& g, const int campo) { // breath-first-search 
        std::queue<int> q;
        int cont = 1;
        dist[s] = 0; visit[s] = true;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int w : g.ady(v)) {
                if (!visit[w] && dist[v] < campo) {
                    cont++; 
                    dist[w] = dist[v] + 1;
                    visit[w] = true;
                    q.push(w);
                }
            }
        }
        return g.V() - cont;
    }

public:
    CaminoMasCorto(const Grafo& g, int s, int campo) : visit(g.V(), false), dist(g.V()), s(s) {
        std::cout << bfs(g, campo) << "\n";
    }

    bool hayCamino(int v) const {
        return visit[v];
    }

    int distancia(int v) const {
        return dist[v];
    }
};

bool resuelveCaso() {
    int N, C;

    std::cin >> N;

    if (!std::cin)
        return false;

    std::cin >> C;

    Grafo g(N);

    int nodo1, nodo2;
    for (int i = 0; i < C; i++) {
        std::cin >> nodo1 >> nodo2;
        g.ponArista(nodo1 - 1, nodo2 - 1);
    }

    int consultas, nodoIni, campo;
    std::cin >> consultas;
    for (int i = 0; i < consultas; i++) {
        std::cin >> nodoIni >> campo;
        CaminoMasCorto cmc(g, nodoIni - 1, campo);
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