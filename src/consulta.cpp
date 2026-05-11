#include "../include/rtree.h" // estructuras Nodo, MBR, Hijo
#include <vector>  // vector
#include <fstream> // ifstream para leer archivo binario
#include <cstdio>  // printf

using namespace std;

// Contador global de lecturas a disco (I/Os).
// Se resetea antes de cada consulta en main.cpp para medir el costo de cada consulta individual.
int io_count = 0;

/**
 * Determina si dos MBRs se intersectan en el plano 2D.
 * Dos rectangulos intersectan si se solapan tanto en X como en Y.
 * 
 * @param a Primer MBR
 * @param b Segundo MBR
 * @return true si a y b se intersectan, false si no
 */
bool intersecta(MBR a, MBR b) {
    if (a.x2 < b.x1 || b.x2 < a.x1) { // separados en x
        return false;
    } else if (a.y2 < b.y1 || b.y2 < a.y1) { // separados en y
        return false;
    } else {
        return true;
    }
}

/**
 * Determina si un punto esta contenido dentro de un MBR.
 * Un punto se representa como un MBR degenerado donde x1==x2 e y1==y2.
 * 
 * @param r     MBR rectangulo que actua como contenedor
 * @param punto MBR degenerado que representa un punto (x1==x2, y1==y2)
 * @return true si el punto esta dentro de r, false si no
 */
bool contiene(MBR r, MBR punto) {
    if ((punto.y1 >= r.y1) && (punto.y1 <= r.y2) && (punto.x1 >= r.x1) && (punto.x1 <= r.x2)) {
        return true;
    } else {
        return false;
    }
}

/**
 * Lee un nodo desde el archivo binario dado su indice.
 * El nodo i se encuentra en la posicion i * BLOCK_SIZE bytes desde el inicio del archivo.
 * Incrementa io_count en 1 por cada llamada (una lectura = un bloque de disco).
 * 
 * @param archivo Archivo binario abierto en modo lectura
 * @param indice  Indice del nodo a leer (0 = raiz)
 * @return El Nodo leido desde el archivo
 */
Nodo leerNodo(ifstream& archivo, int indice) {
    Nodo nodo;
    archivo.seekg(indice * BLOCK_SIZE); // mover puntero a la posicion del nodo
    archivo.read((char*)&nodo, sizeof(Nodo)); // leer sizeof(Nodo) = BLOCK_SIZE bytes
    io_count++; // contar esta lectura como un I/O
    return nodo;
}

/**
 * Realiza una consulta por rango en el R-tree, retornando todos los puntos
 * contenidos dentro del rectangulo r. La busqueda es recursiva top-down
 * partiendo desde el nodo raiz (indice 0).
 * Lee los nodos desde el archivo binario en disco (no desde RAM).
 * 
 * @param archivo Archivo binario del R-tree abierto en modo lectura
 * @param indice  Indice del nodo actual a consultar (llamar con 0 para la raiz)
 * @param r       MBR que representa el rectangulo de consulta
 * @return Vector con los MBRs de todos los puntos encontrados dentro de r
 */
vector<MBR> consulta(ifstream& archivo, int indice, MBR r) {
    vector<MBR> res;
    Nodo nodo = leerNodo(archivo, indice);
    for (int i = 0; i < nodo.k; i++) {
        if (intersecta(nodo.hijos[i].mbr, r)) {
            if (nodo.hijos[i].index == -1) {
                // nodo hoja: verificar si el punto esta dentro de r
                if (contiene(r, nodo.hijos[i].mbr)) {
                    res.push_back(nodo.hijos[i].mbr);
                }
            } else {
                // nodo interno: bajar recursivamente al hijo
                vector<MBR> recursivo = consulta(archivo, nodo.hijos[i].index, r);
                res.insert(res.end(), recursivo.begin(), recursivo.end());
            }
        }
    }
    return res;
}