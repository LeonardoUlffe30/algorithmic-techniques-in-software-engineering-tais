/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107 
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <exception>
using namespace std;

#include "TreeSet_AVL.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>
* Hemos agregado el atributo tam_i a la struct del nodo y en las funciones
* de rotar a la derecha e izquierda hemos modificado el tamaño del nodo afectado.
* En la funcion kesimo, hacemos una busqueda binaria donde hallaremos la posicion
* a ubicar si el tamaño del nodo es igual al valor dado. Al recorrer en el hijo 
* derecho tenemos el valor sera el mismo restado por el tamaño del nodo.
* El coste está en O(log n) al recorrer la altura del arbol
* 
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

bool resuelveCaso() {
    // leer los datos de la entrada
    int tam = 0, valor = 0;

    std::cin >> tam;

    if (tam == 0)
        return false;

    Set<int> arbol;
    for (int i = 0; i < tam; i++) {
        std::cin >> valor;
        arbol.insert(valor);
    }

    std::cin >> tam;
    for (int i = 0; i < tam; i++) {
        std::cin >> valor;
        try {
            int sol = arbol.kesimo(valor);
            std::cout << sol << '\n';
        }
        catch (std::out_of_range& e) {
            std::cout << e.what() << "\n";
        }
    }

    std::cout << "---\n";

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
