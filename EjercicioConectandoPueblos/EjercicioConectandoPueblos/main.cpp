/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <limits.h>
#include "GrafoValorado.h"
#include "ConjuntosDisjuntos.h"
#include "PriorityQueue.h"

 /*@ <answer>
 *
 * El problema nos pide encontrar el tiempo minimo que debe de pasar para que todos los pueblos vuelvan a estar conectados
 * (si es que estan conectados) sabiendo que todas las carreteras se limpian al mismo tiempo. El problema lo hemos modelado
 * como un grafo valorado en el que los vertices P son los pueblos, las aristas C son las carreteras conectadas y bloqueadas 
 * entre pueblos cuyo valor es el tiempo que tomar limpiarlos. Para resolverlo, se ha planteado utilizar el algoritmo de Kruskal
 * que nos permite encontrar el arbol de expansion minimo que conecta todos los pueblos con el menor tiempo total posible sin
 * formar ciclos. En lugar de sumar el coste total, cada vez que se toma una arista calculamos el maximo tiempo entre este valor y
 * el tiempo de toma limpiar esa carretera.
 *
 * Coste en tiempo O(C*logC) 
 * Coste en espacio O(C) por la cola de prioridad
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

class Pueblos {
public:
    Pueblos(GrafoValorado<int>& grafo) : tiempoMax(0) { // O(C * log C)
        PriorityQueue<Arista<int>> pq(grafo.aristas());
        ConjuntosDisjuntos cj(grafo.V());
        while (!pq.empty()) {
            auto a = pq.top(); pq.pop(); // O(log C)
            int v = a.uno(), w = a.otro(v);
            if (!cj.unidos(v, w)) {
                cj.unir(v, w);
                tiempoMax = max(tiempoMax, a.valor());
                _ARM.push_back(a);
                if (_ARM.size() == grafo.V() - 1) break;
            }

        }
    }

    int ARM(int i) {
        return _ARM.size() == i;
    }

    int tiempo() {
        return tiempoMax;
    }

private:
    vector<Arista<int>> _ARM;
    int tiempoMax;
};

void resuelveCaso() {
    GrafoValorado<int> grafo(cin, 1);

    Pueblos pueblos(grafo);

    pueblos.ARM(grafo.V() - 1) ? cout << pueblos.tiempo() << "\n" : cout << "Imposible\n";
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    int nCasos;
    
    cin >> nCasos; 

    for (int i = 0; i < nCasos; i++)
        resuelveCaso();

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}