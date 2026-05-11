#pragma once
#include "rtree.h"
#include <vector>
using namespace std;

/**
 * Comparador para ordenar hijos de forma creciente por coordenada X del centro de su MBR.
 */
struct less_than_centerx
{
    inline bool operator() (const Hijo &r1, const Hijo &r2)
    {
        float r1_centerx = (r1.mbr.x1 + r1.mbr.x2)/2;
        float r2_centerx = (r2.mbr.x1 + r2.mbr.x2)/2;
        return (r1_centerx < r2_centerx);
    }
};

/**
 * Reduce un vector de hijos agrupandolos en nodos usando Nearest-X.
 * Ordena por X, agrupa en grupos de B y guarda los nodos en pnodo_vec.
 * @param hijo_vec  Vector de hijos a agrupar
 * @param pnodo_vec Puntero al vector de nodos del arbol
 * @return Vector de nuevos hijos (uno por cada nodo creado)
 */
vector<Hijo> reduce_with_nearest_x(vector<Hijo> hijo_vec, vector<Nodo>* pnodo_vec);

/**
 * Construye un R-tree con Nearest-X y almacena los nodos en pnodo_vec.
 * La raiz queda en la posicion 0 del vector.
 * @param hijo_vec  Vector inicial de hijos (puntos del dataset)
 * @param pnodo_vec Puntero al vector de nodos donde se guardara el arbol
 */
void create_r_tree_with_nearest_x(vector<Hijo> hijo_vec, vector<Nodo>* pnodo_vec);
