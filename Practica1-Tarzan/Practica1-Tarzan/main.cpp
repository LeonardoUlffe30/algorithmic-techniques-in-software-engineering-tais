/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "ARMKruskal.h"

 /*@ <answer>
  * Construimos el grafo de N arboles (vertices) y M saltos posibles entre arboles (aristas)
  * Para ver si es posible llegar a todos los arboles con un coste minimo, implementamos
  * el algoritmo de Kruskal para analizar si esto es posible. En caso lo sea, accedemos
  * a la ultima posicion de su funcion ARM para obtener el valor de la longitud minima
  * de cuerda que debería Tarzan. Cuando hay un solo arbol, la longitud minima es 0
  * Coste (M * log M) donde M es el numero de saltos posibles entre arboles (aristas)
  * y por cada una de ellas hacemos operaciones de unir acotada por log M
  @ </answer> */


  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

bool resuelveCaso() {
    int N, M; // vertices (numero arboles), aristas (saltos entre arboles)

    std::cin >> N >> M;

    if (!std::cin)
        return false;

    GrafoValorado<int> grafo(N);

    int nodo1, nodo2, valor;
    for (int i = 0; i < M; i++) {
        std::cin >> nodo1 >> nodo2 >> valor;
        grafo.ponArista({ nodo1 - 1, nodo2 - 1, valor });
    }

    ARM_Kruskal<int> arm(grafo);

    if (arm.ARM().size() == grafo.V() - 1) {
        if (grafo.V() == 1)
            std::cout << 0 << "\n";
        else
            std::cout << arm.ARM()[arm.ARM().size() - 1].valor() << "\n";
    } 
    else std::cout << "Imposible\n";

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