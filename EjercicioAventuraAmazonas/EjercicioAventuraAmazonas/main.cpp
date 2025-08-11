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

 /*@ <answer>
 *
 * costos(i,j) = costo mínimo desde la i hasta la j pudiendo utilizar como lugares intermedios aquellos entre 1 y k
 * 
 * costos(i, j) = min(costos(i, j), costos(i,k) + costos(k,j)) siendo i + 1 <= k < j
 * 
 * Coste en tiempo O(N^2 * K)
 * Coste en espacio adicional O(1)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;
using Matriz = vector<vector<int>>;

bool resuelveCaso() {
    int N;

    cin >> N;

    if (!cin) return false;

    Matriz costes(N, vector<int>(N, INT_MAX));

    for (int i = 0; i < N - 1; i++) {
        for (int j = i+1; j < N; j++)
            cin >> costes[i][j];
    }

    for (int i = N - 2; i >= 0; i--) {
        for (int j = i + 1; j < N; j++) {
            for (int k = i + 1; k < j; k++) {
                costes[i][j] = min(costes[i][j], costes[i][k] + costes[k][j]);
            }
        }
    }

    for (int i = 0; i < N - 1; i++) {
        for (int j = i + 1; j < N; j++)
            cout <<  costes[i][j] << " ";
        cout << "\n";
    }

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