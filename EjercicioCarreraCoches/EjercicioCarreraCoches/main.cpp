/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

 /*@ <answer>
 * Coste O(n) donde n es el numero de pilas disponibles
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

int resolver(vector<int>& pilas, int V) {
    int parejas = 0, i = 0, j = pilas.size() - 1;

    std::sort(pilas.begin(), pilas.end());

    while (i < j) {
        if (pilas[i] + pilas[j] >= V) {
            i++;
            j--;
            parejas++;
        }
        else {
            i++;
        }
    }

    return parejas;
}

void resuelveCaso() {
    int N, V;

    std::cin >> N >> V;

    std::vector<int> pilas;

    for (int i = 0; i < N; i++) {
        int valor;
        std::cin >> valor;
        pilas.push_back(valor);
    }

    std::cout << resolver(pilas, V) << "\n";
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
    std::cin >> casos;

    for (int i = 0; i < casos; i++)
        resuelveCaso();

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}