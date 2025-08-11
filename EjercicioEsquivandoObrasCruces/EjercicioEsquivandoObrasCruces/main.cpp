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
 *  formas(i, j) = numero de formas para llegar a la esquina j considerando los calles norte-sur y este-oeste del 1 al i

 Casos base:
 formas(i,0) = 1          si i >= 0, j = 0,   si no hay que llegar a ninguna calle, entonces hay 1 forma (conjunto vacio)
 formas(0, j) = 0         si i = 0, j > 0,    si no hay calle para llegar a j, entonces no existe forma

 minCoste(i, 0) = 0        si i >= 0, j = 0,   la longitud de la cometa es 0, entonces coste es 0
 minCoste(0, j) = +INF     si i = 0, j > 0,    no hay cuerdas disponibles para formar una cometa de longitud j, entonces coste es 0

 Casos recursivo
 formas(i, j) = 0 si mapa[i][j] = 'X'
 formas(i, j) = formas(i - 1, j) +  formas(i, j - 1) + 1) si mapa[i][j] = '.'

 Coste en tiempo O(M*N)
 Coste en espacio O(1)
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

void esquivarObras(vector<vector<int>>& calles, int N, int M) {
    calles[0][1] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= M; ++j) {
            if (calles[i][j] != -1) {
                if (calles[i - 1][j] == -1 && calles[i][j - 1] != -1) {
                    calles[i][j] = calles[i][j - 1];
                }
                else if (calles[i][j - 1] == -1 && calles[i - 1][j] != -1) {
                    calles[i][j] = calles[i - 1][j];
                }
                else if (calles[i][j - 1] != -1 && calles[i - 1][j] != -1)
                    calles[i][j] = calles[i - 1][j] + calles[i][j - 1];
            }
        }
    }
    std::cout << calles[N][M] << "\n";
}

bool resuelveCaso() {
    int N, M;

    std::cin >> N >> M;

    if (!std::cin)
        return false;

    char valor;
    vector<vector<int>> calles(N + 1, vector<int>(M + 1, 0));
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            std::cin >> valor;
            if(valor == 'X') calles[i][j] = -1;
        }
    }

    esquivarObras(calles, N, M);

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