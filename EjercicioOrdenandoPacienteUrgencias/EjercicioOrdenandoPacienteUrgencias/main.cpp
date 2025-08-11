/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>

using namespace std;

/*@ <answer>
 * Utilizamos un struct Paciente con tres campos de los cuales gravedad
 * y tiempo son los factores de prioridad en la cola de prioridad de 
 * máximos que hemos implementado.
 * Coste O(n log n) porque damos vueltas segun numero de eventos (n) y
 * en cada vuelta tenemos operaciones como push o pop (log n)
 @ </answer> */

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Paciente {
    string nombre;
    int gravedad;
    int tiempo;

    bool operator<(const Paciente& otro) const {
        if (gravedad == otro.gravedad)
            return tiempo > otro.tiempo;
        return gravedad < otro.gravedad;
    }
};


bool resuelveCaso() {
    int eventos;
    std::cin >> eventos;

    if (eventos == 0)
        return false;

    char tipo;
    string nombre;
    int gravedad;
    priority_queue<Paciente, vector<Paciente>> cola_max;

    for (int i = 0; i < eventos; i++) {
        std::cin >> tipo;
        if (tipo == 'I') {
            std::cin >> nombre >> gravedad;
            cola_max.push({ nombre, gravedad, i });
        }
        else {
            Paciente paciente = cola_max.top();
            cola_max.pop();
            std::cout << paciente.nombre << "\n";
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
