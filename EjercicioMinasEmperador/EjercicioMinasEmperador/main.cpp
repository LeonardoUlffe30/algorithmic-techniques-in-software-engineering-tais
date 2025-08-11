/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include "Dijkstra.h"

 /*@ <answer>
 *
 * El problema nos pide encontrar el tiempo maximo que tendrá que aguantar la respiracion para ir
 * de un punto inicial a otro final. Esto lo podemos modelar mediante un grafo valorado
 * cuyos vertices son las camaras de la mina, las aristas son el tiempo que tomar trasladarse de una
 * camara a otra. Para resolverlo, se utiliza el algoritmo de dijkstra en el que modificamos la funcion
 * relajas en el que actualizamos la resistencia del siguiente nodo si es mayor al resultado del 
 * maximo entre la resistencia del nodo anterior y el valor de la arista que los une.
 * 
 * Coste en tiempo O(A log V) siendo A el numero de galerias y V el numero de minas
 * Coste en espacio O(V) siendo V el numero de camaras de la mina
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

bool resuelveCaso() {
    GrafoValorado<int> grafo(cin, 1); // O(A)

    if (!cin) return false;

    int ini, fin;
    cin >> ini >> fin;

    Dijkstra<int> dij(grafo, ini - 1);

    if (dij.hayCamino(fin - 1)) cout << dij.resistencia(fin - 1) << "\n";
    else cout << "IMPOSIBLE\n";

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