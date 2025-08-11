/**
* struct Festival { int precio, int grupos }
* 
* grupos (k, p) = n° max grupos ver con p perteneciente y limitando primeros k festivales
* 
* grupos(k, 0) = 0
* grupos(0, p) = 0
* grupos(k, p) = grupos(k-1, p)
* grupos(k, p) = max { grupos(k-1, p), grupos(k-1, p - Ck) + gk }
*/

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
    Coste en tiempo O(N*P), donde N es número de festivales distintos y P el presupuesto de Sergio.
    Coste en espacio O(P), donde P el presupuesto de Sergio.

    Recurrencia del ejercicio:

    conciertos(i,j) = es el número de conciertos de i festivales que podemos ver con el presupuesto j

                        { conciertos(i,0) = 0
    conciertos(i,j) =   { conciertos(0,j) = 0
                        { conciertos(i-1,j)                                                     si precio[i] < j
                        { max(conciertos(i-1,j), conciertos(i,j-precio[i]) + grupos[i])         si precio[i] >= j

     Dos casos bases:
     - El primero es el caso en el que tiene festivales seleccionados, pero no tiene presupuesto para ver ninguno, 
       entonces, no necesitamos ver conciertos: conciertos(i,0) = 0

     - El segundo es el caso en el que tiene presupuesto para ver festivales, pero no tiene ningún festival seleccionado,
       entonces no necesitariamos ver conciertos: conciertos(0,j) = 0

     Dentro de los casos recursivos, podemos distinguir otros dos:
     - Si el precio de dicho festival es menor que el dinero del que dispone, entonces solo podremos buscar
       soluciones que no utilicen el festival i, y lo hagan mejor posible con el resto de festivales, del 1 al i-1:
       conciertos(i,j) = conciertos(i-1,j)  si precio[i] < j

     - Si el precio de dicho festival es mayor o igual que el dinero del que dispone, probamos dos opciones:
        Intentar ver el máximo número de festivales con el presupuesto j, sin ver el festival i
                                                    ó
        Usarlo e intentar conseguir el resto (j - precio[i]) con los mismos festivales (del 1 al i), habiendo sumado el número
        de grupos que participan en el festival i (grupos[i]).

        Nos quedamos con la menjor solución, la mayor:

        conciertos(i,j) = max(conciertos(i-1,j), conciertos(i,j-precio[i]) + grupos[i])   si precio[i] >= j


    Implementamos la función de manera ascendente rellenando la tabla de tamaño (N+1)(P+1), de arriba a abajo y de izquierda a derecha.
    Es ascendente ya que recorres de los que tienen menor presupuesto a los que más tienen.

    Una vez rellena podemos reconstruir la solución retrocediendo desde la última casilla.
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

struct Festival {
    int grupos, precio;
};

// void concierto(const vector<Festival>& festivales, int N, int P) {
//     vector<vector<int>> matriz(N + 1, vector<int>(P + 1, 0));
// 
//     matriz[0][0] = 0;
//     for (int i = 1; i <= N; i++) {
//         matriz[i][0] = 0;
//         for (int j = 1; j <= P; j++) {
//             if (festivales[i - 1].precio > j) {
//                 matriz[i][j] = matriz[i - 1][j];
//             }
//             else {
//                 matriz[i][j] = max(matriz[i - 1][j], matriz[i - 1][j - festivales[i - 1].precio] + festivales[i - 1].grupos);
//             }
// 
//         }
//     }
// 
//     cout << matriz[N][P] << "\n";
// }

void vamosConcierto(vector<Festival>& festivales, int P, int N) {
    //vector<vector<int>> visitar(N + 1, vector<int>(P + 1, 0));
    //
    //for (int i = 1; i <= N; i++) {
    //    for (int j = 1; j <= P; j++) {
    //        if (j >= festivales[i - 1].precio) visitar[i][j] = max(visitar[i - 1][j], visitar[i - 1][j - festivales[i - 1].precio] + festivales[i - 1].grupos);
    //        else visitar[i][j] = visitar[i - 1][j];
    //    }
    //}
    //
    //std::cout << visitar[N][P] << "\n";

    vector<int> visitar(P + 1, 0);
    for (int i = 1; i <= N; i++) {
        for (int j = P; j >= festivales[i-1].precio; j--) {
            visitar[j] = max(visitar[j], visitar[j - festivales[i - 1].precio] + festivales[i - 1].grupos);
        }
    }
    
    std::cout << visitar[P] << "\n";
}

bool resuelveCaso() {
    int P, N;

    std::cin >> P >> N;

    if (!std::cin)
        return false;

    vector<Festival> conciertos;
    for (int i = 0; i < N; i++) {
        int grupos, precio;
        std::cin >> grupos >> precio;
        conciertos.push_back({ grupos, precio });
    }

    vamosConcierto(conciertos, P, N);
    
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