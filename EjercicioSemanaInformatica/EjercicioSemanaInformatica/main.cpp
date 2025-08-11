/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <climits>
#include "PriorityQueue.h"

 /*@ <answer>
 * El problema lo resolvemos utilizando dos colas de prioridad, en la primera estan los N
 * eventos ordenados por momento de comienzo y en la otra cola, se guardan los momentos 
 * finales de los eventos en el que haya amigos asistiendo
 * 
 * Coste en tiempo O(N*log N)
 * Coste en espacio adicional O(N)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

struct Evento {
    int ini;
    int fin;
};

bool operator<(const Evento& a, const Evento& b) {
    return a.ini < b.ini;
}

int resolver(PriorityQueue<Evento>& eventos, int N) {
    int amigos = 0;
    Evento a = eventos.top(); eventos.pop();
    
    PriorityQueue<int> finales;
    finales.push(a.fin);

    while(!eventos.empty()) {
        a = eventos.top(); eventos.pop();

        if (finales.top() > a.ini) {
            amigos++;
            finales.push(a.fin);
        }
        else {
            finales.pop();
            finales.push(a.fin);
        }
    }

    return amigos;
}

bool resuelveCaso() {
    int N;

    cin >> N;

    if (N == 0) return false;

    PriorityQueue<Evento> eventos;

    int ini, fin;
    for (int i = 0; i < N; i++) {
        cin >> ini >> fin;
        eventos.push({ ini, fin });
    }

    cout << resolver(eventos, N) << "\n";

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