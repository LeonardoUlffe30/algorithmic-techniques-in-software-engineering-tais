/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <climits>
#include <queue>

 /*@ <answer>
 * El problema pide encontrar la posicion en la cola para coger el comic con menor indice de todos. Para ello, las pilas de
 * comics lo hemos almacenado en un vector de vectores en el cual la primera dimension es N y la segunda dimension es variable segun
 * K. Utilizamos una cola de prioridad de minimos (id) e insertamos los id, el numero de pila, y la posicion en la pila de los 
 * ultimos comics en cada pila. Tenemos un contador de posicion y una variable de mejorPosicion para actualizar este ultimo si encontramos
 * un menor id.
 * 
 * Coste en tiempo O(N*log K)
 * Coste en espacio adicional O(N)
 *
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;
using Matriz = vector<vector<int>>;

struct Comic {
    int id;
    int pila;
    int pos;
};

// a es un elemeneto existente en el heap y b es aquel comparandose con a 
// para determinar su prioridad
bool operator<(const Comic& a, const Comic& b) { 
    return b.id < a.id; 
}

int coleccionando() {
    return 0;
}

bool resuelveCaso() {
    int N;

    cin >> N;

    if (!cin) return false;

    Matriz pilas(N);
    
    priority_queue<Comic> pq;

    for (int i = 0; i < N; i++) {
        int K, valor;
        
        cin >> K;

        for (int j = 0; j < K; j++) {
            cin >> valor;
            pilas[i].push_back(valor);
        }
        pq.push({ pilas[i].back(), i, K - 1 });
    }

    int posicion = 0, mejorPosicion = 0, menor = INT_MAX;
    bool mejorComic = false;

    while (!pq.empty() && !mejorComic) {
        Comic c = pq.top(); pq.pop();
        posicion++;
        if (c.id == 1) {
            mejorPosicion = posicion;
            mejorComic = true;
            
        } else {
            if (c.id < menor) {
                menor = c.id;
                mejorPosicion = posicion;
            }

            if (c.pos > 0)
                pq.push({ pilas[c.pila][c.pos - 1], c.pila, c.pos - 1 });
        }

    }

    cout << mejorPosicion << "\n";
    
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