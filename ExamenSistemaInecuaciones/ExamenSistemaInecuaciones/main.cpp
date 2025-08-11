
/*@ <authors>
 *
 * Nombre, apellidos y usuario del juez (TAISXXX) de los autores de la solución.
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include "Digrafo.h"
#include <queue>

using namespace std;

/*@ <answer>

 Podemos simular el problema como un grafo dirigido en el que los vertices N son 
 las variables del 1 a la N y las aristas M son las inecuaciones. Se puede resolver
 el problema utilizando la ordenación topologica en el cual trataremos de encontrar
 una precedencia de vertices que cumplan las inecuaciones.

 Coste en tiempo O(N + M)
 Coste en espacio O(N)

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Sistema {
private:
	vector<bool> visit;
	vector<bool> apilado;
	deque<int> ordenTopologico;
	bool ciclo;

	void dfs(const Digrafo& g, int origen) {
		visit[origen] = true;
		apilado[origen] = true;
		
		for (auto a : g.ady(origen)) {
			if (ciclo)
				return;
			if (!visit[a]) {
				dfs(g, a);
			}
			else if (apilado[a]) {
				ciclo = true;
			}
		}

		ordenTopologico.push_front(origen);
		apilado[origen] = false;
	}

public:
	Sistema(const Digrafo& g) : visit(g.V(), false), apilado(g.V(), false), ciclo(false) {
		for (int i = 0; i < g.V(); i++) {
			if(!visit[i])
				dfs(g, i);
		}
	}

	bool hayCiclo() {
		return ciclo;
	}

	deque<int>& orden() {
		return ordenTopologico;
	}

};
bool resuelveCaso() {
	Digrafo g(cin, 1);

	if (!std::cin)  // fin de la entrada
		return false;

	Sistema sistema(g);

	if (!sistema.hayCiclo()) {
		cout << "SI";
		vector<int> valores(g.V());
		int cont = 0;
		for (int k : sistema.orden()) {
			valores[k] = cont;
			cont++;
		}
		
		for (int v : valores)
			cout << " " << v;
		cout << "\n";
	}
	else {
		cout << "NO\n";
	}

	return true;
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
	// ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
	std::ifstream in("casos.txt");
	if (!in.is_open())
		std::cout << "Error: no se ha podido abrir el archivo de entrada." << std::endl;
	auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

	while (resuelveCaso());

	// para dejar todo como estaba al principio
#ifndef DOMJUDGE
	std::cin.rdbuf(cinbuf);
	std::cout << "Pulsa Intro para salir..." << std::flush;
	std::cin.get();
#endif
	return 0;
}
