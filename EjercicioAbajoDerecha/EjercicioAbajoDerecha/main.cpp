/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <climits>
#include <queue>

 /*@ <answer>
 * El problema se resuelve mediante la programación dinamica ascendente, resolviendo primero los casos mas pequeños hasta
 * llegar a la solucion final. Tambien, se ha identificado que hay casos que se repiten y la PD es una buena forma de resolverlo.
 * 
 * dp(i, j) = numero de maneras de llegar a la celda i,j
 * 
 * Casos base:
 * dp(0, 0) = 1 si i=0,j=0  hay una unica manera de estar en la misma celda
 * 
 * Casos recursivos:
 * dp(i + matriz[i][j], j) += dp(i, j)   si i + matriz[i][j] < N)
 * dp(i, j + matriz[i][j]) += dp(i, j)   si j + matriz[i][j] < M)
 *
 * Coste en tiempo O(N*M)
 * Coste en espacio O(N*M) por la cola ya que todas las celdas pueden ser candidatas a dirigirse al destino
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;
using Matriz = vector<vector<int>>;

int resolver(const Matriz& matriz, int N, int M) {
    Matriz dp(N, vector<int>(M, 0));

    dp[0][0] = 1;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (dp[i][j] > 0) { // Si hay formas de llegar a (i, j)
                int salto = matriz[i][j];

                if (i + salto < N)
                    dp[i + salto][j] += dp[i][j];

                if (j + salto < M) 
                    dp[i][j + salto] += dp[i][j];
            }
        }
    }

    return dp[N - 1][M - 1];
}

bool resuelveCaso() {
    int N, M;

    cin >> N >> M;

    if (!cin) return false;


    Matriz matriz(N, vector<int>(M));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++)
            cin >> matriz[i][j];
    }

    cout << resolver(matriz, N, M) << "\n";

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