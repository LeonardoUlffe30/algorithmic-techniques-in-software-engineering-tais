/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
#include "ConjuntosDisjuntos.h"

using namespace std;

/*@ <answer>
 * Construimos el digrafo de N=100 vertices (0..99) y las aristas según el numero
 * de serpientes y escaleras exista.
 * Luego hacemos un recorrido en anchura con el objetivo de hallar el numero
 * de pasos minimos para llegar a la meta (vertice 99). En dicho recorrido
 * evaluamos para cada tirada del dado si cae en una serpiente, escalera o si
 * llega a la meta
 * Coste (V + A)
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

using Mapa = std::vector<string>; // grafo implícito en el mapa

class Petroleros {
private:
    int F, C; // tamanio del mapa
    int num; // numero de Petroleros
    int maxim; // tamanio de la mancha mas grande

    bool correcta(int i, int j) const {
        return 0 <= i && i < F && 0 <= j && j < C;
    }

    const vector<pair<int, int>> dirs = { {0,1},{0,-1}, {1,0},{-1,0},{1,1},{1,-1},{-1,1},{-1,-1} };

public:
    Petroleros(ConjuntosDisjuntos& cd, const Mapa& M) : F(M.size()), C(M[0].size()), num(0), maxim(0) {
        bool maxEncontrado = false;
        for (int i = 0; i < F; i++) {
            for (int j = 0; j < C; j++) {
                int posCasilla = i * C + j;
                if (M[i][j] == '#') {
                    maxEncontrado = true;
                    for (auto d : dirs) {
                        int ni = i + d.first, nj = j + d.second;
                        int posCasillaDir = ni * C + nj;
                        if (correcta(ni, nj) && M[ni][nj] == '#' && !cd.unidos(posCasilla, posCasillaDir)) {
                            cd.unir(posCasilla, posCasillaDir);
                            maxim = std::max(maxim, cd.cardinal(posCasilla));
                        }
                    }
                }
            }
        }
        if (maxEncontrado && maxim == 0) maxim = 1;
    }

    void recalcularMaximo(ConjuntosDisjuntos& cd, Mapa& M, int f, int c) {
        if (maximo() == 0) maxim = 1;
        M[f][c] = '#';
        int posCasilla = f * C + c;
        for (auto d : dirs) {
            int ni = f + d.first, nj = c + d.second;
            int posCasillaDir = ni * C + nj;
            if (correcta(ni, nj) && M[ni][nj] == '#' && !cd.unidos(posCasilla, posCasillaDir)) {
                cd.unir(posCasilla, posCasillaDir);
                maxim = std::max(maxim, cd.cardinal(posCasilla));
            }
        }
    }
    
    int maximo() {
        return maxim;
    }
};

bool resuelveCaso() {
    int F, C;

    std::cin >> F >> C;

    if (!std::cin)
        return false;

    ConjuntosDisjuntos cd(F * C); // implementación por tamaño y compresion de caminos

    Mapa mapa(F);
    for (string& linea : mapa)
        std::cin >> linea;

    Petroleros pt(cd, mapa);

    std::cout << pt.maximo() << " ";

    int casos, f, c;
    std::cin >> casos;

    for (int i = 0; i < casos; i++) {
        std::cin >> f >> c;
        pt.recalcularMaximo(cd, mapa, f - 1, c - 1);
        std::cout << pt.maximo() << " ";
    }
    std::cout << "\n";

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