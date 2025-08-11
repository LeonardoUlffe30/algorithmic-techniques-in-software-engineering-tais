/**
* struct Festival { int precio, int grupos }
*
* grupos (k, p) = n° max grupos ver con p perteneciente y limitando primeros k festivales
*
* grupos(k, 0) = 0
* grupos(0, p) = 0
* grupos(k, p) = grupos(k-1, p)
* grupos(k, p) = max { grupos(k-1, p), grupos(k-1, p - Ck) + gk }
*/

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
    
    recogeOro(i, j) = cantidad maxima de oro que puede coger en el tiempo j considerando la profundidad de los cofres del 1 a la i

    Casos base
    recogeOro(i, 0) = 0  si j = 0, tiempo j es 0 y no se puede recoger ningun oro
    recogeOro(0, j) = 0  si i = 0, no hay cofres disponibles y cantidad de oro es 0

    Casos recursivos
    recogeOro(i, j) = recogeOro(i - 1, j) si cofres[i].profundidad + 2 * cofres[i].profundidad > j
    recogeOro(i, j) = max(recogeOro(i - 1, j), recogeOro(i - 1, j - (cofres[i].profundidad + 2 * cofres[i].profundidad)) 
                                                        + cofres[i].cantOro) si cofres[i].profundidad + 2 * cofres[i].profundidad <= j

    Coste en tiempo O(N * T)
    Coste en espacio O(N`* T)

  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

struct Cofre {
    int profundidad, cantOro;
};

void cazatesoros(vector<Cofre>& cofres, int T, int N) {
    vector<vector<int>> totalOro(N + 1, vector<int>(T + 1, 0));

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= T; j++) {

            if (cofres[i - 1].profundidad + (2 * cofres[i - 1].profundidad) > j) {
                totalOro[i][j] = totalOro[i - 1][j];
            }
            else {
                totalOro[i][j] = max(totalOro[i - 1][j], 
                    totalOro[i - 1][j - (cofres[i - 1].profundidad + (2 * cofres[i - 1].profundidad))] 
                    + cofres[i - 1].cantOro);
            }
        }
    }

    std::cout << totalOro[N][T] << "\n";

    //recorremos la matriz para saber qué cofres hemos seleccionado
    int tiempo = T, nCofres = 0;
    vector<bool> elegidos(N+1);
    for (int i = N; i >= 1; i--) {
        if (totalOro[i][tiempo] == totalOro[i - 1][tiempo]) {
            elegidos[i] = false;
        }
        else {
            elegidos[i] = true;
            tiempo -= cofres[i - 1].profundidad + (2 * cofres[i - 1].profundidad);
            nCofres++;
        }
    }

    std::cout << nCofres << "\n";

    if (nCofres > 0) {
        for (int i = 1; i <= N; i++) {
            if (elegidos[i]) {
                std::cout << cofres[i-1].profundidad << " " << cofres[i-1].cantOro << "\n";
            }
        }
    }
    std::cout << "---\n";
}

bool resuelveCaso() {
    int T, N;

    std::cin >> T >> N;

    if (!std::cin)
        return false;

    vector<Cofre> cofres;
    for (int i = 0; i < N; i++) {
        int profundidad, cantOro;
        std::cin >> profundidad >> cantOro;
        cofres.push_back({ profundidad, cantOro });
    }

    cazatesoros(cofres, T, N);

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