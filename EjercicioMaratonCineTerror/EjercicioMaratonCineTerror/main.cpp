/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include "PriorityQueue.h"

 /*@ <answer>
 * coste O(n log n) tenemos que insertarlos de menor a mayor en la cola de prioridad
 * para hacer las operaciones correspondientes.
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

struct Hora {
    int hora;
    int minutos;

};

struct Pelicula {
    Hora comienzo, final;
};

bool operator<(const Hora& a, const Hora& b) {
        return a.hora < b.hora || (a.hora == b.hora && a.minutos < b.minutos);
}

bool operator<=(const Hora& a, const Hora& b) {
    if (a.hora == b.hora) {
        if (a.minutos == b.minutos)
            return true;
        else
            return a.minutos < b.minutos;
    }
    else
        return a.hora < b.hora;
}

bool operator<(const Pelicula& a, const Pelicula& b) {
    return a.final < b.final;
}

int maraton(PriorityQueue<Pelicula>& peliculas) {
    Hora fin = peliculas.top().final;
    peliculas.pop();
    int max = 1;
    while (!peliculas.empty()) {
        if (fin <= peliculas.top().comienzo) {
            max++;
            fin = peliculas.top().final;
        }
        peliculas.pop();
    }
    return max;
}

Hora calcularFinal(const Hora& h, int duracion) {
    Hora aux = { h.hora, h.minutos + duracion };
    while (aux.minutos >= 60) {
        aux.hora++;
        aux.minutos -= 60;
    }
    return aux;
}

bool resuelveCaso() {
    int N;

    std::cin >> N;

    if (N == 0)
        return false;

    int hora, minutos, duracion;
    char separador;

    std::vector<int> pels;
    Pelicula pelicula;
    PriorityQueue<Pelicula> peliculas;
    for (int i = 0; i < N; i++) {
        std::cin >> hora >> separador >> minutos >> duracion;

        pelicula.comienzo = { hora, minutos };
        pelicula.final = calcularFinal(pelicula.comienzo, duracion + 10);
        peliculas.push(pelicula);
    }

    std::cout << maraton(peliculas) << "\n";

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