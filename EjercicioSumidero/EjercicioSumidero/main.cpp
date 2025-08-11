/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <deque>
#include "Digrafo.h"

using namespace std;

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Sumidero {
private:
    std::vector<std::vector<bool>> g;
    std::vector<bool> candidatos;
    bool sumid;
    int vertice;

    void leerGrafo(int m) {
        for (int i = 0; i < m; i++) {
            int a, b;
            std::cin >> a >> b;
            g[a][b] = true;
        }
    }

public:
    Sumidero(int n, int m) : g(n, std::vector<bool>(n, false)), candidatos(n, true), sumid(true) {
        if (n == 1) {
            sumid = true;
            vertice = 0;
            return;
        }

        leerGrafo(m);
        
        bool posibleSum = false;
        int candidato = 0;
        for (int v = 1; v < n; v++) {
            if (g[candidato][v]) {
                candidato = v;
            }
        }

        vertice = candidato;

        for (int i = 0; sumid && i < n; i++) {
            if (candidato != i) {
                if (g[candidato][i]) sumid = false;
                if (!g[i][candidato]) sumid = false;
            }
        }
    }

    void mostrar() {
        if (sumid) std::cout << "SI " << vertice;
        else std::cout << "NO";
        std::cout << "\n";
    }
};

bool resuelveCaso() {
    int V, A;

    std::cin >> V >> A;

    if (!std::cin)
        return false;

    Sumidero s(V, A);

    s.mostrar();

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