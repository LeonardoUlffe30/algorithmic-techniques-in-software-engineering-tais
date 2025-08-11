
/*@ <authors>
 *
 * Nombre, apellidos y usuario del juez (TAISXXX) de los autores de la solución.
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;


/*@ <answer>

 maxBen(k, u) = maximo beneficio considerando los locales del 1 a la k si el ultimo local con tienda asignada es u + 1

 Casos base:
 maxBen(0, u) = 0   si k = 0, no hay locales disponibles

 Casos recursivos
 maxBen(k, u) = maxBen(k - 1, u)  si local[u + 1] - local[k] < S
 maxBen(k, u) = max(maxBen(k - 1, u), maxBen(k - 1, k - 1) + local[k].beneficio) si local[u + 1] - local[k] >= S

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct Local {
	int posicion;
	int beneficio;
};

void turron(const vector<Local>& locales, int N, int S) {
	vector<vector<int>> matriz(N + 1, vector<int>(N + 1, 0));

	for (int k = 1; k <= N; k++) {
		for (int u = 1; u <= N; u++) {
			if (u == N || locales[u].posicion - locales[k - 1].posicion >= S) {
				matriz[k][u] = max(matriz[k - 1][u], matriz[k - 1][k - 1] + locales[k - 1].beneficio);
			}
			else {
				matriz[k][u] = matriz[k - 1][u];
			}
		}
	}

	// for (int i = 0; i <= N; i++) {
	// 	cout << i << " ";
	// }
	// cout << "\n";
	// 
	// for (int i = 0; i <= N; i++) {
	// 	for (int j = 0; j <= N; j++) {
	// 		cout << matriz[i][j] << " ";
	// 	}
	// 	cout << "\n";
	// }
	
	cout << matriz[N][N] << ":";

	vector<int> sol(N);
	int pos = N;
	int k = N, u = N; 
	while(k >= 1 && u >= 1) {
		if (u == N || locales[u].posicion - locales[k - 1].posicion >= S) {
			if (matriz[k][u] == matriz[k - 1][k - 1] + locales[k - 1].beneficio) {
				pos--;
				sol[pos] = locales[k - 1].posicion;
				u = k - 1;
			}
		}
		k--;
	}

	for (int i = pos; i < N; i++) {
		cout << " " << sol[i];
	}
	cout << "\n";
}

bool resuelveCaso() {
	int N, S;

	cin >> N >> S;

	if (!std::cin)  // fin de la entrada
		return false;

	vector<Local> locales(N);

	for (int i = 0; i < N; i++) {
		cin >> locales[i].posicion;
	}
	
	for (int i = 0; i < N; i++) {
		cin >> locales[i].beneficio;
	}

	turron(locales, N, S);
	// escribir la solución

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
