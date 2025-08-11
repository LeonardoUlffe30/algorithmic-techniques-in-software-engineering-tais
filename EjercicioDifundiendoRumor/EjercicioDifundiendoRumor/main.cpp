/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <climits>
#include "Grafo.h"

 /*@ <answer>
 *
 * El problema nos pide encontrar la menor cantidad de oro a gastar para difundir el rumor a todos los personajes (N) habiendo
 * algunas amistades (M) entre ellos y cada uno de los personajes exige una cantidad de oro para difundirlo. El problema lo hemos 
 * modelado como un grafo en el que los vertices N son los personajes y las aristas M son las amistades entre dos personajes
 * Para resolverlo, se ha realizado un recorrido en profundidad DFS para llegar a todos los amigos a partir de uno y calcular la
 * minima cantidad de oro de dicha componente consultando el vector de oro de cada personaje.
 *
 * Coste en tiempo O(N + M)
 * Coste en espacio O(N) por el vector de oro exigido por cada personaje
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

class Rumor {
public:
    Rumor(Grafo& grafo, vector<int>& oro) : visit(grafo.V(), false), cantOro(0), oro(oro) { // O(C * log C)
        
        for (int i = 0; i < grafo.V(); i++) { // O(V * (V+A))
            if (!visit[i]) {
                visit[i] = true;
                if (grafo.ady(i).size() == 0) cantOro += oro[i];
                else {
                    int minOro = oro[i];
                    cantOro += dfs(grafo, i, minOro); // O(V + A)
                }
            }
        }
    }

    int dfs(Grafo& grafo, int i, int& minOro) {
        for (auto a : grafo.ady(i)) {
            if (!visit[a]) {
                visit[a] = true;
                minOro = min(minOro, oro[a]);
                dfs(grafo, a, minOro);
            }
        }

        return minOro;
    }

    int soborno() {
        return cantOro;
    }

private:
    vector<bool> visit;
    vector<int>& oro;
    int cantOro;
};

bool resuelveCaso() {
    int N, M;

    cin >> N >> M;

    if (!cin) return false;

    vector<int> oro(N);
    Grafo grafo(N);
    for (int i = 0; i < N; i++) 
        cin >> oro[i];

    int a, b;
    for (int i = 0; i < M; i++) {
        cin >> a >> b;
        grafo.ponArista(a - 1, b - 1);
    }

    Rumor rumor(grafo, oro);

    cout << rumor.soborno() << "\n";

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