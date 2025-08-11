/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

 /*@ <answer>
 *
 * dado(i, j) = numero de formas distintas de alcanzar la suma j utilizando los valores de 1 a la i 
 *              (es decir, los números de las caras del dado que hemos considerado hasta ahora)
 * 
 * Casos base:
 * dado(0, j) = 0 si i = 0, j > 0 no hay ninguna forma de conseguir la suma j sin ningun numero
 * dado(i, 0) = 1 si i >= 0, j = 0 hay una forma de conseguir la suma j y es no utilizar ninguno (conjunto vacio)
 * 
 * Casos recursivo:
 * dado(i, j) = dado(i - 1, j) si i > j
 * dado(i, j) = dado(i - 1, j) + dado(i, j - i) si i <= j
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;
using Matriz = vector<vector<long long int>>;

void resolver(int K, int S) {
    /*
        Matriz matriz(K + 1, vector<long long int>(S + 1, 0));

        for (int i = 0; i <= K; i++) {
            matriz[i][0] = 1;
        }

        for (int i = 1; i <= K; i++) {
            for (int j = 1; j <= S; j++) {
                if (i > j) {
                    matriz[i][j] = matriz[i - 1][j];
                }
                else {
                    matriz[i][j] = matriz[i - 1][j] + matriz[i][j - i];
                }
            }
        }

        cout << matriz[K][S] << "\n";    
    */

    vector<long long int> v(S + 1, 0);

    v[0] = 1;

    for (int i = 1; i <= K; i++) {
        for (int j = i; j <= S; j++)
            v[j] = v[j] + v[j - i];
    }

    cout << v[S] << "\n";
}

void resuelveCaso() {
    int K, S;

    cin >> K >> S;

    resolver(K, S);
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
    // ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    int nCasos;

    cin >> nCasos;

    for (int i = 0; i < nCasos; i++)
        resuelveCaso();

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}