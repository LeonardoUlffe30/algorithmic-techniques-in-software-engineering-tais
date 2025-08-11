/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

 /*@ <answer>
 * Coste O(n*log n) por operaciones de push y pop (log n) y porque
 * recorremos todos los edificios (n) para colocar posibles tuneles
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

struct Trabajo {
    int inicio;
    int fin;

};

bool operator<(const Trabajo& a, const Trabajo& b) {
    return a.inicio < b.inicio;
}

int resolver(vector<Trabajo>& trabajos, int C, int F) {
    int cont = 0;
    int cubre = false, imposible = false;
    int izq = C, der = C;

    for (int i = 0; i < trabajos.size() && der < F && !imposible; i++) {
        if (trabajos[i].inicio <= izq) {
            if (trabajos[i].fin > der) {
                der = trabajos[i].fin;
                cubre = true;
            }
        }
        else {
            if (cubre) {
                cont++;
                izq = der;
                cubre = false;
                i--;
            }
            else {
                imposible = true;
                cont = -1;
            }
        }
    }

    if (cubre) cont++;
    if (der < F) cont = -1;

    return cont;
}

bool resuelveCaso() {
    int C, F, N;

    std::cin >> C >> F >> N;

    if (C == 0 && F == 0 && N == 0)
        return false;

    std::vector<Trabajo> trabajos;

    for (int i = 0; i < N; i++) {
        int a, b;
        std::cin >> a >> b;
        trabajos.push_back({ a,b });
    }

    std::sort(trabajos.begin(), trabajos.end());

    int sol = resolver(trabajos, C, F);
    if(sol == -1) 
        std::cout << "Imposible\n";
    else
        std::cout << sol << "\n";
        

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