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
#include "EnterosInf.h"

 /*@ <answer>
 *
 * bombilla(i,P) = minimo coste de una instalación con potencia P utilizando las bombillas de la 1 a la i
 * 
 * Casos base:
 *      bombillas(0,P) = INFINITO  P>0
 *      bombillas(i,P) = 0 P=0
 * 
 * Caso recursivo:
 *      bombillas(i,P) = bombillas(i-1,j) si P[i] > j
 *      bombillas(i,P) = { min(bombillas(i-1,p), bombillas(i,p-P[i])+coste[i]) } si P[i] <= j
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
using Matriz = vector<vector<EntInf>>;

struct Bombilla {
    int potencia, coste;
};

pair<EntInf,int> resolver(vector<Bombilla>& v, int PMIN, int PMAX) {
    int N = v.size();
    Matriz tabla(N + 1, vector<EntInf>(PMAX + 1, Infinito));

    tabla[0][0] = 0;
    for (int i = 1; i <= N; i++) {
        tabla[i][0] = 0;
        for (int j = 1; j <= PMAX; j++) {
            if (v[i - 1].potencia > j) {
                tabla[i][j] = tabla[i - 1][j];
            }
            else {
                tabla[i][j] = min(tabla[i - 1][j], tabla[i][j - v[i - 1].potencia] + v[i - 1].coste);
            }
        }
    }

    EntInf costeMin = tabla[N - 1][PMIN];
    int p = PMIN;

    for (int i = PMIN; i <= PMAX; i++) {
        if (costeMin > tabla[N][i]) {
            costeMin = tabla[N][i];
            p = i;
        }
    }


    return{ costeMin, p };
}

bool resuelveCaso() {
    int N, PMIN, PMAX;

    cin >> N >> PMAX >> PMIN;

    if (!cin) return false;

    vector<Bombilla> v(N);

    for (int i = 0; i < N; i++)
        cin >> v[i].potencia;
    
    for (int i = 0; i < N; i++)
        cin >> v[i].coste;

    pair<EntInf, int> sol = resolver(v, PMIN, PMAX);

    if (sol.first == Infinito) {
        cout << "IMPOSIBLE\n";
    }
    else {
        cout << sol.first << " " << sol.second << "\n";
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