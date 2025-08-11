/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107 
 *@ </authors> */

#include <iostream>
#include <fstream>
using namespace std;

#include <queue> // propios o los de las estructuras de datos de clase

/*@ <answer>
 * Declaramos una cola de prioridad de mínimos para ir sumando los mínimos
 * al preguntar por el top. Además, vamos agregando la suma auxiliar (esfuerzo auxiliar)
 * en la misma cola. Coste O(n * log n) porque verificamos n respecto al tamaño de la cola
 * y en cada vuelta tenemos coste logarítmico
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

long long int resolver(priority_queue<long long int, vector<long long int>, greater<long long int>>& cola) {
    long long int suma_sol = 0;
    long long int suma_aux = 0;
    while (cola.size() > 1) {
        long long int elem1 = cola.top(); // O(1)
        cola.pop(); // O(log n)
        long long int elem2 = cola.top(); 
        cola.pop();
        suma_sol = suma_sol + elem1 + elem2;
        suma_aux = elem1 + elem2;
        cola.push(suma_aux); // O(log n)
    }
    cola.pop();
    return suma_sol;
}


bool resuelveCaso() {
    long long int N, valor;
    std::cin >> N;

    if (N == 0)
        return false;

    // La cola de prioridad de C++ es por defecto de máximos (comparador less) de C++. Solo primer parametro es obligatorio
    priority_queue<long long int, vector<long long int>, greater<long long int>> cola_min;
    for (int i = 0; i < N; i++) {
        cin >> valor;
        cola_min.push(valor);
    }

    long long int sol = resolver(cola_min);
    cout << sol << '\n';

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