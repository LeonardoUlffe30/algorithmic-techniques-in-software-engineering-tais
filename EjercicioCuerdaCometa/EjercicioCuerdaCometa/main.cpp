/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include "EnterosInf.h"

 /*@ <answer>
 * 
 * minCuerdas(i, j) = minimo numero de cuerdas para formar una cometa de longitud j con las longitudes de las cometas de tipo del 1 al i
 minCoste(i, j) = minimo coste para formar una cometa de longitud j considerando los costes de las cometas de tipo del 1 al i
 formas(i, j) = numero de formas para formar una cometa de longitud j con las longitud de las cometas de tipo del 1 al i

 Casos base:
 minCuerdas(i,0) = 0       si i >= 0, j = 0,   la longitud de la cometa es 0, entonces se necesita 0 cuerdas
 minCuerdas(0, j) = +INF   si i = 0, j > 0,   no hay cuerdas disponibles para formar una cometa de longitud j

 minCoste(i, 0) = 0        si i >= 0, j = 0,   la longitud de la cometa es 0, entonces coste es 0
 minCoste(0, j) = +INF     si i = 0, j > 0,    no hay cuerdas disponibles para formar una cometa de longitud j, entonces coste es 0

 formas(i, 0) = 1          si i >= 0, j = 0,   la longitud de la cometa es 0, entonces hay una 1 forma (escoger ninguna)
 formas(0, j) = 0          si i = 0, j > 0,    no hay cuerdas disponibles para formar una cometa de longitud, entonces formas es 0

 Casos recursivo
 minCuerdas(i, j) = minCuerdas(i - 1, j) si cuerda[i].longitud > j
 minCuerdas(i, j) = min(minCuerdas(i - 1, j),  minCuerdas(i, j - cuerda[i].longitud) + 1) si cuerda[i].longitud <= j

 minCoste(i, j) = minCoste(i - 1, j) si cuerda[i].longitud > j
 minCoste(i, j) = min(minCoste(i - 1, j), minCoste(i, j - cuerda[i].longitud) + cuerda[i].coste) si cuerda[i].longitud <= j

 formas(i, j) = formas(i - 1, j) si cuerda[i].longitud > j
 formas(i, j) = formas(i - 1, j) + formas(i, j - cuerda[i].longitud) si cuerda[i].longitud = j
 formas(i, j) = formas(i - 1, j) + formas(i - 1, j - cuerda[i].longitud) si cuerda[i].longitud < j

 Coste en tiempo O(N * L)
 Coste en espacio O(L) + O(L) + O(L) = O(3*L) = O(L)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

// n = longitudes de cordeles disponibles
// C = longitu de cometa deseada

struct Cordel {
    long long int longitud;
    long long int precio;
};

// void cuerdaCometa(const vector<Cuerda>& cuerdas, int N, int L) {
//     vector<vector<EntInf>> minCuerdas(N + 1, vector<EntInf>(L + 1, Infinito));
//     vector<vector<EntInf>> minCoste(N + 1, vector<EntInf>(L + 1, Infinito));
//     vector<vector<int>> formas(N + 1, vector<int>(L + 1, 0));
// 
//     minCuerdas[0][0] = 0;
//     minCoste[0][0] = 0;
//     formas[0][0] = 1;
//     for (int i = 1; i <= N; i++) {
//         minCuerdas[i][0] = 0;
//         minCoste[i][0] = 0;
//         formas[i][0] = 1;
//         for (int j = 1; j <= L; j++) {
// 
//             if (cuerdas[i - 1].longitud > j) {
//                 minCuerdas[i][j] = minCuerdas[i - 1][j];
//                 minCoste[i][j] = minCoste[i - 1][j];
//                 formas[i][j] = formas[i - 1][j];
//             }
//             else {
//                 minCuerdas[i][j] = min(minCuerdas[i - 1][j], minCuerdas[i][j - cuerdas[i - 1].longitud] + 1);
//                 minCoste[i][j] = min(minCoste[i - 1][j], minCoste[i][j - cuerdas[i - 1].longitud] + cuerdas[i - 1].coste);
//                 if (cuerdas[i - 1].longitud == j) {
//                     formas[i][j] = formas[i - 1][j] + formas[i][j - cuerdas[i - 1].longitud];
//                 }
//                 else {
//                     formas[i][j] = formas[i - 1][j] + formas[i - 1][j - cuerdas[i - 1].longitud];
//                 }
//             }
// 
//         }
//     }
// 
//     for (int i = 0; i <= L; i++)
//         cout << i << " ";
//     cout << "\n";
// 
//     for (int i = 0; i <= N; i++) {
//         for (int j = 0; j <= L; j++) {
//             cout << formas[i][j] << " ";
//         }
//         cout << "\n";
//     }
// 
//     cout << "Minimo numero de cuerdas para alcanzar longitud: " << minCuerdas[N][L] << "\n";
//     cout << "Minimo coste para alcanzar longitud: " << minCoste[N][L] << "\n";
//     cout << "Numero de formas para alcanzar longitud: " << formas[N][L] << "\n";
// 
// }

void construirCometa(const vector<Cordel>& cordeles, int N, int L) {
     // Para resolver el problema dinámicamente utilizaremos una matriz, guardara las soluciones a los subproblemas
    vector<bool> sePuede(L + 1, false);
    vector<long long int> maneras(L + 1, 0);
    vector<EntInf> minCordeles(L + 1, Infinito);
    vector<EntInf> costes(L + 1, Infinito);

    sePuede[0] = true;   // 0 cordeles forman un total de 0 en la longitud de la cometa
    maneras[0] = 1;  // Para formar 0 de longitud se requieren de 0 cordeles. 1 forma (conjunto vacio)
    minCordeles[0] = 0;
    costes[0] = 0;

    for (int i = 1; i <= N; ++i) { // Recorremos los cordeles
        for (int j = L; j >= 1; --j) {  // Recorremos todas las posibles longitudes anteriores a L
            if (j < cordeles[i - 1].longitud) {  // Tenemos el subproblema resuelto
                sePuede[j] = sePuede[j];
                maneras[j] = maneras[j];
                minCordeles[j] = minCordeles[j];
                costes[j] = costes[j];
            }
            else {  // No tenemos la subsolución (j >= cordeles[i - 1].longitud)
                sePuede[j] = sePuede[j] || sePuede[j - cordeles[i - 1].longitud];
                maneras[j] = maneras[j] + maneras[j - cordeles[i - 1].longitud]; // Entonces, sumamos las maneras de obtener la longitud j, junto a las maneras de obtener 
                minCordeles[j] = min(minCordeles[j], minCordeles[j - cordeles[i - 1].longitud] + 1);   // Obtenemos el mínimo.
                costes[j] = min(costes[j], costes[j - cordeles[i - 1].longitud] + cordeles[i - 1].precio);
            }
        }
    }

    if (sePuede[L])
        cout << "SI" << " " << maneras[L] << " " << minCordeles[L] << " " << costes[L];   
    else
        cout << "NO";
    cout << '\n';
}

bool resuelveCaso() {
    int N, L;

    std::cin >> N >> L;

    if (!std::cin)
        return false;

    int longitud, precio;
    vector<Cordel> cordeles;
    for (int i = 0; i < N; i++) {
        std::cin >> longitud >> precio;
        cordeles.push_back({ longitud, precio });
    }

    construirCometa(cordeles, N, L);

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