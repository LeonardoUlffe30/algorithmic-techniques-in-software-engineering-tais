/*@ <authors>
 * Leonardo Ulffe Alata, TAIS107 
 * Cristian García Moruno, TAIS044
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <string>
#include <climits>
#include <cmath>
using namespace std;

// #include "..."  // propios o los de las estructuras de datos de clase
#include "BinTree.h"

/*@ <answer>

 La solución recorre el árbol binario en postorden (Izq-Der-Raiz) para determinar si el árbol es AVL, 
 primero debemos saber si sus subárboles cumplen las propiedades de AVL y sus alturas. Además, utilizamos el
 una struct que tiene minimo y maximo porque debemos evaluar que la raiz sea mayor que el maximo valor en el
 hijo izquierdo y menor que el mínimo valor en el hijo derecho
 Coste: O(n), donde n es el numero de nodos del arbol que tenemos que recorrer para saber si es AVL

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

template<typename T>
struct AVLResult {
    bool esAVL;  // Para saber si el árbol es AVL
    int altura;  // Para guardar la altura del árbol
    T min, max;
};

template <typename T>
AVLResult<T> esAVL(const BinTree<T>& arbol) {
    if (arbol.empty()) {
        return { true, 0, T(),  T()}; // Un árbol vacío es AVL y tiene altura 0
    }

    // Recursivamente verificar subárboles
    AVLResult<T> izq = esAVL(arbol.left());
    AVLResult<T> der = esAVL(arbol.right());
    
    bool respetaIzq = (arbol.left().empty() || 
                      (arbol.left().root() < arbol.root() && izq.max < arbol.root())); // izq vacio o izq menor que raiz
    bool respetaDer = (arbol.right().empty() || 
                      (arbol.right().root() > arbol.root() && der.min > arbol.root())); // der vacio o der mayor que raiz
    
    bool esAVLTree = izq.esAVL && der.esAVL && abs(izq.altura - der.altura) <= 1 &&
        respetaIzq && respetaDer;
    
    int altura = 1 + std::max(izq.altura, der.altura);

    // raiz es minimo y maximo a la vez si es una hoja
    T min = arbol.root(); 
    T max = arbol.root();

    if (!arbol.left().empty()) { // en caso tenga hijo izquierdo (por ende, no es hoja)
        max = izq.max;
    }
    if (!arbol.right().empty()) { // // en caso tenga hijo derecho (por ende, no es hoja)
        min = der.min;
    }
    
    return { esAVLTree, altura, max, min }; // max será el nuevo mínimo y el mínimo será el nuevo máximo
}

bool resuelveCaso() {
    char formato;

    // leer los datos de la entrada
    std::cin >> formato;
     
    if (!std::cin)  // fin de la entrada
        return false;

    // resolver el caso posiblemente llamando a otras funciones
    // Leer el árbol binario
    if (formato == 'N') {
        BinTree<int> arbol = read_tree<int>(cin);
        AVLResult<int> resultado = esAVL(arbol);
        cout << (resultado.esAVL ? "SI" : "NO") << endl;
    }
    else if (formato == 'P') {
        BinTree<string> arbol = read_tree<string>(cin);
        AVLResult<string> resultado = esAVL(arbol); // Usamos "" como mínimo y "~" como máximo (orden lexicográfico)
        cout << (resultado.esAVL ? "SI" : "NO") << endl;
    }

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