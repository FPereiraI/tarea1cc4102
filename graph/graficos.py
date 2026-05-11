import pandas as pd           # manejo de datos csv
import matplotlib.pyplot as plt  # graficos
import os # la ruta

path = os.path.dirname(__file__)

# leer resultados generados por el programa C++
df = pd.read_csv(path + "/../results/resultados.csv")

arboles = ["Anearest", "Astr", "Enearest", "Estr"]
colores  = ["blue", "red", "green", "orange"]

# --- GRAFICO 1 ---
# Promedio de I/Os (lecturas a disco) por consulta en funcion del lado s del cuadrado
# Muestra que tan costosa es la busqueda para cada metodo de bulk-loading y dataset
plt.figure(figsize=(10, 5))
for arbol, color in zip(arboles, colores):
    datos = df[df["arbol"] == arbol]
    plt.plot(datos["s"], datos["prom_ios"], marker="o", label=arbol, color=color)
plt.xlabel("s (lado del cuadrado de consulta)")
plt.ylabel("Promedio de I/Os")
plt.title("Promedio de lecturas a disco por consulta según s")
plt.legend()
plt.grid(True)
plt.xticks([0.0025, 0.005, 0.01, 0.025, 0.05], ['0.0025', '0.005', '0.01', '0.025', '0.05'])
plt.savefig(path + "/results/grafico_ios.png")  # guardar imagen
plt.show()

# --- GRAFICO 2 ---
# Promedio de puntos encontrados por consulta en funcion de s
# Las barras de error muestran la desviacion estandar entre las 100 consultas:
#   - desviacion baja: las consultas retornaron cantidades similares de puntos
#   - desviacion alta: algunas consultas retornaron muchos puntos y otras muy pocos
#     (indica distribucion no uniforme de los datos, como en el dataset de Europa)
plt.figure(figsize=(10, 5))
for arbol, color in zip(arboles, colores):
    datos = df[df["arbol"] == arbol]
    plt.errorbar(datos["s"], datos["prom_puntos"], yerr=datos["std_puntos"],
                 marker="o", label=arbol, color=color, capsize=5)
plt.xlabel("s (lado del cuadrado de consulta)")
plt.ylabel("Promedio de puntos encontrados")
plt.title("Promedio de puntos encontrados por consulta según s")
plt.legend()
plt.grid(True)
plt.xticks([0.0025, 0.005, 0.01, 0.025, 0.05], ['0.0025', '0.005', '0.01', '0.025', '0.05'])
plt.savefig(path + "/results/grafico_puntos.png")  # guardar imagen
plt.show()

# --- GRAFICO 3 ---
# Tiempo de construccion de cada arbol en funcion de N
# Muestra como escala el tiempo de construccion para cada metodo y dataset
df2 = pd.read_csv(path + "/../results/construccion.csv")

plt.figure(figsize=(10, 5))
combos = [
    ("NearestX", "aleatorio", "blue",   "Anearest"),
    ("STR",      "aleatorio", "red",    "Astr"),
    ("NearestX", "europa",    "green",  "Enearest"),
    ("STR",      "europa",    "orange", "Estr"),
]
for metodo, dataset, color, label in combos:
    datos = df2[(df2["metodo"] == metodo) & (df2["dataset"] == dataset)]
    plt.plot(datos["N"], datos["tiempo"], marker="o", label=label, color=color)

plt.xlabel("N (cantidad de puntos)")
plt.ylabel("Tiempo de construcción (segundos)")
plt.title("Tiempo de construcción de R-trees según N")
plt.xscale("log", base=2)  # eje x en escala logaritmica base 2
plt.xticks([1<<i for i in range(15, 25)], [f"2^{i}" for i in range(15, 25)], rotation=45)
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig(path + "/results/grafico_construccion.png")
plt.show()


# --- GRAFICO 4 ---
# Muestra las ubicaciones de los edificios en los alrededores de la isla de Sicilia, Italia

df = pd.read_csv(path + "/../results/resultados_bonus.csv")
plt.figure(figsize=(11, 7))
plt.scatter(df.longitud, df.latitud, marker="o", label="Edificios", color="blue")
plt.xlabel("Longitud [°]")
plt.ylabel("Latitud [°]")
plt.title("Edificios en los alrededores de la isla de Sicilia, Italia")
plt.legend(loc="lower right")
plt.grid(True)
plt.savefig(path + "/results/grafico_bonus.png")  # guardar imagen
plt.show()