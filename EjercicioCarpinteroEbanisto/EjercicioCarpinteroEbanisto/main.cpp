/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>

 /*@ <answer>
 *
 * tablones(i,j) = minimo esfuerzo de cortar los tablones desde el punto i al j
 * 
 * caso base:
 *      tablones(i, j) = 0   si cortes[i] = cortes[j] + 1 ya que no se puede realizar cortes en este segmento de tabla
 * 
 * caso recursivo:
 *      tablones(i, j) = min(tablones(i,k) + tablones(k, j) + 2*(punto[j] - punto[i]))
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

using Matriz = vector<vector<int>>;

void carpintero(const vector<int>& puntos, int N) {
    Matriz matriz(N, vector<int>(N, 0));

    for (int d = 2; d <= N; d++) { // recorre diagonales
        for (int i = 0; i < N - d; i++) { // recorre elementos de diagonal
            int j = d + i; // columna del elemento en la diagonal
            matriz[i][j] = 100000000;

            for (int k = i + 1; k < j; k++) {
                int candidato = matriz[i][k] + matriz[k][j] + 2 * (puntos[j] - puntos[i]);
                if (candidato < matriz[i][j])
                    matriz[i][j] = candidato;
            }
        }
    }

    for (int i = 0; i < N; i++) {
        cout << i << " ";
    }
    cout << "\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << matriz[i][j] << " ";
        }
        cout << "\n";
    }

    cout << matriz[0][N-1] << "\n";
}


bool resuelveCaso() {
    int L, N;

    cin >> L >> N;

    if (L == 0 && N == 0)
        return false;

    vector<int> puntos;
    int valor;
    
    puntos.push_back(0);
    for (int i = 0; i < N; i++) {
        cin >> valor;
        puntos.push_back(valor);
    }
    puntos.push_back(L);

    carpintero(puntos, puntos.size());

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