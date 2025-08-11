/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <math.h>
#include <climits>

 /*@ <answer>
 *
 * f(i,j) = el mínimo número de elementos necesarios para alcanzar j usando los primeros i elementos.
 *
 * caso base:
 *      f(i, 0) = 0
 *      f(0, j) = infinito
 *
 * caso recursivo:
 *      f(i, j) = min(f(i-1, j), k + f(i-1, j - k * v[i - 1]) | 0 <= k <= min(c[i - 1], j / v[i - 1]) )    si i, j > 0
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

using Matriz = vector<vector<int>>;

class Problema {
public:
    Problema(vector<int>& actividades, int suma) : actividades(actividades), 
        matriz(actividades.size() + 1, vector<int>(suma + 1, -1)), total(suma) {

    }

    int duracion(int k, int a1) {
        // Matriz de la programación dinámica
        int& celda = matriz[k][a1];

        if (celda == -1) {  // valor no calculado todavía
            if (k == actividades.size())    // caso base
                celda = max(a1, total - a1);
            else    // caso recursivo
                celda = min(duracion(k + 1, a1 + actividades[k - 1]),
                    duracion(k + 1, a1));
        }

        return celda;
    }

private:
    vector<int> actividades;
    Matriz matriz;
    int total;
};


bool resuelveCaso() {
    int N;

    cin >> N;

    if (!cin)
        return false;

    vector<int> actividades(N);
    int suma = 0;

    for (int i = 0; i < N; i++) {
        cin >> actividades[i];
        suma += actividades[i];
    }

    Problema problema(actividades, suma);

    cout << problema.duracion(1, 0) << "\n";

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