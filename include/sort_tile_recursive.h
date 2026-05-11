#pragma once
#include "rtree.h"
#include <vector>
using namespace std;

/**
 * Comparador para ordenar hijos de forma creciente por coordenada Y del centro de su MBR.
 */
struct less_than_centery 
{
    inline bool operator() (const Hijo &r1, const Hijo &r2)
    {
        float r1_centery = (r1.mbr.y1 + r1.mbr.y2)/2;
        float r2_centery = (r2.mbr.y1 + r2.mbr.y2)/2;
        return (r1_centery < r2_centery);
    }
};

/**
 * Calcula el MBR minimo que engloba todos los hijos de un vector.
 * @param hijo_vec Vector de hijos
 * @return MBR que engloba a todos
 */
MBR calculate_mbr(vector<Hijo> hijo_vec);

/**
 * Lee N puntos desde un archivo binario y los agrega a phijo_vec.
 * @param name      Nombre del archivo binario
 * @param phijo_vec Puntero al vector donde se guardaran los puntos
 * @param N         Cantidad de puntos a leer
 */
void read_n_points_from_a_file(const char* name, vector<Hijo>* phijo_vec, int N);

/**
 * Escribe el vector de nodos a un archivo binario de forma secuencial.
 * @param name      Nombre del archivo de salida
 * @param pnodo_vec Puntero al vector de nodos a guardar
 */
void save_tree_to_binary_file(const char* name, vector<Nodo>* pnodo_vec);

/**
 * Reduce un vector de hijos agrupandolos en nodos usando STR.
 * @param hijos  Vector de hijos a agrupar
 * @param nodos  Puntero al vector de nodos del arbol
 * @return Vector de nuevos hijos (uno por cada nodo creado)
 */
vector<Hijo> str(vector<Hijo> hijos, vector<Nodo>* nodos);

/**
 * Construye un R-tree con STR y almacena los nodos en pnodo_vec.
 * @param hijo_vec  Vector inicial de hijos (puntos del dataset)
 * @param pnodo_vec Puntero al vector de nodos donde se guardara el arbol
 */
void create_r_tree_with_str(vector<Hijo> hijo_vec, vector<Nodo>* pnodo_vec);