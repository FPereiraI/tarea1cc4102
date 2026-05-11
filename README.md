# Tarea 1 - Bulk-loading de R-trees
**CC4102 - Diseño y Análisis de Algoritmos**

## Integrantes
Jaime Sepúlveda, Oscar Conejeros, Fabián Pereira

**Sección:** 1

---

## Requisitos

### Sistema operativo
Se utilizó Ubuntu 24.04 LTS (probado en WSL2, Windows 11 25H2 26200.8037)

### Compilador
g++:
```bash
    sudo apt update
    sudo apt install g++ -y
```

### Python (únicamente para graficar)
```bash
    sudo apt install python3 python3-pip -y
    pip install pandas matplotlib --break-system-packages
```
---

## Estructura del proyecto
    tarea1/
    ├── data/ ## Los datasets de puntos
    │   ├── europa.bin ## Dataset de edificios de Europa normalizado
    │   ├── europa_bonus.bin ## Dataset de edificios de Europa sin normalizar
    │   └── random.bin ## Dataset de puntos aleatorios
    ├── graph/ ## Donde se crean y guardan los gráficos
    │   ├── graficos.py ## Script para graficar resultados
    │   └── results/ ## Carpeta de guardado de los gráficos
    ├── include/ ## Archivos de cabecera (.h)
    │   ├── consulta.h ## Firmas de funciones de consulta
    │   ├── nearest_x.h ## Firmas de funciones de Nearest-X
    │   ├── rtree.h ## Estructuras base del árbol R (MBR, Hijo, Nodo, Entrada)
    │   └── sort_tile_recursive.h ## Firmas de funciones de Sort-Tile-Recursive
    ├── results/ ## Donde se guardan los resultados de las consultas (.csv)
    │   └── bin/ ## Aquí quedan los archivos binarios (.bin)
    ├── src/ ## Código fuente
    │   ├── consulta.cpp ## Implementación de consultas por rango
    │   ├── nearest_x.cpp ## Implementación de bulk-loading Nearest-X
    │   └── sort _tile_recursive.cpp  ## Implementación de bulk-loading Sort-Tile-Recursive
    ├── main.cpp ## Construcción y experimentos
    └── README.md ## Este archivo

Al ejecutar la tarea, se generarán los siguientes archivos en las direcciones mencionadas a continuación:

    tarea1/
    ├── graph/
    │   └── results/
    │       ├── grafico_bonus.png ## Gráfico con los edificios de la isla de Sicilia, Italia
    │       ├── grafico_construccion.png ## Gráfico del tiempo de construcción de los árboles
    │       ├── grafico_ios.png ## Gráfico del promedio de lecturas de los árboles
    │       └── grafico_puntos.png ## Gráfico del promedio de puntos encontrados de los árboles
    ├── results/
    │   ├── bin/
    │   │   ├── Anearest.bin ## Árbol-r con data aleatoria construido con Nearest-x
    │   │   ├── Astr.bin ## Árbol-r con data aleatoria construido con Sort Tile Recursive
    │   │   ├── Enearest.bin ## Árbol-r con data de Europa construido con Nearest-x
    │   │   ├──  Estr.bin ## Árbol-r con data de Europa construido con Sort Tile Recursive
    │   │   └── EuropaBonusSTR.bin ## Árbol-r con data de Europa sin normalizar construido con STR
    │   ├── construccion.csv ## Archivo con los tiempos de construcción de los árboles
    │   └── resultados.csv ## Archivo con los resultados de las lecturas y puntos encontrados
    └── tarea ## Ejecutable de la tarea

---

## Compilación
```bash
    g++ -std=c++17 -O2 -o tarea main.cpp src/nearest_x.cpp src/sort_tile_recursive.cpp src/consulta.cpp
```
---

## Ejecución
```bash
    ./tarea
```
El ejecutable realiza:
1. Mide el tiempo de construcción para cada N en {2^15, ..., 2^24} (sección 5.1 del enunciado).
2. Construye 4 R-trees con N = 2^24 puntos usando Nearest-X y Sort-Tile-Recursive para el dataset aleatorio y el dataset de Europa normalizado.
3. Guarda los árboles en disco como archivos binarios (Anearest.bin, Astr.bin, Enearest.bin, Estr.bin).
4. Realiza el experimento de consultas de la sección 5.2 del enunciado.
5. Genera los archivos construccion.csv (mediciones tiempo de construcción) y resultados.csv (promedios IOs y puntos encontrados).
6. Construye un R-tree con N = 2^24 puntos usando Sort-Tile-Recursive para el dataset de Europa
sin normalizar (bonus).
7. Realiza una consulta de los edificios en los alrededores de la isla de Sicilia, Italia.
8. Guarda el archivo resultados_bonus.csv con los puntos encontrados por la consulta.

---

## Gráficos

Una vez generados los archivos CSV mediante el ejecutable tarea:
```bash
    python3 graph/graficos.py
```
Genera cuatro imágenes:
- grafico_bonus.png - edificios en la isla de Sicilia, Italia
- grafico_construccion.png - tiempo de construccion por N y método
- grafico_ios.png - promedio de lecturas a disco por consulta según s
- grafico_puntos.png - promedio de puntos encontrados por consulta según s

---

## Librerías C++ utilizadas
- vector
- fstream
- algorithm
- cmath
- cstdlib
- ctime
- chrono
- bits/stdc++.h