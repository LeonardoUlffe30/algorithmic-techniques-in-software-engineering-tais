/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

 /*@ <answer>
 * Coste (N) donde N es el numero de los agujeros a tapar
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

// coste O(n) donde n es el numero de enemigos (o numero de defensas)
// ya que siempre damos n vueltas
int nosInvaden(std::vector<int>& enem, std::vector<int>& def) {
    std::sort(enem.begin(), enem.end(), std::less<int>());
    std::sort(def.begin(), def.end(), std::less<int>());

    int victorias = 0, i = 0, j = 0, n = enem.size(); // n puede ser tambien def.size()
    while (i < n && j < n) {
        if (def[j] >= enem[i]) {
            ++victorias;
            ++i;
        }
        ++j;
    }
    return victorias;
}

bool resuelveCaso() {
    int N;

    std::cin >> N;

    if (!std::cin)
        return false;

    int valor;
    std::vector<int> enem, def;
    for (int i = 0; i < N; i++) {
        std::cin >> valor;
        enem.push_back(valor);
    }

    for (int i = 0; i < N; i++) {
        std::cin >> valor;
        def.push_back(valor);
    }

    std::cout << nosInvaden(enem, def) << "\n";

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