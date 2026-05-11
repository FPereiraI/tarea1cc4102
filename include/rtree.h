#pragma once

// Capacidad maxima de hijos por nodo
// Valor calculado para que sizeof(Nodo) == 4096 bytes (un bloque de disco)
#define B 204

// Tamaño de un bloque de disco en bytes
#define BLOCK_SIZE 4096

/**
 * Rectangulo Minimo Delimitador (MBR - Minimum Bounding Rectangle)
 * Representa el rectangulo mas pequeño que engloba un conjunto de puntos.
 * Es la clave de cada entrada en el R-tree.
 * Si representa un punto, entonces x1 == x2 e y1 == y2.
 * Tamaño: 16 bytes (4 floats de 4 bytes cada uno)
 */
struct MBR {
    float x1; // limite inferior en x
    float x2; // limite superior en x
    float y1; // limite inferior en y
    float y2; // limite superior en y
};

/**
 * Par llave-valor que representa un hijo dentro de un Nodo.
 * La llave es el MBR que engloba todos los puntos bajo ese hijo.
 * El valor es el indice del nodo hijo en el vector/archivo de nodos.
 * Tamaño: 20 bytes (16 bytes MBR + 4 bytes int)
 */
struct Hijo {
    MBR mbr;   // llave: rectangulo minimo que engloba a todos los descendientes
    int index; // valor: indice del nodo hijo en el vector de nodos (-1 si es hoja)
};

/**
 * Nodo del R-tree. Representa un bloque de disco.
 * Contiene hasta B hijos, cada uno con su MBR e indice.
 * Si es un nodo hoja, los hijos son puntos (MBR degenerado) con index == -1.
 * Si es un nodo interno, los hijos apuntan a otros nodos del arbol.
 * Tamaño total: 4096 bytes (exactamente un bloque de disco)
 *   - k:      4 bytes
 *   - hijos:  204 * 20 = 4080 bytes
 *   - pad:    12 bytes
 */
struct Nodo {
    int k;         // cantidad de hijos actualmente en el nodo (entre 1 y B)
    Hijo hijos[B]; // arreglo de hasta B hijos
    char pad[12];  // padding para completar 4096 bytes
};

// Verificacion en tiempo de compilacion que Nodo ocupa exactamente un bloque
static_assert(sizeof(Nodo) == 4096, "Nodo mide 4096 bytes exactos");

/**
 * Par llave-valor auxiliar usado durante el bulk-loading.
 * Permite pasar informacion entre niveles del algoritmo de construccion.
 * En el nivel inicial (puntos del dataset): mbr es un punto (x1==x2, y1==y2)
 * e hijo_ind == -1. En niveles superiores: mbr es el MBR del nodo creado
 * e hijo_ind es su indice en el vector de nodos.
 */
struct Entrada {
    MBR mbr;      // rectangulo del punto o nodo
    int hijo_ind; // indice en el vector de nodos (-1 si es un punto hoja)
};