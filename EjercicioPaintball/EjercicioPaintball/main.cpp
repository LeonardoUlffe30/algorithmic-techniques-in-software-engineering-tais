/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include "Grafo.h"
#include <queue>

 /*@ <answer>
 *
 * El problema nos pide verificar si se pueden crear dos grupos que se separe en dos grupos (azul y rojo)
 * a los amigos considerando que en cada grupo no haya rivalidades entre ellos. Para esto, podemos tratarlo como
 * un grafo bipartido en el que los nodos (V) son los amigos y las aristas (A) son las rivalidades. Para ello creamos un grafo
 * con los datos de entrada y realizamos un recorrido en anchura BFS en el que en un vector a cada nodo le asignamos
 * un valor de 0 (equipo rojo) o 1 (equipo azul). Si nos encontramos que el nodo que esta siendo explorado y su adyacente
 * presentan un mismo valor en el vector, entonces el grafo no es bipartido, es decir, no es posible separarlo en dos grupos
 *
 * Coste en tiempo O(V + A) 
 * Coste en espacio O(V) 
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

class Equipos {
public:
    Equipos(Grafo const& g) :visit(g.V(), false), equipo(g.V(), -1), bipartito(true) {
        int v = 0;
        while (v < g.V() && bipartito) { // O(V)
            if (equipo[v] == -1) {
                bipartito = bfs(g, v); // O(V + A)
            }
            v++;
        }
    }
    bool existe() const {
        return bipartito;
    }
private:
    vector<bool> visit;
    vector<int> equipo;
    bool bipartito;
    bool bfs(Grafo const& g, int v) {
        queue<int> q;
        visit[v] = true;
        q.push(v);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int w : g.ady(v)) {
                if (equipo[w] == -1) {
                    equipo[w] = 1 - equipo[v];
                    q.push(w);
                }
                else if (equipo[w] == equipo[v])
                    return false;
            }
        }
        return true;
    }
};

bool resuelveCaso() {
    Grafo grafo(cin, 1);

    if(!cin) return false;

    Equipos equipos(grafo);

    equipos.existe() ? cout << "SI\n" : cout << "NO\n";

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