/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>

 /*@ <answer>
 *
 * cine(i,j) = maximo de minutos que puedo ver con las peliculas de i a N, sabiendo que la ultima pelicula que he visto 
 *             he terminado de verlo a la hora j
 *
 * caso base:
 *      cine(0, j) = 0   
 *
 * caso recursivo:
 *      cine(i, j) = max(cine(i - 1,j), cine(i-1, j - peliculas[i].fin) + peliculas[i].duracion) si peliculas[i].inicio <= j
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

using Matriz = vector<vector<int>>;

struct Pelicula {
    int inicio;
    int duracion;
    int fin;

    Pelicula(int i, int d) : inicio(i), duracion(d) {
        fin = i + d + 10;
    }
};

bool operator<(const Pelicula& a, const Pelicula& b) {
    return a.inicio < b.inicio;
}

void cine(const vector<Pelicula>& peliculas, int N) {
    int M = (24 * 60) + 10;
    //Matriz matriz(N + 1, vector<int>(M + 1, 0));
    vector<int> v(M + 1, 0);

    for (int i = N; i >= 1; --i) {
        for (int j = 0; j <= peliculas[i - 1].inicio; ++j) {
            if (peliculas[i - 1].fin <= M + 10)
                v[j] = std::max(v[j], v[peliculas[i - 1].fin] + peliculas[i - 1].duracion);
        }
    }
    
    cout << v[0] << "\n";

    // for (int i = 1; i <= N; ++i) {
    //     for (int j = 0; j <= M; ++j) {
    //         if (peliculas[i - 1].fin <= j && peliculas[i - 1].fin <= M + 10)
    //             matriz[i][j] = std::max(matriz[i - 1][j], matriz[i - 1][peliculas[i - 1].inicio] + peliculas[i - 1].duracion);
    //         else
    //             matriz[i][j] = matriz[i - 1][j];
    //     } 
    // 
    // }
    // 
    // cout << matriz[N][M - 10] << "\n";
}


bool resuelveCaso() {
    int N;

    cin >> N;

    if (N == 0)
        return false;

    vector<Pelicula> peliculas;
    int hora, min, duracion;
    char aux;

    for (int i = 0; i < N; i++) {
        cin >> hora >> aux >> min >> duracion;
        peliculas.push_back({hora * 60 + min, duracion});
    }

    sort(peliculas.begin(), peliculas.end());
    cine(peliculas, N);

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