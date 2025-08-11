/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include "EnterosInf.h"

 /*@ <answer>
 *
 * separacion^k(i,j) = numero minimo de relaciones que conectan la persona i con la persona j utilizando
 *                     como personas intermedias aquellas entre la 1 y la k
 *
 * separacion^k(i, j) = { min(ady(i, k) + ady(k,j), ady(i,j) }
 *
 * Caso base
 * si separacion^k(i,j) = 0 si personas[i] = personas[j]
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

using Matriz = vector<vector<EntInf>>;

void separacion(Matriz& ady, int P) {
    for (int k = 1; k <= P; k++) {
        for (int i = 1; i <= P; i++) {
            for (int j = 1; j <= P; j++) {
                EntInf temp = ady[i][k] + ady[k][j];
                if (temp < ady[i][j]) ady[i][j] = temp;
            }
        }
    }
}

bool resuelveCaso() {
    int P, R;

    std::cin >> P >> R;

    if (!cin)
        return false;

    Matriz ady(P + 1, vector<EntInf>(P + 1, Infinito));
    unordered_map<string, int> personas;

    for (int i = 1; i <= P; i++) ady[i][i] = 0;

    int apariciones = 1;
    string p1, p2;
    for (int i = 0; i < R; i++) {
        cin >> p1 >> p2;
        if (!personas.count(p1)) {
            personas.insert({ p1, apariciones });
            apariciones++;
        }

        if (!personas.count(p2)) {
            personas.insert({ p2, apariciones });
            apariciones++;
        }
        ady[personas[p1]][personas[p2]] = 1;
        ady[personas[p2]][personas[p1]] = 1;
    }

    separacion(ady, P);
    EntInf sol = 0;
    for (int i = 1; i <= P; i++) {
        for (int j = i+1; j <= P;j++) {
            sol = max(sol, ady[i][j]);
        }
    }

    sol == Infinito ? cout << "DESCONECTADA\n" : cout << sol << "\n";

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