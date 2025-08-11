/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <queue>
#include <climits>
#include "Grafo.h"

using namespace std;

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.
 3BFS
 O(3(|V| + |A|))
 MIN O(|V|)

 Entonces O(|V| + |A|)
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

const int INF = INT_MAX;

class CaminoMasCorto {
private:
    std::vector<bool> visit;
    std::vector<int> ant;
    std::vector<int> dist;
    int s;

public:
    CaminoMasCorto(Grafo const& g, int s) : visit(g.V(), false), ant(g.V()), dist(g.V()), s(s) {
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

    void bfs(Grafo const& g) {
        std::queue<int> q;
        dist[s] = 0; visit[s] = true;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int w : g.ady(v)) {
                if (!visit[w]) {
                    ant[w] = v;
                    dist[w] = dist[v] + 1;
                    visit[w] = true;
                    q.push(w);
                }
            }
        }
    }
};

bool resuelveCaso() {
    int nIntersecciones, cTramos, interA, interL, interT;

    std::cin >> nIntersecciones;

    if (!std::cin)
        return false;

    std::cin >> cTramos >> interA >> interL >> interT;

    int nodo1, nodo2;

    Grafo g(nIntersecciones);

    for (int i = 0; i < cTramos; ++i) {
        int nodo1, nodo2;
        cin >> nodo1 >> nodo2;
        g.ponArista(nodo1 - 1, nodo2 - 1); // Ajustamos a 0-indexado
    }
    
    CaminoMasCorto cmc(g, interA - 1);
    CaminoMasCorto cmc1(g, interL - 1);
    CaminoMasCorto cmc2(g, interT - 1);

    // Buscar el mínimo costo total para un punto de encuentro E
    int minCosto = INF;
    for (int i = 0; i < nIntersecciones; ++i) {
        if (cmc.distancia(i) < INF && cmc1.distancia(i) < INF && cmc2.distancia(i) < INF) {
            int costoTotal = cmc.distancia(i) + cmc1.distancia(i) + cmc2.distancia(i);
            minCosto = min(minCosto, costoTotal);
        }
    }

    // Imprimir el mínimo costo
    cout << minCosto << "\n";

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