/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include "EnterosInf.h"

 /*@ <answer>
 * f(i,j) = { T[i][j] + max(f(i-1, j-1), f(i-1,j), f(i-1,j+1)) }
 * caso base:
 *    f(1,j) = T[1][j]
 * sol = max(f(n,j)) 1 <= j <= n
 * coste O(n^2) en espacio y O(N^2 + N) en tiempo donde N es el numero de filas y columnas
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

struct Sol {
    int sumMax, inicio;
};

Sol esquivarObras(vector<vector<int>>& tablero, int N) {
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= N; ++j) {
            tablero[i][j] = max(tablero[i - 1][j - 1], 
                max(tablero[i - 1][j], tablero[i - 1][j + 1])) + tablero[i][j];
        }
    }

    Sol sol = { 0,0 };
    for (int i = 1; i <= N; i++) {
        if (sol.sumMax < tablero[N][i]) {
            sol.sumMax = tablero[N][i];
            sol.inicio = i;
        }
    }
    
    return sol;
}

bool resuelveCaso() {
    int N;

    std::cin >> N;

    if (!std::cin)
        return false;

    int valor;
    vector<vector<int>> tablero(N + 1, vector<int>(N + 2, 0)); // columnas + 1 para evitar desborde
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            std::cin >> valor;
            tablero[i][j] = valor;
        }
    }

    Sol sol = esquivarObras(tablero, N);
    std::cout << sol.sumMax << " " << sol.inicio << "\n";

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