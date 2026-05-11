#pragma once
#include "rtree.h" // estructuras Nodo, MBR
#include <vector>  // vector
#include <fstream> // ifstream
using namespace std;

// Contador global de lecturas a disco, definido en consulta.cpp.
// Se resetea antes de cada consulta para medir el costo individual de cada una.
extern int io_count;

/**
 * Lee un nodo desde el archivo binario dado su indice.
 * @param archivo Archivo binario del R-tree abierto en modo lectura
 * @param indice  Indice del nodo a leer (0 = raiz)
 * @return El Nodo leido desde disco
 */
Nodo leerNodo(ifstream& archivo, int indice);

/**
 * Determina si dos MBRs se intersectan en el plano 2D.
 * @param a Primer MBR
 * @param b Segundo MBR
 * @return true si se intersectan, false si no
 */
bool intersecta(MBR a, MBR b);

/**
 * Determina si un punto esta contenido dentro de un MBR.
 * @param r     MBR rectangulo contenedor
 * @param punto MBR degenerado que representa un punto (x1==x2, y1==y2)
 * @return true si el punto esta dentro de r, false si no
 */
bool contiene(MBR r, MBR punto);

/**
 * Realiza una consulta por rango en el R-tree.
 * Retorna todos los puntos contenidos dentro del rectangulo r.
 * Lee desde disco, no desde RAM.
 * @param archivo Archivo binario del R-tree abierto en modo lectura
 * @param indice  Indice del nodo actual (llamar con 0 para la raiz)
 * @param r       Rectangulo de consulta
 * @return Vector con los MBRs de todos los puntos encontrados dentro de r
 */
vector<MBR> consulta(ifstream& archivo, int indice, MBR r);