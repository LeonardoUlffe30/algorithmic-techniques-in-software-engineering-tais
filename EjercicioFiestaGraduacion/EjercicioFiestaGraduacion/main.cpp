/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>

 /*@ <answer>
 * 
 * k entre [0,M] y l entre [0,T]
 * lista (k,l) = tamaño máximo de lista común tomando mínima [k...] <- M donde [l...] <- T
 * lista (k, T) = 0
 * lista (M, l) = 0
 * lista (k, l) = lista (k+1, l+1) + 1 se máximiza[k] = tarde[l]
 *              = max { lista(k+1,l), lista(k,l+1) }
 * 
  @ </answer> */

  // ================================================================
  // Escribe el código completo de tu solución aquí debajo
  // ================================================================
  //@ <answer>

using namespace std;

using Matriz = vector<vector<int>>;

void dividirPalabras(const string linea, vector<string>& v) {
    istringstream stream(linea);
    string palabra;

    while (stream >> palabra) 
        v.push_back(palabra);
}

void fiesta(const vector<string>& c1, const vector<string>& c2, vector<string>& sol) {
    Matriz matriz(c1.size() + 1, vector<int>(c2.size() + 1, 0));

    for (int i = 1; i <= c1.size(); i++) {
        for (int j = 1; j <= c2.size(); j++) {
            if (c1[i - 1] == c2[j - 1])
                matriz[i][j] = matriz[i - 1][j - 1] + 1;
            else
                matriz[i][j] = max(matriz[i - 1][j], matriz[i][j - 1]);
        }
    }

    //cout << matriz[c1.size()][c2.size()] << "\n";

    sol = vector<string>(matriz[c1.size()][c2.size()]);
    int i = c1.size(), j = c2.size(), cont = sol.size() - 1;
    while (i > 0 && j > 0 && cont >= 0) {
        if (c1[i-1] == c2[j-1]) {
            sol[cont] = c1[i - 1];
            i--;
            j--;
            cont--;
        }
        else if (matriz[i - 1][j] >= matriz[i][j - 1]) {
            i--;
        }
        else
            j--;
    }
}


bool resuelveCaso() {
    string linea;

    getline(cin, linea);

    if (!std::cin)
        return false;

    vector<string> c1, c2, sol;
    dividirPalabras(linea, c1);

    getline(cin, linea);
    dividirPalabras(linea, c2);

    fiesta(c1, c2, sol);

    for (string s : sol)
        cout << s << " ";
    cout << "\n";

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