/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "Grafo.h"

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

using Mapa = std::vector<string>; // grafo implícito en el mapa

class Manchas {
private:
    int F, C; // tamanio del mapa
    std::vector<std::vector<bool>> visit; // visit[i][j] = se ha visitado el pixel <i,j>?
    int num; // numero de manchas
    int maxim; // tamanio de la mancha mas grande

    bool correcta(int i, int j) const {
        return 0 <= i && i < F && 0 <= j && j < C;
    }

    const vector<pair<int, int>> dirs = { {1,0}, {0,1}, {-1,0}, {0,-1} };

    int dfs(const Mapa& M, int i, int j) {
        visit[i][j] = true;
        int tam = 1;
        for (auto d : dirs) {
            int ni = i + d.first, nj = j + d.second;
            if (correcta(ni, nj) && M[ni][nj] == '#' && !visit[ni][nj]) {
                tam += dfs(M, ni, nj);
            }
        }
        return tam;
    }

public:
    Manchas(const Mapa& M) : F(M.size()), C(M[0].size()), visit(F, std::vector<bool>(C, false)), num(0), maxim(0) {
        for (int i = 0; i < F; i++) {
            for (int j = 0; j < C; j++) {
                if (!visit[i][j] && M[i][j] == '#') {
                    ++num;
                    int nuevoTam = dfs(M, i, j);
                    maxim = std::max(maxim, nuevoTam);
                }
            }
        }
    }

    int numero() const {
        return num;
    }

    int maximo() const {
        return maxim;
    }
};

bool resuelveCaso() { // O(F*C)
    int F, C;

    std::cin >> F >> C; // numero de filas y columnas

    if (!std::cin) 
        return false;

    Mapa mapa(F);

    // leemos la imagen
    for (string& linea : mapa)
        std::cin >> linea;

    // la analizamos
    Manchas manchas(mapa);
    std::cout << manchas.numero() << ' ' << manchas.maximo() << "\n";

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