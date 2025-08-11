/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <deque>
#include "Digrafo.h"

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

class CicloDirigido {
private:
    vector<bool> visit; // visit[v] = ¿se ha alcanzado a v en el dfs?
    vector<int> ant; // ant[v] = vertice anterior en el camino a v
    vector<bool> apilado; // apilado[v] = ¿esta el vertice v en la pila?
    deque<int> _orden; // ciclo dirigido (vacio si no existe)
    bool hayCiclo; 

    void dfs(Digrafo const& g, int v) {
        apilado[v] = true;
        visit[v] = true;
        for (int w : g.ady(v)) {
            if (hayCiclo)
                return;
            if (!visit[w]) {
                ant[w] = v; dfs(g, w);
            }
            else if (apilado[w]) {
                hayCiclo = true;
            }
        }
        _orden.push_front(v);
        apilado[v] = false;
    }

public:
    CicloDirigido(Digrafo const& g) : visit(g.V(), false), ant(g.V()), apilado(g.V(), false), hayCiclo(false) {
        for (int v = 0; v < g.V(); ++v) {
            if (!visit[v])
                dfs(g, v);
        }
    }

    bool ciclo() const {
        return hayCiclo;
    }

    deque<int> const& orden() const {
        return _orden;
    }
};
bool resuelveCaso() {
    int N, M;

    std::cin >> N >> M;

    if (!std::cin)
        return false;

    Digrafo g(N);

    int nodo1, nodo2;
    for (int i = 0; i < M; i++) {
        std::cin >> nodo1 >> nodo2;
        g.ponArista(nodo1 - 1, nodo2 - 1);
    }

    CicloDirigido cd(g);

    if (!cd.ciclo()) {
        for (int elem : cd.orden()) {
            std::cout << elem + 1 << " ";
        }
        std::cout << "\n";
    }
    else {
        std::cout << "Imposible\n";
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