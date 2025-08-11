/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

 /*@ <answer>
 * Coste O(n * log n) donde n es el numero de partidos -> ordenamos las
 * dos vectores O(n * log n) + O(n * log n) = O(n * log n) y recorremos
 * todos los partidos O(n) para comparar y sumar
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

int resolver(vector<int>& rival, vector<int>& propio) {
    int sum = 0;
    bool pierde = false;

    std::sort(rival.begin(), rival.end());
    std::sort(propio.begin(), propio.end(), greater<int>());

    for (int i = 0; i < propio.size() && !pierde; i++) {
        if (propio[i] > rival[i]) {
            sum += (propio[i] - rival[i]);
        }
        else {
            pierde = true;
        }
    }

    return sum;
}

bool resuelveCaso() {
    int P;

    std::cin >> P;

    if (P == 0) return false;

    std::vector<int> rival;
    std::vector<int> propio;

    for (int i = 0; i < P; i++) {
        int valor;
        std::cin >> valor;
        rival.push_back(valor);
    }
    
    for (int i = 0; i < P; i++) {
        int valor;
        std::cin >> valor;
        propio.push_back(valor);
    }

    std::cout << resolver(rival, propio) << "\n";
    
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

    while(resuelveCaso());

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif
    return 0;
}