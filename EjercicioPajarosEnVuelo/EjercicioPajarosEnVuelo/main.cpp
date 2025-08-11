/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "PriorityQueue.h"
using namespace std;

/*@ <answer>
 * Utilizamos una cola de prioridad de mínimos y de máximos. El pajaro lider lo
 * obtendremos del top de la cola de mínimos. Distinguimos casos de la pareja entrante:
 *      - ambos pajaros mayores que lider
 *      - ambos pajaros menores que lider
 *      - un primer pajaro mayor que el lider y el otro menor
 *      - un primer pajaro menor que el lider y el otro mayor
 * En los dos primeros casos tenemos que hacer push y pop (para que la diferencia entre
 * las dos colas sea maximo de un elemento. En dos casos restantes, solo se hace push
 * Coste O(log numerosDePajarosTotal) (pajarosIzq.size() + pajarosDcha.size())
 @ </answer> */

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

// Nuestra implementacion de la cola de prioridad es por defecto de mínimos
void enVuelo(PriorityQueue<int, greater<int>>& pajarosIzq, PriorityQueue<int>& pajarosDer, const int p1, const int p2) {
    int lider = pajarosDer.top(), aux;

    if (p1 > lider && p2 > lider) { // ambos mayores que lider
        pajarosDer.push(p1);
        pajarosDer.push(p2);

        pajarosDer.pop(aux);
        pajarosIzq.push(aux);
    }
    else if (p1 < lider && p2 < lider) { // ambos menores que lider
        pajarosIzq.push(p1);
        pajarosIzq.push(p2);

        pajarosIzq.pop(aux);
        pajarosDer.push(aux);
    }
    else if (p1 < lider && p2 > lider) { // p1 menor que lider y p2 mayor que lider
        pajarosIzq.push(p1);
        pajarosDer.push(p2);
    }
    else { // p1 mayor que lider y p2 menor que lider
        pajarosDer.push(p1);
        pajarosIzq.push(p2);
    }
}

bool resuelveCaso() {
    int primero, parejas;

    std::cin >> primero >> parejas;

    if (primero == 0 && parejas == 0)
        return false;

    PriorityQueue<int, greater<int>> pajarosIzq; //cola max
    PriorityQueue<int> pajarosDer; // cola min
    pajarosDer.push(primero);
    int p1, p2;
    for (int i = 0; i < parejas; i++) {
        std::cin >> p1 >> p2;
        enVuelo(pajarosIzq, pajarosDer, p1, p2);
        std::cout << pajarosDer.top() << " ";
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
