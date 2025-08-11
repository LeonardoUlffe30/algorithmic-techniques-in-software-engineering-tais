/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <cmath>
#include "PriorityQueue.h"

using namespace std;

/*@ <answer>
 * Utilizamos dos colas de prioridades de maximos porque deseamos obtener 
 * la pila con mayor carga de 9V y 1.5V. Debemos contar las horas de vuelo
 * de cada sábado siempre y cuando estén disponibles ambas pilas. En
 * cada sábado, acumularemos horas por cada dron que falte volar siempre y cuando
 * siga estando ambas pilas disponibles. Hay que considerar qu elas pilas que se
 * utilizan y todavía quedan con batería, se guardan para el siguiente sábado (NO 
 * se puede reutilizar para el mismo día)
 * Coste O(min(pilasA.size(), pilasB.size()))
 @ </answer> */

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

// esta funcion es cuando se puede reutilizar las pilas en el mismo sábado. En el que pide, se guardan para el próximo sábado
void volar2(PriorityQueue<int, greater<int>>& pilasA, PriorityQueue<int, greater<int>>& pilasB, const int nDrones) {
    while (!pilasA.empty() && !pilasB.empty()) {
        int i = 0;
        int horas = 0;
        while (!pilasA.empty() && !pilasB.empty() && i < nDrones) {
            int auxPilaA = pilasA.top();
            pilasA.pop();
            int auxPilaB = pilasB.top();
            pilasB.pop();

            if (auxPilaA > auxPilaB) {
                pilasA.push(auxPilaA - auxPilaB);
            }
            else if(auxPilaB > auxPilaA) {
                pilasB.push(auxPilaB - auxPilaA);
            } 

            horas += std::min(auxPilaA, auxPilaB);
            ++i;
        }
        std::cout << horas << " ";
    }
    std::cout << "\n";
}

vector<int> volar(int nDrones, PriorityQueue<int, greater<int>>& caja15, PriorityQueue<int, greater<int>>& caja9) {
    vector<int> drones;

    //hasta que una de las cajas este vacia
    while (!caja15.empty() && !caja9.empty()) {
        //cada sabado
        int i = 0;
        vector<int> pilas9Restantes;
        vector<int> pilas15Restantes;
        int horas = 0;

        while (!caja15.empty() && !caja9.empty() && i < nDrones) {
            //ponemos las pilas en los drones si hay pilas en ambas cajas
            int p15 = caja15.top();
            caja15.pop();
            int p9 = caja9.top();
            caja9.pop();

            if (p9 > p15) {
                pilas9Restantes.push_back(p9 - p15);
            }
            else if (p15 > p9) {
                pilas15Restantes.push_back(p15 - p9);
            }

            horas += min(p9, p15);
            i++;
        }

        drones.push_back(horas);

        for (int i = 0; i < pilas15Restantes.size(); i++) {
            caja15.push(pilas15Restantes[i]);
        }

        for (int i = 0; i < pilas9Restantes.size(); i++) {
            caja9.push(pilas9Restantes[i]);
        }
    }

    return drones;
}

bool resuelveCaso() {
    int nDrones;
    std::cin >> nDrones;

    if (!std::cin)  // fin de la entrada
        return false;

    int nPilasA, nPilasB, duracion; //9 y 1.5
    std::cin >> nPilasA >> nPilasB;

    // colas de prioridad de maximos porque necesitamos aquellas pilas con mayor carga
    PriorityQueue<int, greater<int>> pilasA; 
    PriorityQueue<int, greater<int>> pilasB;
    for (int i = 0; i < nPilasA; i++) {
        std::cin >> duracion;
        pilasA.push(duracion);
    }
    
    for (int i = 0; i < nPilasB; i++) {
        std::cin >> duracion;
        pilasB.push(duracion);
    }

    //volar(pilasA, pilasB, nDrones);
    vector<int> sol = volar(nDrones, pilasB, pilasA);
    for (int i = 0; i < sol.size(); i++) {
        cout << sol[i] << " ";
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
