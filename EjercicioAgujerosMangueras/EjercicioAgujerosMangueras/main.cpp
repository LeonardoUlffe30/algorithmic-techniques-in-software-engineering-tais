/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>

 /*@ <answer>
 * Coste (N) donde N es el numero de los agujeros a tapar
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

int taparManguera(const std::vector<int>& D, int L) {
    int inicio = D[0];//empieza en el primer agujero
    int nParches = 1;

    for (int i = 0; i < D.size(); i++) {
        if (D[i] > inicio + L) {
            nParches++;
            inicio = D[i];
        }
    }
    return nParches;
}

bool resuelveCaso() {
    int N,L;

    std::cin >> N >> L;

    if (!std::cin)
        return false;

    int valor;
    std::vector<int> agujeros;
    for (int i = 0; i < N; i++) {
        std::cin >> valor;
        agujeros.push_back(valor);
    }

    std::cout << taparManguera(agujeros, L) << "\n";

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