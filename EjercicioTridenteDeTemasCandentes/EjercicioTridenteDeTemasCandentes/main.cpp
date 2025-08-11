/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <unordered_map>
#include "IndexPQ.h"

using namespace std;

/*@ <answer>
¨* 
 @ </answer> */

 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Tema {
    int idEvento;
    int citas;
};

struct ComparadorTendencia {
    bool operator()(const Tema& a, const Tema& b) const { // b ya están en el montículo
        if (a.citas == b.citas)
            return a.idEvento > b.idEvento;
        return a.citas > b.citas;
    }
};

bool resuelveCaso() {
    int eventos;

    std::cin >> eventos;

    if (!std::cin)
        return false;

    string tipo;
    string tema;
    int citas;

    unordered_map<string, int> temasToIndex; // mapea tema a un ID
    unordered_map<int, string> indexToTema; // mapea ID a un tema
    IndexPQ<Tema, ComparadorTendencia> pq(eventos, ComparadorTendencia());

    for (int i = 0; i < eventos; i++) {
        std::cin >> tipo;
        cin.ignore();
        if (tipo != "TC") {
            std::cin >> tema >> citas;
            if (temasToIndex.count(tema) == 0) { // si no esta en mapa, entonces no esta en cola
                temasToIndex.insert({tema, i}); // se asigna el id al tema
                indexToTema.insert({ i, tema }); // se asigna el tema al id
                pq.push(i, { i, citas }); // agregamos a la cola de prioridad variable
            }
            else { // si esta en mapa, entonces esta en la cola
                if (tipo == "C") { // actualizamos con mas citas correspondiente al indice del tema en la cola de prioridad
                    pq.update(temasToIndex[tema], 
                        { i, pq.priority(temasToIndex[tema]).citas + citas });
                }
                else { // actualizamos con menos citas correspondiente al indice del tema en la cola de prioridad
                    pq.update(temasToIndex[tema], 
                        { pq.priority(temasToIndex[tema]).idEvento, pq.priority(temasToIndex[tema]).citas - citas });
                }
            }
        }
        else {
            vector<pair<int,Tema>> topTemas; // Para almacenar los tres primeros temas

            for (int j = 0; j < 3 && !pq.empty() && pq.top().prioridad.citas > 0; j++) {
                Tema top = pq.top().prioridad;
                std::cout << j + 1 << " " << indexToTema[pq.top().elem] << "\n";
                topTemas.push_back({ pq.top().elem, top });
                pq.pop(); 
            }

            for (const auto& t : topTemas) { // Restaurar los temas al montículo
                pq.push(t.first, t.second);
            }
        }

    }
    std::cout << "---\n";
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