# Iteración de Subespacio y Factorización QR

Solución en C de la Tarea 7 del curso de Métodos Numéricos (Maestría en Ciencias con Especialidad en Computación y Matemáticas Industriales, CIMAT), impartido por los Dres. Salvador Botello Rionda y Luis Daniel Blanco Cocom.

## Descripción

Dos aplicaciones de la ortogonalización de Gram-Schmidt:

- **Factorización QR** — descompone `A = QR` (`Q` ortogonal, `R` triangular superior) y la usa para resolver `Ax = b` sin necesidad de eliminación gaussiana ni pivoteo.
- **Iteración de subespacio** — generaliza el método de la potencia inversa para encontrar, de una sola vez, los `k` valores propios más pequeños en magnitud de una matriz grande: en cada iteración resuelve un sistema lineal para un bloque de `k` vectores (no solo uno), los reortogonaliza con QR, y extrae los eigenvalores aproximados de la diagonal de la matriz proyectada.

Ambos programas comparten la librería de álgebra lineal (`tools.c` / `tools.h`) usada en las tareas anteriores.

## Contenido

| Archivo | Descripción |
|---|---|
| `src/qr_solver.c` | Factoriza `A = QR` por Gram-Schmidt y resuelve `Ax = b`. |
| `src/subespacio.c` | Calcula los 6 valores propios más pequeños en magnitud de una matriz `A` por iteración de subespacio (usa factorización de Crout en cada paso y re-ortogonalización QR). |
| `src/tools.c`, `src/tools.h` | Librería de álgebra lineal compartida: E/S de archivos, operaciones vectoriales/matriciales, factorización de matrices, métodos iterativos, métodos de valores propios. |
| `data/Eigen_3x3.txt`, `data/Eigen_50x50.txt`, `data/Eigen_125x125.txt` | Matrices de prueba. |
| `data/V_sys_3x1.txt`, `data/V_sys_125x1.txt` | Vectores `b` de prueba para el solver QR. |
| `docs/reporte.pdf` | Reporte completo: demostración del método de la potencia generalizada, marco teórico, pseudocódigo y resultados. |
| `docs/enunciado.pdf` | Enunciado original de la tarea. |

## Compilación y ejecución

```bash
gcc src/qr_solver.c src/tools.c -o qr_solver -lm
gcc src/subespacio.c src/tools.c -o subespacio -lm
```

**QR** — recibe la matriz y el vector `b`, en ese orden:

```bash
./qr_solver data/Eigen_3x3.txt data/V_sys_3x1.txt
```

Genera `sol.txt` con el vector solución.

**Iteración de subespacio** — recibe solo la matriz; calcula siempre 6 valores propios (`k = 6` está fijo en el código, según lo pedido en el enunciado). Requiere matrices con `n ≥ k = 6`:

```bash
./subespacio data/Eigen_50x50.txt
```

Genera `eigenvalores.txt` con los 6 valores propios más pequeños en magnitud.

### Formato de los archivos de entrada

- **Matriz**: primera línea `n m` (filas, columnas), seguida de `n` líneas con `m` valores separados por espacios.
- **Vector**: primera línea con el número de elementos, seguida de un valor por línea.

## Resultados principales

- **QR**: para el sistema 3×3, la solución coincide exactamente con la obtenida por eliminación gaussiana en tareas anteriores (`3.011577, -2.408636, 7.127972`), confirmando que ambos métodos —directos y por factorización ortogonal— llegan al mismo resultado. Para el sistema de 125×125, disperso, la solución también coincide con el vector de referencia.
- **Iteración de subespacio**: verificado contra el método de la potencia inversa (calculado independientemente, un valor propio a la vez) como referencia cruzada. Para la matriz de 50×50, los 6 valores propios más pequeños calculados por ambos métodos coinciden con precisión de al menos 4 cifras decimales; para la matriz de 125×125 —con un espectro mucho más concentrado cerca de cero (`~10⁻⁶`)— la coincidencia también es cercana, aunque el problema es más sensible al mal condicionamiento cuando los valores propios están muy próximos entre sí.

Ver `docs/reporte.pdf` para el desarrollo completo, la demostración del método de la potencia generalizada y las tablas de resultados.

## Autor

Kathia Rangel Pompa — Maestría en Ciencias de la Computación, CIMAT
