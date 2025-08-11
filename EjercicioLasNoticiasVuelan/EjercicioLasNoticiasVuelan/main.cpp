/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "Grafo.h"

using namespace std;

/*@ <answer>
 * Utilizamos la cola de prioridad de índices que justamente nos ayuda a modificar la
 * prioridad de un elemento referenciandolo con el indice y de manera más eficiente.
 * Para esta cola, implementamos el ComparadorAudiencia segun el criterio de más espectadores.
 * Luego utilizamos una cola de prioridad de maximos para la salida que tiene como tipo la
 * estructura Sol
 * O(nActualizaciones * log n)
 @ </answer> */

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Noticias {
private:
    std::vector<bool> visit; // para evaluar si ya hemos visitado un vertice para no volver entrar en la recursividad
    std::vector<int> componentes; // agrupa los vertices conectados a una misma componente conexa
    std::vector<int> tamanio; // tamanio de vertices alcanzables desde uno en particular
    int nComp;

    int conectados(const Grafo& g, int v) {
        int f = 1;
        
        componentes[v] = nComp;
        if(g.ady(v).size() != 0) {
            for (int i = 0; i < g.ady(v).size(); i++) {
                if (!visit[g.ady(v)[i]]) {
                    visit[g.ady(v)[i]] = true;
                    componentes[g.ady(v)[i]] = nComp; // asigna el vertice adyacente al numero de la componente
                    f += conectados(g, g.ady(v)[i]);
                }
            }
        }
        return f;
    }

public:
    Noticias(const Grafo & g) : visit(g.V(), false), componentes(g.V(), nComp = 0){
        for (int i = 0; i < g.V(); i++) {
            if (!visit[i]) {
                visit[i] = true;
                tamanio.push_back(conectados(g, i));
                nComp++;
            }
        }
    }

    int cantConectados(int v) {
        // obtiene el numero de la componente de dicho vertice y luego el tamanio de nodos alcanzables. 
        return tamanio[componentes[v]]; 
    }
};

bool resuelveCaso() {
    int N, M;

    std::cin >> N;

    if (!std::cin)
        return false;

    std::cin >> M;

    int nUsuarios, nodo1, nodo2;
    Grafo g(N);
    for (int i = 0; i < M; i++) {
        std::cin >> nUsuarios;
        if (nUsuarios != 0) {
            std::cin >> nodo1;
            for(int j = 1; j < nUsuarios; j++) {
                std::cin >> nodo2;
                g.ponArista(nodo1 - 1, nodo2 - 1);
                nodo1 = nodo2;
            }
        }
    }

    Noticias a(g);

    for (int i = 0; i < g.V(); i++) {
        std::cout << a.cantConectados(i) << " ";
    }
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