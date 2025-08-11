/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
using namespace std;

/*@ <answer>
 * Implementamos una cola de prioridad de mínimos porque necesitamos
 * obtener el numero de caja con el menor momento para sumarle con la duracion
 * del cliente. Luego de esto, debemos volver a insertarlo.
 * Coste: O(n log n)
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>
struct Caja {
    int numCaja;
    int momentoLibre = 0;

    bool operator>(const Caja& otra) const {
        return momentoLibre > otra.momentoLibre ||
            (momentoLibre == otra.momentoLibre && numCaja > otra.numCaja);
    }
};

Caja resuelve(const int nClientes, priority_queue<Caja, std::vector<Caja>, std::greater<Caja>>& cola_min) {
    // Procesar los siguientes clientes
    int i_clientes = 0, duracion = 0;
    while (i_clientes < nClientes) {
        Caja caja_aux = cola_min.top(); // Tomamos la caja que esté más libre
        cola_min.pop();                 // La sacamos de la cola
        std::cin >> duracion;
        caja_aux.momentoLibre += duracion; // Añadimos la nueva duración a la caja
        cola_min.push(caja_aux);           // Volvemos a meter la caja en la cola con su nuevo estado

        i_clientes++;
    }

    return cola_min.top();
}

bool resuelveCaso() {
    int nCajas, nClientes;
    std::cin >> nCajas >> nClientes;

    if (nCajas == 0 && nClientes == 0)
        return false;

    std::priority_queue<Caja, std::vector<Caja>, std::greater<Caja>> cola_min;

    for (int i = 0; i < nCajas; i++) {
        cola_min.push({ i + 1, 0 });
    }

    // El último top nos dará la caja que termina más pronto
    Caja cajaFinal = resuelve(nClientes, cola_min);
    std::cout << cajaFinal.numCaja << "\n";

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