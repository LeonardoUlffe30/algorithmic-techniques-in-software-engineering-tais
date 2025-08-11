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
 *
 *  minDardos(i, j) = minimo numero de dardos para tirar para alcanzar puntuación j considerando los sectores del 1 al i

 Casos base:
 minDardos(i,0) = 0       si i >= 0, j = 0,   como la puntuación es 0, entonces se necesita tirar 0 dardos
 minDardos(0, j) = +INF   si i = 0, j > 0,   no hay sectores disponibles para alcanzar el puntaje, entonces +INF

 Casos recursivo
 minDardos(i, j) = minCuerdas(i - 1, j) si sectores[i] > j
 minDardos(i, j) = min(minDardos(i - 1, j),  minDardos(i, j - sectores[i]) + 1) si sectores[i] <= j

 Coste en tiempo O(S * P) + O(P) = O(S * P)
 Coste en espacio O(P)

  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

// void construyendoDianas(const vector<int>& sectores, int S, int P) {
//     vector<vector<EntInf>> M(S + 1, vector<EntInf>(P + 1, Infinito));
// 
//     M[0][0] = 0;
//     for (int i = 1; i <= S; i++) {
//         M[i][0] = 0;
// 
//         for (int j = 1; j <= P; j++) {
//             if (sectores[i - 1] > j) {
//                 M[i][j] = M[i - 1][j];
//             }
//             else {
//                 M[i][j] = min(M[i - 1][j], M[i][j - sectores[i - 1]] + 1);
//             }
//         }
//     }
// 
// 
//     cout << M[S][P] << "\n";
// 
//     if (M[S][P] != Infinito) {
//         vector<int> sol;
//         int i = S, j = P;
// 
//         while (j > 0) {
//             if (sectores[i - 1] <= j && M[i - 1][j] == M[i][j - sectores[i - 1]] + 1) {
//                 sol.push_back(sectores[i - 1]);
//                 j -= sectores[i - 1];
//             }
//             else {
//                 i--;
//             }
//         }
// 
//         for (auto a : sol)
//             cout << a << " ";
//         cout << "\n";
//     }
// }

void construirCometa(const vector<int>& puntuaciones, int S, int P) {
    vector<EntInf> minDardos(P + 1, Infinito);
    minDardos[0] = 0;

    for (int i = 1; i <= S; ++i) { 
        for (int j = puntuaciones[i-1]; j <= P; ++j) {  
            minDardos[j] = min(minDardos[j], minDardos[j - puntuaciones[i - 1]] + 1);  
        }
    }

    if (minDardos[P] != Infinito) {
        cout << minDardos[P] << ": ";

        vector<int> sol;
        int i = S, j = P;

        while (j > 0 && i > 0) { // no se ha alcanzado toda la puntuacion 
            if (puntuaciones[i - 1] <= j && minDardos[j] == minDardos[j - puntuaciones[i-1]] + 1) {
                // tomamos un dardo de puntuacion i
                sol.push_back(puntuaciones[i - 1]);
                j = j - puntuaciones[i - 1];
            }
            else // no tomamos un dardo de puntuacion i
                --i;
        }

        for (int i = 0; i < sol.size(); i++)
            std::cout << sol[i] << " ";
    }
    else
        cout << "Imposible";
    cout << '\n';
}

bool resuelveCaso() {
    int P, S;

    std::cin >> P >> S;

    if (!std::cin)
        return false;

    int valor;
    vector<int> puntuaciones;
    for (int i = 0; i < S; i++) {
        std::cin >> valor;
        puntuaciones.push_back(valor);
    }

    construirCometa(puntuaciones, S, P);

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