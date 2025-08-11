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

 /*@ <answer>
 *
 * monedas(i,j) = minimo numero de monedas que puede llevar desde los tipos de la 1 a la i para pagar el precio j
 *
 * caso base:
 *      f(i, 0) = 0 no hay nada que llevar porque no hay nada que pagar
 *      f(0, j) = infinito  porque minimizamos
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

using Matriz = vector<vector<int>>;

struct Valor {
    int v;
    int c;
};

bool operator<(const Valor& a, const Valor& b) {
    return a.v < b.v;
}

void resolver(const vector<Valor>& vec, int N, int P) {
    /*Matriz matriz(N + 1, vector<int>(P + 1, INT_MAX));

    for (int i = 1; i <= N; i++) {
        matriz[i][0] = 0;
        for (int j = vec[i-1].v; j <= P; j++) {
            matriz[i][j] = matriz[i - 1][j];

            for (int k = 1; k <= min(vec[i - 1].c, j / vec[i - 1].v); k++) {
                if (matriz[i - 1][j - k * vec[i - 1].v] != INT_MAX) {
                    matriz[i][j] = min(matriz[i][j], k + matriz[i-1][j - k * vec[i - 1].v]);
                }
            }

        }
    }

    if (matriz[N][P] == INT_MAX) cout << "NO\n";
    else cout << "SI " << matriz[N][P] << "\n";*/

    vector<int> dp(P + 1, INT_MAX);
    dp[0] = 0; // Caso base: alcanzar 0 no tiene coste

    for (int i = 0; i < N; i++) {
        for (int j = P; j >= vec[i].v; j--) {
            for (int k = 1; k <= vec[i].c && k * vec[i].v <= j; k++) {
                if (dp[j - k * vec[i].v] != INT_MAX) {
                    dp[j] = min(dp[j], dp[j - k * vec[i].v] + k);
                }
            }
        }
    }

    if (dp[P] == INT_MAX) {
        cout << "NO\n";
    }
    else {
        cout << "SI " << dp[P] << "\n";
    }


}


bool resuelveCaso() {
    int N;

    cin >> N;

    if (!cin)
        return false;

    vector<Valor> vec(N);
    int P;

    for (int i = 0; i < N; i++)
        cin >> vec[i].v;

    for (int i = 0; i < N; i++)
        cin >> vec[i].c;

    cin >> P;

    //sort(vec.begin(), vec.end());

    resolver(vec, N, P);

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