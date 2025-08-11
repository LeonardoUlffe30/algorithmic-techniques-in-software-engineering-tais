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
 * Para resolver el problema, primero construimos el grafo dirigido en el  que los vertices son las instrucciones (L + 1) y 
 * las aristas son el numero de instrucciones más el numero de condiciones.
 * Para determinar si termina o no, hacemos un recorrido en profundidad y evaluamos si hay ciclo. En caso exista ciclo, 
 * dejamos que siga el recorrido para ver si llega a visitar la ultima instruccion L + 1.
 * Coste del problema: como las aristas, que son el numero de instrucciones mas el numero de condiciones, es mayor que el 
 * numero de vertices. Entonces, el coste viene acotado por O(n° instrucciones + n° condicionales)
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Necromicon {
private:
    vector<bool> visit;
    vector<int> ant;
    vector<bool> apilado;
    bool hayCiclo;

    void dfs(Digrafo const& g, int v) { 
        apilado[v] = true;
        visit[v] = true;
        for (int w : g.ady(v)) {
            if (!visit[w]) {
                ant[w] = v;
                dfs(g, w);
            }
            else if (apilado[w]) {
                hayCiclo = true; // Detectamos el ciclo
            }
        }
        apilado[v] = false;
    }

public:
    Necromicon(const Digrafo& g) : visit(g.V(), false), ant(g.V()), apilado(g.V(), false), hayCiclo(false) {
        dfs(g, 0); // Empieza en la primera instrucción (índice 0)
    }

    bool visitado(int v) {
        return visit[v];
    }

    bool ciclo() {
        return hayCiclo;
    }

};

bool resuelveCaso() {
    int L;

    std::cin >> L;

    if (!std::cin)
        return false;


    Digrafo g(L + 1);

    char inst;
    int saltoInst;
    for (int i = 0; i < L; i++) {
        std::cin >> inst;
        switch (inst) {
        case 'A':
            g.ponArista(i, i + 1);
            break;        
        case 'J':
            std::cin >> saltoInst;
            g.ponArista(i, saltoInst - 1);
            break;
        case 'C':
            std::cin >> saltoInst;
            g.ponArista(i, saltoInst - 1);
            g.ponArista(i, i + 1);
            break;
        }
    }

    Necromicon necromicon(g);

    if (!necromicon.visitado(g.V() - 1)) {
        std::cout << "NUNCA";
    }
    else if (necromicon.ciclo())
        std::cout << "A VECES";
    else
        std::cout << "SIEMPRE";

    std::cout << "\n";   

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