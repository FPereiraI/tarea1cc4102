#include <vector> // Para poder usar vectores.
#include "../include/rtree.h" // El encabezado de nuestras estructuras y el tamaño de nuestros bloques.
#include "../include/sort_tile_recursive.h" // para usar la funcion calculate_mbr
#include "../include/nearest_x.h" // El encabezado con el comparador less_than_centerx
#include <algorithm> // Para poder usar sort, min y max.
#include <cmath> // Para usar la función techo: ceil().
#include <bits/stdc++.h> // Para leer y escribir archivos en binario.

using namespace std;

/**
 * Reduce un vector de hijos agrupandolos en nodos usando Nearest-X.
 * Ordena por X, agrupa en grupos de B y guarda los nodos en pnodo_vec.
 * @param hijo_vec  Vector de hijos a agrupar
 * @param pnodo_vec Puntero al vector de nodos del arbol
 * @return Vector de nuevos hijos (uno por cada nodo creado)
 */
vector<Hijo> reduce_with_nearest_x(vector<Hijo> hijo_vec, vector<Nodo> * pnodo_vec) {

    // Ordenamos los hijos según la coordenada x del centro de cada rectángulo.
    sort(hijo_vec.begin(), hijo_vec.end(), less_than_centerx());

    // Esta es la cantidad de hijos que tendrá cada nodo, excepto el último nodo que puede tener igual o menos.
    int elementos_por_grupo = B;

    // Calculamos la cantidad de nodos que se crearán para almacenar estos hijos.
    int cantidad_de_grupos = ceil(static_cast<float>(hijo_vec.size())/elementos_por_grupo);

    // Todos los nodos que creemos serán los hijos de otro nodo padre.
    // Aprovecharemos a guardarlos inmediatamente en un vector para volverlos a pasar por esta función si es necesario.
    vector<Hijo> nuevos_hijos;

    // Separamos el vector hijo_vec en varios grupos (cada grupo será un nuevo nodo y al mismo tiempo un nuevo hijo).
    for (int i = 0; i < cantidad_de_grupos; i++) {

        // Obtenemos un sub-vector (subconjunto) con los hijos que le pertenecen al grupo i-ésimo.
        // La función min nos permite solucionar el caso cuando el último nodo tiene menos hijos que los demás.
        int inicio = i*elementos_por_grupo;
        int final = min((i + 1)*elementos_por_grupo, static_cast<int>(hijo_vec.size()));
        vector<Hijo> sub_vec = {hijo_vec.begin() + inicio, hijo_vec.begin() + final};

        // Ahora creamos el nodo con la cantidad de hijos que va a tener y con un array de hijos inicialmente vacío.
        Nodo nodo = {final - inicio, {}};
        // Rellenamos el array de hijos del nodo con los hijos que tiene este grupo.
        copy(sub_vec.begin(), sub_vec.end(), nodo.hijos);

        // Si todos los hijos caben en un solo nodo, entonces este nodo debe ser la raíz del árbol.
        // La raíz debe estar ubicada en la primera posición del vector de nodos.
        if (cantidad_de_grupos <= 1) {
            (*pnodo_vec)[0] = nodo;
        }

        // De lo contrario, simplemente añadimos este nodo al final del vector de nodos.
        else {
            pnodo_vec->push_back(nodo);
        }

        // Ahora queremos obtener el par llave-valor de este nodo.
        // Es decir, crearemos un nuevo hijo usando la información de este nodo.

        // Calculamos el MBR de los hijos del nodo.
        MBR mbr = calculate_mbr(sub_vec);

        // Calculamos la posición del nodo en el vector de nodos (lo acabamos de añadir al final).
        int index_nodo = static_cast<int>(pnodo_vec->size()) - 1;

        // Y ahora creamos un nuevo hijo con el MBR que encierra los puntos de este nodo, y con el índice del nodo.
        nuevos_hijos.push_back(Hijo{mbr, index_nodo});
    }

    // Devolvemos el nuevo vector de hijos que equivalen a todos los nodos que hemos creado en forma de hijos.
    return nuevos_hijos;
}

/**
 * Construye un R-tree con Nearest-X y almacena los nodos en pnodo_vec.
 * La raiz queda en la posicion 0 del vector.
 * @param hijo_vec  Vector inicial de hijos (puntos del dataset)
 * @param pnodo_vec Puntero al vector de nodos donde se guardara el arbol
 */
void create_r_tree_with_nearest_x(vector<Hijo> hijo_vec, vector<Nodo> * pnodo_vec) {

    // Dejamos el primer espacio libre para la raíz.
    Nodo raiz;
    raiz.k = 0;
    pnodo_vec->push_back(raiz);

    // Mientras la raíz tenga cero nodos, eso significa que aún no se ha construido por completo el árbol.
    while ((*pnodo_vec)[0].k == 0) {
        hijo_vec = reduce_with_nearest_x(hijo_vec, pnodo_vec);
    }
}
