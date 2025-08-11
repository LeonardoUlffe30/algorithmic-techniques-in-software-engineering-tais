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
 * vacas(i,j) = maxima cantidad de comida que puede comer con los cubos desde el i al j (ambos inclusive)
 * 
 * aibo(i, j) = {   vacas(i,j)           si cubos[i] = cubos[j]
 *					max { vacas(i+1, j), vacas(i, j-1) } si cubos[i] < cubos[j]
 *
 * Caso base
 * si i > j, 0 -> ya no hay cubos 
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

using Matriz = vector<vector<int>>;

void vacas(const vector<int>& cubos, int N) {
    Matriz matriz(N, vector<int>(N, 0));

    // Inicializa la diagonal principal y su diagonal superior
    for (int i = 0; i < N; ++i)
        matriz[i][i] = cubos[i]; // come del único cubo

    for (int j = 1; j < N; ++j)
        matriz[j - 1][j] = max(cubos[j - 1], cubos[j]);

    // Recorremos diagonales i + d = j
    for (int d = 2; d < N; ++d) { // diagonales (columna donde empiezan)
        for (int i = 0; i < N - d; ++i) { // fila en la diagonal
            int j = i + d; // columna

            // Comemos del cubo de la izquierda
            matriz[i][j] = cubos[i] + (cubos[i + 1] >= cubos[j]
                ? matriz[i + 2][j]        // Devoradora come izquierda
                : matriz[i + 1][j - 1]);  // Devoradora come derecha

            // Comemos del cubo de la derecha
            matriz[i][j] = max(matriz[i][j], cubos[j] + (cubos[i] >= cubos[j - 1]
                ? matriz[i + 1][j - 1]    // Devoradora come izquierda
                : matriz[i][j - 2]));     // Devoradora come derecha
        }
    }

    cout << matriz[0][N - 1] << "\n";
}

bool resuelveCaso() {
    int N;

    std::cin >> N;

    if (N == 0)
        return false;

    vector<int> cubos(N);
    for (int i = 0; i < N; i++)
        cin >> cubos[i];

    vacas(cubos, N);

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