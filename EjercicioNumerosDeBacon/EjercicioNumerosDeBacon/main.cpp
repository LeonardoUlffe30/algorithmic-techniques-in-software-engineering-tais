/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <queue>
#include "Grafo.h"

using namespace std;

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class CaminoMasCorto {
private:
    std::vector<bool> visit;
    std::vector<int> ant;
    std::vector<int> dist;
    int s;

public:
    CaminoMasCorto(Grafo const& g, int s) : visit(g.V(), false), ant(g.V()), dist(g.V()), s(s) {
        bfs(g);
    }

    // ¿Hay camino del origen a v?
    bool hayCamino(int v) const {
        return visit[v];
    }

    // numero de aristas entre s y v
    int distancia(int v) const {
        return dist[v];
    }

    void bfs(Grafo const& g) {
        std::queue<int> q;
        dist[s] = 0; visit[s] = true;
        q.push(s);
        while (!q.empty()) {
            int v = q.front(); 
            q.pop();
            for (int w : g.ady(v)) {
                if (!visit[w]) {
                    ant[w] = v;
                    dist[w] = dist[v] + 1; 
                    visit[w] = true;
                    q.push(w);
                }
            }
        }
    }
};

bool resuelveCaso() {
    int P;

    std::cin >> P;

    if (!std::cin)
        return false;

    int A, N, cont = P;
    string pelicula, nombre;

    unordered_map<string, int> pel_actor_to_index; // mapa de nombres de actores a sus indices
    unordered_map<int, string> index_to_actor; // vector para obtener nombre de actor dado su indice
    vector<vector<int>> indices_peliculas(P); // matriz[i][j] = en la pelicula i en la posicion j obtendremos el id del primer actor

    int actorCount = P;

    for (int i = 0; i < P; i++) {
        std::cin >> pelicula >> A;

        pel_actor_to_index[pelicula] = i;
        index_to_actor[i] = pelicula;

        indices_peliculas[i].resize(A);

        for (int j = 0; j < A; j++) {
            std::cin >> nombre;

            if (pel_actor_to_index.count(nombre) == 0) {
                pel_actor_to_index[nombre] = actorCount;
                index_to_actor[actorCount] = nombre;
                actorCount++;
            }
            
            indices_peliculas[i][j] = pel_actor_to_index[nombre]; // guardamos el indice del actor
        }
    }

    // conectamos aristas entre actores y peliculas
    Grafo g(actorCount);

    for (int i = 0; i < P; i++) {
        for (int j = 0; j < indices_peliculas[i].size(); j++) {
            g.ponArista(i, indices_peliculas[i][j]);
        }
    }

    if (pel_actor_to_index.count("KevinBacon") == 0) {
        std::cin >> N;
        for (int i = 0; i < N; i++) {
            std::cin >> nombre;
            std::cout << nombre << " INF\n";
        }
        std::cout << "---\n";
        return true;
    }

    CaminoMasCorto cmc(g, pel_actor_to_index["KevinBacon"]);

    std::cin >> N;

    for (int i = 0; i < N; i++) {
        std::cin >> nombre;
        if (!cmc.hayCamino(pel_actor_to_index[nombre]))
            std::cout << nombre << " " << "INF\n";
        else
            std::cout << nombre << " " << cmc.distancia(pel_actor_to_index[nombre])/2 << "\n";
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