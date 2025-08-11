/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "ARMKruskal.h"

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

using namespace std;

bool resuelveCaso() {
    int I, P;

    std::cin >> I >> P;

    if (!std::cin)
        return false;

    GrafoValorado<int> gv(I);

    int nodo1, nodo2, valor;
    for (int i = 0; i < P; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        gv.ponArista({ nodo1 - 1, nodo2 - 1, valor });
    }

    ARM_Kruskal<int> arm(gv);
    if (arm.ARM().size() == gv.V() - 1) std::cout << arm.costeARM() << "\n";
    else std::cout << "No hay puentes suficientes\n";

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