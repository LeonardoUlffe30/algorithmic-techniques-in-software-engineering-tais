/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include "PriorityQueue.h"

 /*@ <answer>
 * Coste O(n*log n) por operaciones de push y pop (log n) y porque
 * recorremos todos los edificios (n) para colocar posibles tuneles
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

struct Edificio {
    int W;
    int E;

};

bool operator<(const Edificio& a, const Edificio& b) {
    return a.E < b.E;
}

int resolver(PriorityQueue<Edificio>& edificios) {
    int tuneles = 1;
    int E = edificios.top().E;
    edificios.pop();

    while(!edificios.empty()) {
        if (edificios.top().W >= E) { // porque el tunel debe tener 1 metro de ancho
            tuneles++;
            E = edificios.top().E;
        }
        edificios.pop();
    }


    return tuneles;
}

bool resuelveCaso() {
    int N;

    std::cin >> N;

    if (N == 0)
        return false;

    int W, E;
    PriorityQueue<Edificio> pq;

    for (int i = 0; i < N; i++) {
        std::cin >> W >> E;
        pq.push({ W, E });
    }

    std::cout << resolver(pq) << endl;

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