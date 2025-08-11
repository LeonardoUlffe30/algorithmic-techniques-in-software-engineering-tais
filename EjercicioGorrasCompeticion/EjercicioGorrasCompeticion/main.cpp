/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <climits>
#include <algorithm>
#include <queue>

 /*@ <answer>
 * 
 * El problema nos pide calcular el minimo coste para comprar gorras para los seguidores partidos y sabiendo que aquellos del perdedor
 * se pasan al equipo ganador. Para resolver, implementamos una cola de prioridad variable de minimos ya que cada vez la prioridad se
 * va a ir modificando cuando se termine un partido ya que los seguidores de un equipo se pasaran al otro
 * 
 * Coste en tiempo O(N * log N) siendo N el numero de equipos
 * Coste en espacio adicional O(1)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

long long int resolver(priority_queue<long long int, vector<long long int>, greater<long long int>>& pq) {
    long long int sum = 0;

    while (pq.size() > 1) {
        long long int equipo1 = pq.top(); pq.pop();
        long long int equipo2 = pq.top(); pq.pop();

        sum += equipo1 + equipo2;

        pq.push(equipo1 + equipo2);
    }

    return sum;
}

bool resuelveCaso() {
    int N;

    cin >> N;

    if (N == 0) return false;

    priority_queue<long long int, vector<long long int>, greater<long long int>> pq;
    int valor;

    for (int i = 0; i < N; i++) {
        cin >> valor;
        pq.push(valor);
    }

    cout << resolver(pq) << "\n";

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