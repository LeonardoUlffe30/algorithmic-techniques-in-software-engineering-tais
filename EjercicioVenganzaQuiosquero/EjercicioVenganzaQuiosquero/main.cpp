/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>

 /*@ <answer>
 * Se ha implementado un algoritmo voraz donde cada elemento es evaluado una 
 * única vez. Coste O(N) donde N es el numero de resistencias de la caja
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

long long int resolver(int N, long long int S) {
    int cont = 1;
    long long int num = 1;
    long long int sum = 1;

    while (cont < N) {
        num++;
        if(S - num <= 0) {
            sum += num;
            cont++;
        }
        else {
            if (S - num >= num) {
                sum += num;
                cont++;
            }
        }
    }

    return sum;
}

bool resuelveCaso() {
    int N;
    long long int S;

    std::cin >> N >> S;

    if (!std::cin)
        return false;

    std::cout << resolver(N, S) << endl;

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