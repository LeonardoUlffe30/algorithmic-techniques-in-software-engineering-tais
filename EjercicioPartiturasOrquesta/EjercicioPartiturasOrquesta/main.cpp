/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>

using namespace std;

/*@ <answer>
 * Struct atril con campos numero de musicos y partituras
 * Tenemos una funcion calculaAtriz que nos dice el numero maximo
 * de musicos agrupados en un atril (consideramos cuando division entre par e impar)
 * Utilizamos cola de prioridad de maximos porque obtendremos aquel
 * atril con el mayor numero de musicos agrupados para luego reducirlo.
 * O(p log n) depende linealmente del numero de partituras y en
 * cada asignacion hay operaciones de push y pop de coste log n
 @ </answer> */

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Atril {
    int numMusicos;
    int partituras;
};

int calculaAtril(const Atril& a) { 
    return a.numMusicos % a.partituras == 0
        ? a.numMusicos / a.partituras : (a.numMusicos / a.partituras) + 1;
}

bool operator<(const Atril& a, const Atril& b) {
    return calculaAtril(a) < calculaAtril(b); // el atril con más músicos
}

bool resuelveCaso() {
    int partituras, instrumentos;
    std::cin >> partituras >> instrumentos;

    if (!std::cin)  // fin de la entrada
        return false;

    int cantidad;
    priority_queue<Atril, vector<Atril>> cola_max;
    for (int i = 0; i < instrumentos; i++) {
        std::cin >> cantidad;
        cola_max.push({ cantidad, 1 }); // todos los grupos empiezas con una partitura
    }

    partituras -= instrumentos;

    while (partituras > 0) {
        Atril atril = cola_max.top();
        cola_max.pop();
        atril.partituras++;
        cola_max.push(atril);
        partituras--;
    }

    std::cout << calculaAtril(cola_max.top()) << "\n";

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
