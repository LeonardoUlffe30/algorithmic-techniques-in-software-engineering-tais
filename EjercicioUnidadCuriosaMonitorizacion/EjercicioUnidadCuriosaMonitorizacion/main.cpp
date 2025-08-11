/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>
using namespace std;

/*@ <answer>
 * Implementamos una cola de prioridad de mínimos porque necesitamos
 * obtener el identificador del usuario con el menor momento y enviarle
 * despues de un cierto periodo. Luego de que le enviamos al usuario, debemos
 * volver a insertarlo en la cola sumandole el momento actual más el periodo.
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>
struct registro {
    int momento; // cuando le toca
    int id; // identificador (se utiliza en caso de empate)
    int periodo; // tiempo entre consultas
};

bool operator>(registro const& a, registro const& b) { // a = ya en cola, b = nuevo en la cola
    return a.momento > b.momento ||
        (a.momento == b.momento && a.id > b.id);
}

bool resuelveCaso() {
    int N;
    std::cin >> N;

    if (N == 0)
        return false;

    priority_queue<registro, vector<registro>, std::greater<registro>> cola_min;
    for (int i = 0; i < N; i++) {
        int periodo, id;
        std::cin >> id >> periodo;
        cola_min.push({ periodo, id, periodo });
    }

    int envios;
    std::cin >> envios;
    while (envios--) {
        auto e = cola_min.top();
        cola_min.pop();
        cout << e.id << "\n";
        e.momento += e.periodo;
        cola_min.push(e);
    }
    cout << "---\n";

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