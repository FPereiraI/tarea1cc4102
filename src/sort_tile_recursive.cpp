#include <vector> // Para poder usar vectores.
#include "../include/rtree.h" // El encabezado de nuestras estructuras y el tamaño de nuestros bloques.
#include "../include/nearest_x.h" // Para usar el comparador less_than_centerx
#include "../include/sort_tile_recursive.h" // El encabezado con el comparador less_than_centery
#include <algorithm> // Para poder usar sort, min y max.
#include <cmath> // Para usar la función techo: ceil().
#include <bits/stdc++.h> // Para leer y escribir archivos en binario.

using namespace std;

/**
 * Calcula el MBR minimo que engloba todos los hijos de un vector.
 * @param hijo_vec Vector de hijos
 * @return MBR que engloba a todos
 */
MBR calculate_mbr(vector<Hijo> hijo_vec) {
    float min_x = numeric_limits<float>::max();
    float max_x = numeric_limits<float>::lowest();
    float min_y = numeric_limits<float>::max();
    float max_y = numeric_limits<float>::lowest();

    for (auto hijo: hijo_vec) {
        if (hijo.mbr.x1 < min_x) {
            min_x = hijo.mbr.x1;
        }
        if (hijo.mbr.x2 > max_x) {
            max_x = hijo.mbr.x2;
        }
        if (hijo.mbr.y1 < min_y) {
            min_y = hijo.mbr.y1;
        }
        if (hijo.mbr.y2 > max_y) {
            max_y = hijo.mbr.y2;
        }
    }
    return {min_x, max_x, min_y, max_y};
}

/**
 * Reduce un vector de hijos agrupandolos en nodos usando STR.
 * @param hijos  Vector de hijos a agrupar
 * @param nodos  Puntero al vector de nodos del arbol
 * @return Vector de nuevos hijos (uno por cada nodo creado)
 */
vector<Hijo> str(vector<Hijo> hijos, vector<Nodo> *pnodos) {
    vector<Hijo> nuevos_hijos;
    int n = hijos.size();

    // Ordenamos el vector de los hijos en orden creciente con respecto a la coordenada x del centro de sus MBR.
    sort(hijos.begin(), hijos.end(), less_than_centerx());

    // Separamos en grupos de S = sqrt(n/B) rectangulos consecutivos.
    int S = ceil(sqrt((float)n/B));

    // Definimos el tamaño que tendra cada grupo
    int groupSize = ceil((float)n/S);
    for (int i = 0; i < n; i += groupSize) {
        int fin = min((i + groupSize), n);

        // Volvemos a ordenar cada uno de estos grupos en orden creciente, con respecto a la coordenada y del centro de sus MBR.
        sort(hijos.begin() + i, hijos.begin() + fin, less_than_centery());
        for (int j = i; j < fin; j += B) {
            int fin2 = min(j + B, fin);

            // Agregamos B elementos consecutivos a un nuevo nodo, y luego agregamos el nodo vector de nodos del arbol.
            Nodo nodo;
            nodo.k = fin2 - j;
            for (int k = j; k < fin2; k++){
                nodo.hijos[k - j] = hijos[k];
            }
            pnodos->push_back(nodo);

            // Obtenemos el par llave-valor de este nodo y lo guardamos en el vector de los hijos del arbol.
            vector<Hijo> temp(hijos.begin() + j, hijos.begin() + fin2);
            MBR mbr = calculate_mbr(temp);
            int index = pnodos->size() - 1;
            nuevos_hijos.push_back({mbr, index});
        }
    }
    // Devolvemos el nuevo vector de hijos que equivalen a todos los nodos que hemos creado en forma de hijos.
    return nuevos_hijos;
}

/**
 * Construye un R-tree con STR y almacena los nodos en pnodo_vec.
 * @param hijo_vec  Vector inicial de hijos (puntos del dataset)
 * @param pnodo_vec Puntero al vector de nodos donde se guardara el arbol
 */
void create_r_tree_with_str(vector<Hijo> hijo_vec, vector<Nodo> * pnodo_vec) {

    // Dejamos el primer espacio libre para la raíz.
    Nodo vacio;
    vacio.k = 0;
    pnodo_vec->push_back(vacio);

    // Siempre que se tengan mas de B elementos (es decir, no se pueden juntar en un solo nodo), llamamos la funcion str para generar la recursión.
    while (hijo_vec.size() > B) {
        hijo_vec = str(hijo_vec, pnodo_vec);
    }

    // Como termino el ciclo significa que ya es momento de agregar la raíz (esto es, se pueden guardar los elementos restantes en un solo nodo).
    Nodo raiz;
    raiz.k = hijo_vec.size();

    // Se le asignan los hijos a la raíz para generar correctamente el arbol.
    for (int i = 0; i < raiz.k; i++) {
        raiz.hijos[i] = hijo_vec[i];
    }

    // Se guarda la raíz al inicio del vector de nodos (caso "base").
    (*pnodo_vec)[0] = raiz;
}

/**
 * Lee N puntos desde un archivo binario y los agrega a phijo_vec.
 * @param name      Nombre del archivo binario
 * @param phijo_vec Puntero al vector donde se guardaran los puntos
 * @param N         Cantidad de puntos a leer
 */
void read_n_points_from_a_file(const char * name, vector<Hijo> * phijo_vec, int N) {

    // Abre el archivo binario "random.bin".
    ifstream fin(name, ios::binary);

    float x, y;
    for (int i = 0; i < N; i++) {
        fin.read(reinterpret_cast<char*>(&x), sizeof(x));
        fin.read(reinterpret_cast<char*>(&y), sizeof(y));
        phijo_vec->push_back(Hijo{{x, x, y, y}, -1});
    }
}

/**
 * Escribe el vector de nodos a un archivo binario de forma secuencial.
 * @param name      Nombre del archivo de salida
 * @param pnodo_vec Puntero al vector de nodos a guardar
 */
void save_tree_to_binary_file(const char * name, vector<Nodo> * pnodo_vec) {
    // Crea un archivo binario simulando guardar en "disco" los nodos del árbol.
    ofstream fout(name, ios::binary);
    fout.write((char*)pnodo_vec->data(), pnodo_vec->size() * sizeof(Nodo));
}
