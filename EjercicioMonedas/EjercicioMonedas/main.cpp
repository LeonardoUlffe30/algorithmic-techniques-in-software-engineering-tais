/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <math.h>
#include <climits>
#include "EnterosInf.h"

 /*@ <answer>
 *
 * f(i,j) = el mínimo número de elementos necesarios para alcanzar j usando los primeros i elementos.
 *
 * caso base:
 *      f(i, 0) = 0
 *      f(0, j) = infinito
 *
 * caso recursivo:
 *      f(i, j) = min(f(i-1, j), k + f(i-1, j - k * v[i - 1]) | 0 <= k <= min(c[i - 1], j / v[i - 1]) )    si i, j > 0
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;
using Matriz = vector<vector<EntInf>>;

void resolver(const vector<int>& monedas, int M, int C) {
    Matriz matriz(M + 1, vector<EntInf>(C + 1, Infinito));
    vector<vector<int>> maneras(M + 1, vector<int>(C + 1, 0));

    for (int i = 1; i <= M; i++) {
        matriz[i][0] = 0;
        for (int j = 1; j <= C; j++) {
            matriz[i][j] = matriz[i - 1][j];

            if (j >= monedas[i - 1]) {
                matriz[i][j] = min(matriz[i][j], matriz[i][j - monedas[i-1]] + 1);
            }

        }
    }

    if (matriz[M][C] == Infinito) cout << "NO\n";
    else cout << "SI " << matriz[M][C] << "\n";

    for (int i = 0; i <= M;i++) {
        for (int j = 0; j <= C; j++) {
            if(matriz[i][j] == Infinito)
                cout << "F" << " ";
            else
                cout << matriz[i][j] << " ";
        }
        cout << "\n";
    }

    for (int i = 1; i <= M; i++) {
        maneras[i][0] = 1;
        for (int j = 1; j <= C; j++) {
            maneras[i][j] = maneras[i - 1][j];

            if (j >= monedas[i - 1] && matriz[i - 1][j] == matriz[i - 1][j - monedas[i-1]] + 1) {
                maneras[i][j] = maneras[i][j - monedas[i - 1]] + maneras[i - 1][j];
            }

        }
    }

    cout << "\n\n";
    for (int i = 0; i <= M;i++) {
        for (int j = 0; j <= C; j++) {
            cout << maneras[i][j] << " ";
        }
        cout << "\n";
    }
}


bool resuelveCaso() {
    int M, C;

    cin >> M >> C;

    if (!cin)
        return false;

    vector<int> monedas(M);
    int P;

    for (int i = 0; i < M; i++)
        cin >> monedas[i];

    resolver(monedas, M, C);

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