/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

 /*@ <answer>
 * 
 * aibo(w) = mínimo numero de letras que hay que añadir para hacer w palindromo
 * aibo(a) = 0
 * aibo(a1...an) = { aibo(a2....an-1) si a1 = an
 *					min { aibo(a1...an-1), aibo(a2...an) } + 1 si a1 != an
 *
 * Caso base
 * si i > j, 0 -> no hay palabra
 * 
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

using Matriz = vector<vector<int>>;

int aifobia(string palabra, int i, int j, Matriz& matriz) {
    int& res = matriz[i][j];
    if (res == -1) {
        if (i == j) res = 0;
        else if (i > j) res = 0;
        else if (palabra[i] == palabra[j])
            res = aifobia(palabra, i + 1, j - 1, matriz);
        else
            res = min(aifobia(palabra, i, j - 1, matriz), aifobia(palabra, i + 1, j, matriz)) + 1;
    }
    return res;
}

string reconstruir(string palabra, int i, int j, const Matriz& matriz) {
    if (i > j) return {};
    if (i == j) return { palabra[i] };
    if (palabra[i] == palabra[j])
        return palabra[i] + reconstruir(palabra, i + 1, j - 1, matriz) + palabra[j];
    else if (matriz[i][j] == matriz[i][j - 1] + 1) 
        return palabra[j] + reconstruir(palabra, i,j-1, matriz) + palabra[j];
    else
        return palabra[i] + reconstruir(palabra, i+1, j, matriz) + palabra[i];
}

bool resuelveCaso() {
    string palabra;

    std::cin >> palabra;

    if (!std::cin)
        return false;

    int N = palabra.length();
    Matriz matriz(N, vector<int>(N, -1));

    aifobia(palabra, 0, N-1, matriz);
    cout << matriz[0][N-1] << " " << reconstruir(palabra, 0, N - 1, matriz) << "\n";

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