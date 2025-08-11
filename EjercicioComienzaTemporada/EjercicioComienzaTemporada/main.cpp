/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

 /*@ <answer>
 * coste O(min(N, M)) donde N es el numero de jugadores y M es el numero
 * de equipaciones disponibles. Siempre recorremos hasta que llegue al minimo 
 * de esos dos
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

int camisetas(std::vector<int>& jug, std::vector<int>& equip) {
    std::sort(jug.begin(), jug.end(), std::less<int>());
    std::sort(equip.begin(), equip.end(), std::less<int>());

    int camisetasElegidas = 0, i = 0, j = 0;
    while (i < jug.size() && j < equip.size()) {
        if (jug[i] == equip[j] || jug[i] + 1 == equip[j]) {
            ++camisetasElegidas;
            ++i;
            ++j;
        }
        else {
            if (equip[j] - jug[i] > 1) i++; // si la camisa es más grande que la talla del jugador, pasamos al siguiente jugador
            else ++j; // si la camisma no es mas grande que la talla del jugador, pasamos a la siguiente camisa
        }
    }
    return jug.size() - camisetasElegidas;
}

bool resuelveCaso() {
    int N, M;

    std::cin >> N >> M;

    if (!std::cin)
        return false;

    int valor;
    std::vector<int> jug, equip;
    for (int i = 0; i < N; i++) {
        std::cin >> valor;
        jug.push_back(valor);
    }

    for (int i = 0; i < M; i++) {
        std::cin >> valor;
        equip.push_back(valor);
    }

    std::cout << camisetas(jug, equip) << "\n";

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