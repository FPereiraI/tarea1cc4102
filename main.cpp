#include "include/rtree.h"   // estructuras Nodo, MBR, Hijo, Entrada
#include "include/consulta.h" // leerNodo, intersecta, contiene, consulta, io_count
#include "include/nearest_x.h"
#include "include/sort_tile_recursive.h"
#include <vector>    // vector
#include <fstream>   // ifstream
#include <cstdlib>   // rand, srand
#include <ctime>     // time
#include <cmath>     // sqrt
#include <chrono>  // medicion de tiempos
using namespace std;

/**
 * Calcula el promedio de un vector de enteros.
 * @param v Vector de enteros
 * @return Promedio como float
 */
float promedio(vector<int>& v) {
    float suma = 0;
    for (int i = 0; i < v.size(); i++) suma += v[i];
    return suma / v.size();
}

/**
 * Calcula la desviacion estandar de un vector de enteros dado su promedio.
 * @param v    Vector de enteros
 * @param prom Promedio del vector (calculado con promedio())
 * @return Desviacion estandar como float
 */
float desviacion(vector<int>& v, float prom) {
    float suma = 0;
    for (int i = 0; i < v.size(); i++) {
        float diff = v[i] - prom;
        suma += diff * diff;
    }
    return sqrt(suma / v.size());
}

/**
 * Retorna el tiempo actual en segundos como double usando el reloj de alta resolucion.
 * Para medir tiempo transcurrido, llamar dos veces y restar:
 *   double t1 = ahora();
 *   // codigo a medir
 *   double t2 = ahora();
 *   double transcurrido = t2 - t1;
 * @return Tiempo actual en segundos
 */
double ahora() {
    return chrono::duration<double>(
        chrono::high_resolution_clock::now().time_since_epoch()
    ).count();
}

/**
 * Mide el tiempo de construccion de un R-tree para un N dado.
 * @param archivo   Nombre del archivo binario del dataset
 * @param metodo    0 para Nearest-X, 1 para STR
 * @param N         Cantidad de puntos a usar
 * @return Tiempo de construccion en segundos
 */
double medir_construccion(const char* archivo, int metodo, int N) {
    vector<Hijo> hijo_vec;
    vector<Nodo> nodo_vec;

    read_n_points_from_a_file(archivo, &hijo_vec, N);

    double t1 = ahora();

    if (metodo == 0) {
        create_r_tree_with_nearest_x(hijo_vec, &nodo_vec);
    } else {
        create_r_tree_with_str(hijo_vec, &nodo_vec);
    }
    double t2 = ahora();
    return t2 - t1;
}

/**
 * Realiza el experimento de medir la construcción de los árboles
 * Para cada N en {2^15, ..., 2^24} mide el tiempo de construccion
 * de los 4 arboles y guarda los resultados en construccion.csv
 */
void experimento_construccion() {
    FILE* csv = fopen("results/construccion.csv", "w");
    fprintf(csv, "N,metodo,dataset,tiempo\n");

    for (int exp = 15; exp <= 24; exp++) {
        int N = 1 << exp;
        printf("N = 2^%d = %d\n", exp, N); fflush(stdout);

        double t;

        t = medir_construccion("data/random.bin", 0, N);
        printf("  Anearest: %.3f s\n", t); fflush(stdout);
        fprintf(csv, "%d,NearestX,aleatorio,%.3f\n", N, t);

        t = medir_construccion("data/random.bin", 1, N);
        printf("  Astr:     %.3f s\n", t); fflush(stdout);
        fprintf(csv, "%d,STR,aleatorio,%.3f\n", N, t);

        t = medir_construccion("data/europa.bin", 0, N);
        printf("  Enearest: %.3f s\n", t); fflush(stdout);
        fprintf(csv, "%d,NearestX,europa,%.3f\n", N, t);

        t = medir_construccion("data/europa.bin", 1, N);
        printf("  Estr:     %.3f s\n", t); fflush(stdout);
        fprintf(csv, "%d,STR,europa,%.3f\n", N, t);
    }

    fclose(csv);
}

/**
 * Punto de entrada del programa.
 *
 * Seccion 5.1 - Construccion:
 *   Para cada N en {2^15, ..., 2^24} mide el tiempo de construccion
 *   de los 4 arboles y guarda los resultados en construccion.csv
 *
 * Seccion 5.2 - Consultas:
 *   Para cada valor de s en {0.0025, 0.005, 0.01, 0.025, 0.05}:
 *   - Genera 100 cuadrados aleatorios de lado s en el rango [0,1]x[0,1]
 *   - Consulta los 4 arboles R-tree (Anearest, Astr, Enearest, Estr)
 *   - Calcula y reporta el promedio de I/Os y puntos encontrados con desviacion estandar
 *
 * Seccion 5.3 - Bonus:
 *   Construye un árbol R-tree del dataset de Europa sin normalizar. Luego consulta los
 *   edificios en la isla de Sicilia, Italia, y guarda los resultados en resultados_bonus.csv
 * 
 * Archivos de entrada requeridos (deben estar en el directorio /data/):
 *   - random.bin: dataset de puntos aleatorios
 *   - europa.bin: dataset de ubicaciones de edificios en Europa normalizado
 *   - europa_bonus.bin: dataset de ubicaciones de edificios en Europa sin normalizar
 *
 * Archivos de salida /results/:
 *   - construccion.csv: tiempos de construccion por N y metodo
 *   - Anearest.bin: R-tree del dataset aleatorio construido con Nearest-X
 *   - Astr.bin:     R-tree del dataset aleatorio construido con STR
 *   - Enearest.bin: R-tree del dataset de Europa construido con Nearest-X
 *   - Estr.bin:     R-tree del dataset de Europa construido con STR
 *   - resultados.csv: resultados del experimento de consultas para graficar
 *   - resultados_bonus.csv: los puntos obtenidos por la consulta bonus para graficar
 */
int main() {

    experimento_construccion(); // mide tiempo de construcción para los árboles, desde 2^15 hasta 2^24

    int N = 1 << 24; // 2^24 puntos
    vector<Hijo> hijo_vec;
    vector<Nodo> nodo_vec;

    read_n_points_from_a_file("data/random.bin", &hijo_vec, N);
    printf("Leidos puntos random\n"); fflush(stdout);
    create_r_tree_with_nearest_x(hijo_vec, &nodo_vec);
    printf("Anearest construido\n"); fflush(stdout);
    save_tree_to_binary_file("results/bin/Anearest.bin", &nodo_vec);
    printf("Anearest guardado\n"); fflush(stdout);
    hijo_vec.clear(); nodo_vec.clear();

    read_n_points_from_a_file("data/random.bin", &hijo_vec, N);
    printf("Leidos puntos random 2\n"); fflush(stdout);
    create_r_tree_with_str(hijo_vec, &nodo_vec);
    printf("Astr construido\n"); fflush(stdout);
    save_tree_to_binary_file("results/bin/Astr.bin", &nodo_vec);
    printf("Astr guardado\n"); fflush(stdout);
    hijo_vec.clear(); nodo_vec.clear();

    read_n_points_from_a_file("data/europa.bin", &hijo_vec, N);
    printf("Leidos puntos europa\n"); fflush(stdout);
    create_r_tree_with_nearest_x(hijo_vec, &nodo_vec);
    printf("Enearest construido\n"); fflush(stdout);
    save_tree_to_binary_file("results/bin/Enearest.bin", &nodo_vec);
    printf("Enearest guardado\n"); fflush(stdout);
    hijo_vec.clear(); nodo_vec.clear();

    read_n_points_from_a_file("data/europa.bin", &hijo_vec, N);
    printf("Leidos puntos europa 2\n"); fflush(stdout);
    create_r_tree_with_str(hijo_vec, &nodo_vec);
    printf("Estr construido\n"); fflush(stdout);
    save_tree_to_binary_file("results/bin/Estr.bin", &nodo_vec);
    printf("Estr guardado\n"); fflush(stdout);
    hijo_vec.clear(); nodo_vec.clear();

    srand(time(NULL)); // inicializar semilla aleatoria para el rand

    float S[] = {0.0025, 0.005, 0.01, 0.025, 0.05}; // valores de lado del cuadrado
    int len = sizeof(S) / sizeof(S[0]);

    // vectores para acumular I/Os y puntos encontrados en las 100 consultas
    // un par por cada arbol
    vector<int> ios_an, puntos_an; // aleatorio nearest-x
    vector<int> ios_as, puntos_as; // aleatorio str
    vector<int> ios_en, puntos_en; // europa nearest-x
    vector<int> ios_es, puntos_es; // europa str

    // abrir los 4 primeros archivos binarios de los arboles
    ifstream Anearest("results/bin/Anearest.bin", ios::binary);
    ifstream Astr("results/bin/Astr.bin", ios::binary);
    ifstream Enearest("results/bin/Enearest.bin", ios::binary);
    ifstream Estr("results/bin/Estr.bin", ios::binary);

    // abrir csv para guardar resultados
    FILE* csv = fopen("results/resultados.csv", "w");
    fprintf(csv, "s,arbol,prom_ios,prom_puntos,std_puntos\n");

    for (int i = 0; i < len; i++) {
        float s = S[i];

        // limpiar vectores para este valor de s
        ios_an.clear(); puntos_an.clear();
        ios_as.clear(); puntos_as.clear();
        ios_en.clear(); puntos_en.clear();
        ios_es.clear(); puntos_es.clear();

        // generar 100 cuadrados aleatorios y consultar cada arbol
        for (int j = 0; j < 100; j++) {
            float x = (float)rand() / RAND_MAX; // coordenada x aleatoria en [0,1]
            float y = (float)rand() / RAND_MAX; // coordenada y aleatoria en [0,1]
            if (x + s > 1.0) x = 1.0 - s; // asegurar que el cuadrado no se salga del rango
            if (y + s > 1.0) y = 1.0 - s;
            MBR cuadrado = {x, x+s, y, y+s};

            io_count = 0;
            vector<MBR> res_an = consulta(Anearest, 0, cuadrado);
            ios_an.push_back(io_count);
            puntos_an.push_back(res_an.size());

            io_count = 0;
            vector<MBR> res_as = consulta(Astr, 0, cuadrado);
            ios_as.push_back(io_count);
            puntos_as.push_back(res_as.size());

            io_count = 0;
            vector<MBR> res_en = consulta(Enearest, 0, cuadrado);
            ios_en.push_back(io_count);
            puntos_en.push_back(res_en.size());

            io_count = 0;
            vector<MBR> res_es = consulta(Estr, 0, cuadrado);
            ios_es.push_back(io_count);
            puntos_es.push_back(res_es.size());
        }

        // calcular promedios, imprimir en consola y guardar en csv
        printf("s = %.4f\n", s);
        printf("%-10s %10s %10s %10s\n", "Arbol", "prom_ios", "prom_pts", "std_pts");

        float p_an = promedio(ios_an);
        printf("Anearest: ios=%.1f  puntos=%.1f  std=%.1f\n", p_an, promedio(puntos_an), desviacion(puntos_an, promedio(puntos_an)));
        float p_as = promedio(ios_as);
        printf("Astr:     ios=%.1f  puntos=%.1f  std=%.1f\n", p_as, promedio(puntos_as), desviacion(puntos_as, promedio(puntos_as)));
        float p_en = promedio(ios_en);
        printf("Enearest: ios=%.1f  puntos=%.1f  std=%.1f\n", p_en, promedio(puntos_en), desviacion(puntos_en, promedio(puntos_en)));
        float p_es = promedio(ios_es);
        printf("Estr:     ios=%.1f  puntos=%.1f  std=%.1f\n", p_es, promedio(puntos_es), desviacion(puntos_es, promedio(puntos_es)));
        printf("\n");

        fprintf(csv, "%.4f,Anearest,%.1f,%.1f,%.1f\n", s, p_an, promedio(puntos_an), desviacion(puntos_an, promedio(puntos_an)));
        fprintf(csv, "%.4f,Astr,%.1f,%.1f,%.1f\n", s, p_as, promedio(puntos_as), desviacion(puntos_as, promedio(puntos_as)));
        fprintf(csv, "%.4f,Enearest,%.1f,%.1f,%.1f\n", s, p_en, promedio(puntos_en), desviacion(puntos_en, promedio(puntos_en)));
        fprintf(csv, "%.4f,Estr,%.1f,%.1f,%.1f\n", s, p_es, promedio(puntos_es), desviacion(puntos_es, promedio(puntos_es)));
    }

    // esta parte de abajo es el código para lograr el bonus

    // construir el árbol europa bonus usando el método STR
    read_n_points_from_a_file("data/europa_bonus.bin", &hijo_vec, N);
    printf("Leidos puntos europa bonus\n"); fflush(stdout);
    create_r_tree_with_str(hijo_vec, &nodo_vec);
    printf("Europa Bonus construido con metodo STR\n"); fflush(stdout);
    save_tree_to_binary_file("results/bin/EuropaBonusSTR.bin", &nodo_vec);
    printf("Arbol de Europa Bonus guardado\n"); fflush(stdout);
    hijo_vec.clear(); nodo_vec.clear();

    // abrir el archivo binario del árbol de europa bonus
    ifstream EuropaBonusSTR("results/bin/EuropaBonusSTR.bin", ios::binary);

    // realizar una consulta de los edificios en la isla de Sicilia, Italia
    MBR cuadrado_para_bonus = {12, 16.39, 36.4, 38.55};
    vector<MBR> res_bonus = consulta(EuropaBonusSTR, 0, cuadrado_para_bonus);

    // abrir csv para guardar resultados
    FILE* csv_bonus = fopen("results/resultados_bonus.csv", "w");
    fprintf(csv_bonus, "longitud,latitud\n");

    // guardar las coordenadas de los puntos obtenidos en el csv
    for (auto punto: res_bonus) {
        fprintf(csv_bonus, "%.4f,%.4f\n", punto.x1, punto.y1);
    }

    // Por último cerramos todos los archivos abiertos
    Anearest.close();
    Astr.close();
    Enearest.close();
    Estr.close();
    EuropaBonusSTR.close();
    fclose(csv);
    fclose(csv_bonus);
}