/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "Grafo.h"
using namespace std;

/*@ <answer>
 * Tenemos que implementar el algoritmo DFS (Deep-First-Search) para
 * explora todos los nodos alcanzables desde el origen. Cada vez que
 * se marque un nodo como visitado, incrementaremos un contador que 
 * luego servira para saber si es conexo. Para determinar si es aciclico
 * comparamos si el numero de aristas es igual al numero de vertices - 1
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>


class Problema { // Recorrido en profundidad de grafos no dirigidos
private:
    Grafo g;
    std::vector<bool> visit; // visit[v] = ¿hay camino de origen a v?
    std::vector<int> ant; // ant[v] = ultimo vertice antes de llegar a v
    int origen; // vertice origen
    int nVisit = 1;

    void dfs(int v) { // O(v + a) porque cada vertice se visita una única vez y se recorre todos sus adyacentes
        visit[v] = true; // marcamos el vertice visitado
        for (int w : g.ady(v)) {
            if (!visit[w]) { // si todavía no ha sido visitado
                ant[w] = v; // guardamos ultimo vertice v antes de llegar a w
                dfs(w); // continuamos recursividad
                ++nVisit;
            }
        }
    }

    void leerGrafo(int aristas) {
        int a, b;
        for (int i = 0; i < aristas; i++) {
            std::cin >> a >> b;
            g.ponArista(a, b); // O(1)
        }
    }

    bool conexo() {
        return nVisit == g.V();
    }

    bool aciclico() {
        return conexo() && g.A() == g.V() - 1;
    }
public:
    Problema(int vertices, int aristas) : g(vertices), visit(g.V(), false), ant(g.V()), origen(0) {
        leerGrafo(aristas);
        dfs(origen);
    }

    bool libre() {
        return aciclico();
    }
};

bool resuelveCaso() {
    int vertices, aristas;
    std::cin >> vertices;

    if (!std::cin)  // fin de la entrada
        return false;

    std::cin >> aristas;

    Problema p(vertices, aristas);

    if (p.libre())
        std::cout << "SI\n";
    else
        std::cout << "NO\n";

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