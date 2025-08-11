/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <queue>

using namespace std;

/*@ <answer>
 * Se requiere de un struct con campos de indice, numVotos, numEscanios y coef
 * para hacer los calculos. Utilizamos una cola de prioridad de maximos ya que la 
 * prioridad se basa en mayor coeficiente, si empate, entonces mayor votos, si empate, entonces menor indice
 * También utilizamos un vector que incrementa los numeros de escanios al mismo tiempo
 * que se incrementa aquel de la cola de prioridad. Este vector sirve para
 * mostrar el output en el mismo orden que ingresaron las candidaturas.
 * Coste (n log n) porque damos escanios vueltas (n) y en cada vuelta
 * hay operaciones de pop y push (log n)
 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Partido {
    int indice;
    int numVotos;
    int numEscanios;
    double coef;

    bool operator<(const Partido& otro) const {
        if (coef == otro.coef) {
            if (numVotos == otro.numVotos) {
                return indice > otro.indice;
            }
            return numVotos < otro.numVotos;
        }
        return coef < otro.coef;
    }
};

bool resuelveCaso() {
    int nCandidaturas, nEscanios;
    std::cin >> nCandidaturas >> nEscanios;
    if (nCandidaturas == 0 && nEscanios == 0)
        return false;

    vector<int> escanios(nCandidaturas, 0);
    priority_queue<Partido, vector<Partido>> cola_max;
    for (int i = 0; i < nCandidaturas; i++) {
        int votos;
        std::cin >> votos;
        cola_max.push({ i, votos, 0, (double)votos });
    }
    
    while (nEscanios > 0) {
        Partido partido = cola_max.top();
        cola_max.pop();
        escanios[partido.indice]++;
        partido.numEscanios++;
        partido.coef = ((double) partido.numVotos) / (1.0 + (double)partido.numEscanios);
        cola_max.push(partido);
        nEscanios--; // decrementa los escanios
    }

    for (auto i : escanios) {
        std::cout << i << " ";
    }
    std::cout << "\n";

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
