# Arboles-enraizados-y-DFS

Implementacion en C++ de arboles enraizados mediante listas de adyacencia, recorrido DFS (recursivo e iterativo) y el recorrido de Euler

## Estructura del proyecto
- `include/` y `src/`: Implementación de `Graph`, `DFS` y `EulerTour`.
- `tests/`: Pruebas unitarias y condiciones límite.
- `experiments/`: Benchmarks reproducibles comparando consultas $O(1)$ vs. ingenuas $O(N)$ y DFS recursivo vs. iterativo.
- `codeforce/`: Solución al proble 1006E de Codeforce 
- `examples/`: Casos de entrada de ejemplo.

## 3. Requisitos y Compilación

* **Compilador:** `g++` con soporte para estándar **C++17** (`-std=c++17`).
* **Herramienta de construcción:** `make` (también se incluyen comandos directos).

### Comandos rápidos con `Makefile`

```bash
# 1. Compilar el programa principal (genera ./tree_app)
make

# 2. Compilar y ejecutar las pruebas unitarias (genera ./run_tests)
make test

# 3. Compilar y ejecutar los experimentos de rendimiento (genera ./benchmark)
make bench

# 4. Limpiar binarios generados
make clean
```

### Compilación manual sin `make`

```bash
# Programa principal
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/Graph.cpp src/DFS.cpp src/EulerTour.cpp src/main.cpp -o tree_app

# Pruebas unitarias
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/Graph.cpp src/DFS.cpp src/EulerTour.cpp tests/test.cpp -o run_tests

# Benchmark experimental
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/Graph.cpp src/DFS.cpp src/EulerTour.cpp experiments/benchmark.cpp -o benchmark
```

---

## 4. Guía de Ejecución

### Programa Principal (`./tree_app`)
Lee un árbol desde un archivo de texto (por defecto `examples/tree1.txt`), construye los vectores paralelos del DFS, imprime la tabla completa de atributos y compara las consultas de subárboles:

```bash
./tree_app
# Presionar Enter para usar 'examples/tree1.txt' o ingresar otra ruta (ej. examples/tree2.txt)
```

### Formato de los archivos de entrada (`examples/*.txt`)
```text
n                   # Número de nodos (1..n)
v1 v2 ... vn        # Valores asociados a cada nodo
u1 w1               # n - 1 aristas no dirigidas
...
q                   # Número de consultas
x1 ... xq           # Nodos cuyas sumas de subárbol se desean consultar
```

### Pruebas Unitarias (`./run_tests`)
Verifica la corrección de los invariantes en árboles generales, equivalencia entre `dfs()` y `dfsIterativo()`, cambio de raíz (*rerooting*) y condiciones límite ($N = 1$ y árboles en cadena):

```bash
./run_tests
```

---

## 5. Análisis Teórico y Resultados Experimentales

### Complejidad Asintótica

| Operación / Fase | Complejidad Temporal | Complejidad Espacial | Descripción |
| :--- | :---: | :---: | :--- |
| Construcción de `Graph` | $O(N)$ | $O(N)$ | Almacenamiento en listas de adyacencia `adj[1..n]`. |
| Recorrido `DFS` | $O(N)$ | $O(N)$ | Cálculo de `parent`, `depth`, `subtreeSize`, `tIn` y `tOut`. |
| Construcción `EulerTour` | $O(N)$ | $O(N)$ | Aplanamiento en `flatTree` y cálculo de `prefSum`. |
| Consulta `querySubtree(u)` | **$O(1)$** | $O(1)$ | Resta directa: `prefSum[tOut[u] + 1] - prefSum[tIn[u]]`. |
| Consulta `querySubtreeNaive(u)` | $O(N)$ | $O(1)$ | Suma iterativa sobre todo el intervalo del subárbol. |

### Mediciones Reproducibles (`./benchmark`)
Ejecutado con semilla fija (`srand(12345)`), optimización `-O2` y $Q = 500$ consultas aleatorias por escenario:

| Nodos ($N$) | Topología | DFS Recursivo (ms) | DFS Iterativo (ms) | Euler $O(1)$ (ms) | Ingenuo $O(N)$ (ms) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| $1\,000$ | Aleatorio | $0.0256$ | $0.0553$ | $0.0007$ | $0.0084$ |
| $1\,000$ | Cadena | $0.0719$ | $0.0497$ | $0.0007$ | $0.3603$ |
| $10\,000$ | Aleatorio | $0.4115$ | $0.7371$ | $0.0015$ | $0.0120$ |
| $10\,000$ | Cadena | $0.8822$ | $0.4785$ | $0.0009$ | $3.2813$ |
| $100\,000$ | Aleatorio | $7.5901$ | $14.5107$ | $0.0059$ | $0.0203$ |
| $100\,000$ | Cadena | *Stack Limit* | **$5.5334$** | **$0.0109$** | **$30.5447$** |
| $1\,000\,000$ | Aleatorio | $203.5640$ | $316.2490$ | $0.0141$ | $0.0702$ |
| $1\,000\,000$ | Cadena | *Stack Limit* | **$53.9482$** | **$0.0131$** | **$340.6280$** |

**Conclusiones experimentales:**
* En árboles tipo cadena de $10^6$ nodos, el recorrido de Euler responde 500 consultas en **$0.013\text{ ms}$**, superando en más de **$26\,000\times$** al enfoque ingenuo ($340.628\text{ ms}$).
* En topologías lineales con $N > 10^4$, la recursión profunda excede la pila del sistema operativo, demostrando la necesidad práctica de `dfsIterativo()` con pila explícita en el *heap*.

---

## 6. Aplicación a Programación Competitiva

* **Problema resuelto:** [Codeforces 1006E — Military Problem](https://codeforces.com/problemset/problem/1006/E)
* **Archivos:** `codeforce/solution.cpp`, `codeforce/explanation.md`, `codeforce/1006E.pdf` y `codeforce/Codeforce.png`
* **Resumen:** Permite responder hasta $2 \cdot 10^5$ consultas sobre el $k$-ésimo subordinado en recibir una orden DFS dentro de un subárbol en tiempo **$O(1)$** por consulta (`visitOrder[tIn[u] + k - 1]`), reduciendo la complejidad total de $O(N \cdot Q)$ (TLE) a **$O(N \log N + Q)$** (*Accepted*).

---

## 7. Referencias Bibliográficas

1. Cormen, T. H., Leiserson, C. E., Rivest, R. L. y Stein, C. (2022). *Introduction to Algorithms* (4.ª ed.). MIT Press. Secciones §10.3 (*Representing Rooted Trees*), §20.1 (*Representations of Graphs*) y §20.3 (*Depth-First Search*).
2. Laaksonen, A. (2024). *Guide to Competitive Programming* (3.ª ed.). Springer. Capítulo 11 (*Tree Algorithms*).
