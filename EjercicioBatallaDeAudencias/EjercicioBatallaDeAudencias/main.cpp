/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "IndexPQ.h"
#include "queue"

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

struct Sol {
    int id;
    int tiempo;
    
    bool operator<(const Sol& otro) const {
        if (tiempo == otro.tiempo)
            return id > otro.id;
        return tiempo < otro.tiempo;
    }
};

struct ComparadorAudiencia {
    bool operator()(const int a, const int b) {
            return a > b;
    }
};

void batallaAudiencia(IndexPQ<int, ComparadorAudiencia>& pq, const int nActualizaciones, const int nCanales, const int duracion) {
    int espectadores, minActual, minAnterior = 0;
    vector<int> v(nCanales, 0);

    for (int i = 0; i < nCanales; i++) { // agregado a la cola el estado de los canales en el minuto 0 - O(nCanales * log nCanales)
        std::cin >> espectadores;
        pq.push(i, espectadores);
    }

    int cont = 0;
    for (int i = 0; i < nActualizaciones; i++) { // O(nActualizacion * nCanales * log nCanales)
        std::cin >> minActual;
        int id = 0;
        int aux = pq.top().elem;
        std::cin >> id;
        while (id != -1) {
            std::cin >> espectadores;
            pq.update(id - 1, espectadores); // O(log n)
            std::cin >> id;
        }

        if (aux != pq.top().elem) {
            v[aux] += (minActual - minAnterior);
            minAnterior = minActual;
        }
    }

    int aux = pq.top().elem;
    v[aux] += (duracion - minAnterior);

    priority_queue<Sol> cola_sol; // cola de prioridad de maximos para la salida
    for (int i = 0; i < v.size(); i++) {
        if(v[i] != 0)
            cola_sol.push({ i + 1, v[i] }); // O(log n)
    }

    while (!cola_sol.empty()) {
        std::cout << cola_sol.top().id << " " << cola_sol.top().tiempo << "\n";
        cola_sol.pop(); // O(log n)
    }
}


bool resuelveCaso() {
    int duracion, nCanales, nActualizaciones;

    std::cin >> duracion;

    if (!std::cin)
        return false;

    std::cin >> nCanales >> nActualizaciones;

    ComparadorAudiencia cmp;
    IndexPQ<int, ComparadorAudiencia> pq(nCanales, cmp);
    batallaAudiencia(pq, nActualizaciones, nCanales, duracion);
    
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