# Codeforces 1006E — Military Problem

- **Enlace al problema:** [https://codeforces.com/problemset/problem/1006/E](https://codeforces.com/problemset/problem/1006/E)
- **Dificultad:** 1600
- **Temas aplicados:** Árboles enraizados, Recorrido DFS, Aplanamiento de árbol (*Euler Tour* / `visitOrder`), tiempos de descubrimiento (`tIn`) y tamaño de subárbol (`subtreeSize`).

---

## 1. Descripción del Problema

Se tiene una jerarquía militar modelada como un **árbol enraizado** de $N$ oficiales ($2 \le N \le 2 \cdot 10^5$), donde el oficial `1` es el comandante supremo (la raíz). Cada oficial $i \ge 2$ tiene un superior directo $p_i$.

Cuando un oficial $u$ recibe una orden, la transmite recursivamente siguiendo un recorrido **DFS en preorden**, visitando a sus subordinados directos en **orden numérico creciente**.

Se realizan $Q$ consultas ($1 \le Q \le 2 \cdot 10^5$) de la forma `(u, k)`:
- ¿Cuál es el $k$-ésimo oficial en recibir la orden dentro del subárbol enraizado en $u$ (incluyendo al propio $u$ como el 1.º)?
- Si el subárbol de $u$ tiene menos de $k$ oficiales, responder `-1`.

---

## 2. Por qué falla un enfoque ingenuo

Si por cada consulta `(u, k)` ejecutáramos un recorrido DFS desde el nodo $u$ deteniéndonos al contar $k$ nodos, el peor caso ocurriría en un árbol degenerado en línea con consultas sobre la raíz (`u = 1`, `k = N`):

$$\text{Tiempo ingenuo} = O(N \cdot Q) \approx (2 \cdot 10^5)^2 = 4 \cdot 10^{10} \text{ operaciones} \implies \text{Time Limit Exceeded (TLE)}$$

---

## 3. Solución Óptima mediante Aplanamiento DFS

Aplicando los conceptos desarrollados en nuestras clases `DFS` y `EulerTour`:

1. **Ordenamiento de listas de adyacencia:** Ordenamos `adj[u]` para cada nodo $u$ en $O(N \log N)$ total, garantizando que el DFS visite los hijos en orden creciente.
2. **Preprocesamiento único con DFS ($O(N)$):**
   - Guardamos el orden global de visita en `visitOrder` (0-indexado).
   - Registramos la posición inicial de cada nodo $u$ en `tIn[u]`.
   - Calculamos la cantidad de nodos del subárbol en `subtreeSize[u]`.
3. **Propiedad de contigüidad:** Todos los nodos del subárbol de $u$ aparecen de forma consecutiva en `visitOrder` desde la posición `tIn[u]` hasta `tIn[u] + subtreeSize[u] - 1`.
4. **Consulta en $O(1)$:**
   - Si $k > \text{subtreeSize}[u]$, la respuesta es `-1`.
   - En caso contrario, el $k$-ésimo nodo está exactamente en:
     $$\text{respuesta} = \text{visitOrder}[\text{tIn}[u] + k - 1]$$

---

## 4. Análisis de Complejidad

| Fase | Complejidad Temporal | Complejidad Espacial |
| :--- | :---: | :---: |
| Lectura y ordenamiento de hijos | $O(N \log N)$ | $O(N)$ |
| Recorrido DFS y cálculo de atributos | $O(N)$ | $O(N)$ |
| Responder $Q$ consultas | $O(Q)$ ($O(1)$ c/u) | $O(1)$ |
| **Total** | **$O(N \log N + Q)$** | **$O(N)$** |
