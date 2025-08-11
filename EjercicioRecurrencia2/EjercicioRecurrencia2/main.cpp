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
#include <unordered_map>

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

void resolver(const vector<vector<int>>& elem, const string& u, const string& v, unordered_map<char, int>& map) {
    int N = u.length();
    int M = v.length();
    vector<vector<int>> matriz(N + 1, vector<int>(M + 1, 0));

    for (int i = 1; i <= N; i++) {
        char letra = u[i - 1];
        int indice = map[letra];
        matriz[i][0] = elem[map[u[i - 1]]][4] + matriz[i - 1][0];
        for (int j = 1; j <= M; j++) {
            matriz[0][j] = elem[4][map[v[j - 1]]] + matriz[0][j - 1];
            matriz[i][j] = max(elem[map[u[i - 1]]][4] + matriz[i - 1][j],
                max(elem[4][map[v[j - 1]]] + matriz[i][j - 1],
                    elem[map[u[i - 1]]][map[v[j - 1]]] + matriz[i - 1][j - 1])
            );
        }
    }

    cout << matriz[N][M] << "\n";
}


void resuelveCaso() {
    vector<vector<int>> elem(5, vector<int>(5));

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            cin >> elem[i][j];
        }
    }

    int consultas;
    cin >> consultas;

    unordered_map<char, int> map;
    map['A'] = 0;
    map['C'] = 1;
    map['G'] = 2;
    map['T'] = 3;
       
    string u;
    string v;

    for (int i = 0; i < consultas; i++) {
        cin >> u >> v;
        resolver(elem, u, v, map);
    }


}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    int casos;
    cin >> casos;

    for (int i = 0; i < casos; i++) 
        resuelveCaso();

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}