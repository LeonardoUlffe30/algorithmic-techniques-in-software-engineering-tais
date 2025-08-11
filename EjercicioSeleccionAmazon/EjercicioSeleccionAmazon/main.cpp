
/*@ <authors>
 *
 * Nombre, apellidos y usuario del juez (TAISXXX) de los autores de la solución.
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include "EnterosInf.h"

using namespace std;


/*@ <answer>

 minMonedas(i, j) = minimo de monedas para pagar j considerando las monedas de tipos de 1 a i disponibles.
 formas(i, j) = numero de formas de pagar j considerando el menor numero de monedas de tipos de 1 a i disponibles.

 Casos base:

 minMonedas(i, 0) = 0 si i >= 0, j = 0, no hay cantidad a pagar por tanto no se utiliza ninguna moneda
 minMonedas(0, j) = INF si i = 0, j > 0, no hay tipos disponibles para pagar j

 formas(0, j) = 0 si i = 0, j >= 0, no hay tipos disponibles para pagar j
 formas(i, 0) = 1 si i = 0, j = 0, no hay cantidad a pagar por tanto existe una forma (conjunto vacio)

 Casos recursivos:

 minMonedas(i, j) = minMonedas(i - 1, j) si tipos[i] > j
 minMonedas(i, j) = min(minMonedas(i - 1, j), minMonedas(i, j - tipos[i]) + 1) si tipos[i] <= j

 formas(i, j) = formas(i - 1, j) si minMonedas(i,j) = minMonedas(i - 1, j)
 formas(i, j) = formas(i - 1, j) + formas(i, j - tipos[i]) si minMonedas(i, j - tipos[i]) + tipos[i] = minMonedas(i - 1, j)
 formas(i, j) = formas(i, j - tipos[i]) si minMonedas(i, j) = minMonedas(i, j - tipos[i])

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

// void resolver(const vector<int>& tipos, int N, int C) {
// 	vector<vector<pair<EntInf, int>>> matriz(N + 1, vector<pair<EntInf, int>>(C + 1, { Infinito, 0 }));
// 
// 	matriz[0][0].first = 0;
// 	matriz[0][0].second = 0;
// 	for (int i = 1; i <= N; i++) {
// 		matriz[i][0].first = 0;
// 		matriz[i][0].second = 1;
// 		for (int j = 1; j <= C; j++) {
// 			if (tipos[i - 1] > j) {
// 				matriz[i][j].first = matriz[i - 1][j].first;
// 				matriz[i][j].second = matriz[i - 1][j].second;
// 			}
// 			else {
// 				matriz[i][j].first = min(matriz[i - 1][j].first, matriz[i][j - tipos[i - 1]].first + 1);
// 
// 				if (matriz[i - 1][j].first == matriz[i][j - tipos[i - 1]].first + 1) {
// 					matriz[i][j].second = matriz[i - 1][j].second + matriz[i][j - tipos[i - 1]].second;
// 				}
// 				else 
// 					matriz[i][j].second = matriz[i][j - tipos[i - 1]].second;
// 			}
// 
// 				
// 		}
// 	}
// 
// 	cout << matriz[N][C].first << " " << matriz[N][C].second << "\n";
// }

void resolver(const vector<int>& tipos, int N, int C) {
	vector<pair<EntInf, int>> matriz(C + 1, { Infinito, 0 });

	matriz[0].first = 0;
	matriz[0].second = 1;
	for (int i = 1; i <= N; i++) {
		for (int j = tipos[i - 1]; j <= C; j++) {	
			matriz[j].second = matriz[j - tipos[i - 1]].second;
			
			if (matriz[j].first == matriz[j - tipos[i - 1]].first + 1) {
				matriz[j].second = matriz[j].second + matriz[j - tipos[i - 1]].second;
			}
			
			matriz[j].first = min(matriz[j].first, matriz[j - tipos[i - 1]].first + 1);
		}
	}

	cout << matriz[C].first << " " << matriz[C].second << "\n";
}

bool resuelveCaso() {
	int C, N;

	cin >> C >> N;

	if (!std::cin)  // fin de la entrada
		return false;

	vector<int> tipos(N);

	for (int i = 0; i < N; i++) {
		cin >> tipos[i];
	}

	resolver(tipos, N, C);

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
