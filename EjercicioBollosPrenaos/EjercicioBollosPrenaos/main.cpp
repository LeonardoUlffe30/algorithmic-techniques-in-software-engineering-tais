/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

 /*@ <answer>
 * EXPLICACION:
 * El problema se resuelve mediante programacion dinamica ascendente, resolviendo primero los casos mas pequeños 
 * para obtener la solucion final.
 * Coste en tiempo O(N*M^2) porque se recorre toda la matriz y se calculan todos los casos
 * Coste en espacio O(M) por el vector utilizado
 * 
 * RECURRENCIA:
 * 
 * beneficio(i, j) = maximo beneficio que se puede obtener con los chorizos del 1 al i tiendo j masa de pan
 * 
 * Casos bases:
 * beneficio(0, j) = 0  si i = 0, j > 0 no quedan chorizos para hacer bollos
 * beneficio(i, 0) = 0  si i > 0, j = 0 no queda masa para hacer los bollos
 * 
 * Casos recursivos:
 * beneficio(i, j) =  beneficio(i - 1, j) si bollos[i].masa > j 
 * beneficio(i, j) = max(beneficio(i - 1, j), beneficio(i - 1, j - k * bollos[i].masa) + k * bollos[i].precio) 
                                            siendo 1 <= k < min(j/bollos[i].masa, bollos[i].maxChorizo / bollos[i].chorizo)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;
using Matriz = vector<vector<int>>;

struct Bollo {
    int maxChorizo;
    int chorizo;
    int masa;
    int precio;
};

void resolver(const vector<Bollo>& bollos, int N, int M) {
    /*
        Matriz matriz(N + 1, vector<int>(M + 1, 0));

        for (int i = 1; i <= N; i++) {
            for (int j = 1; j <= M; j++) {
                if (bollos[i - 1].masa > j) {
                    matriz[i][j] = matriz[i - 1][j];
                }
                else {
                    int cantBollos = min(j / bollos[i - 1].masa, bollos[i - 1].maxChorizo / bollos[i - 1].chorizo);
                    for (int k = 1; k <= cantBollos; k++) {
                        matriz[i][j] = max(matriz[i - 1][j], matriz[i - 1][j - k * bollos[i - 1].masa] + k * bollos[i - 1].precio);
                    }
                }
            }
        }

        cout << matriz[N][M] << "\n";
    */
    
    vector<int> v(M + 1, 0);

    for (int i = 1; i <= N; i++) {
        for (int j = M; j >= 0; j--) {
            if (bollos[i - 1].masa > j) {
                v[j] = v[j];
            }
            else {
                int cantBollos = min(j / bollos[i - 1].masa, bollos[i - 1].maxChorizo / bollos[i - 1].chorizo);
                for (int k = 1; k <= cantBollos; k++) {
                    v[j] = max(v[j], v[j - k * bollos[i - 1].masa] + k * bollos[i - 1].precio);
                }
            }
        }
    }

    cout << v[M] << "\n";
    
}

bool resuelveCaso() {
    int N, M;

    cin >> N >> M;

    if (!cin) return false;

    vector<Bollo> bollos(N);
    
    for (int i = 0; i < N; i++)
        cin >> bollos[i].maxChorizo >> bollos[i].chorizo >> bollos[i].masa >> bollos[i].precio;

    resolver(bollos, N, M);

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