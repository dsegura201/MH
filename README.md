<h1 align="center">🧬 Metaheurísticas · UGR</h1>

<p align="center">
  Prácticas de Metaheurísticas del Doble Grado en Informática y Matemáticas (Universidad de Granada).<br>
  Resolución del <b>Problema de Agrupamiento con Restricciones (PAR)</b> con búsquedas, algoritmos genéticos, meméticos y trayectorias en <b>C++17</b>.
</p>

---

## 🎯 El problema

**PAR** es un *clustering* con restricciones: hay que agrupar los datos en `k` clusters minimizando la distancia intra-cluster y, a la vez, incumpliendo el menor número posible de restricciones *must-link* y *cannot-link*.

Todas las técnicas optimizan la misma función objetivo (**fitness = distancia media intra-cluster + λ · restricciones incumplidas**), así que los resultados son directamente comparables. **Menor fitness, mejor solución.**

| Dataset | Clusters (`k`) | Restricciones |
|---|:-:|:-:|
| 🦁 **Zoo** | 7 | 15 % y 30 % |
| 🍷 **Glass** | 7 | 15 % y 30 % |
| 🧪 **Bupa** | 16 | 15 % y 30 % |

---

## 🗂️ Prácticas

| | Práctica | Algoritmos |
|:-:|---|---|
| 🔍 | [**P1** · Búsquedas básicas](./P1) | Aleatoria · Greedy · Búsqueda Local |
| 🧬 | [**P2** · Poblaciones](./P2) | Genéticos generacionales y estacionarios (**AGG-UN, AGG-SF, AGE-UN, AGE-SF**) · Meméticos (**AM-All, AM-Rand, AM-Best**) |
| 🔥 | [**P3** · Trayectorias](./P3) | Enfriamiento Simulado (**ES**) · Búsqueda Multiarranque Básica (**BMB**) · **ILS-BL** · **ILS-ES** |

---

## 📊 Resultados

Fitness de las 10 ejecuciones por algoritmo (semillas 42–51) en Zoo 15 %, Zoo 30 %, Glass 15 % y Bupa 15 %. Cuanto más abajo, mejor.

<p align="center">
  <img src="assets/boxplots_comparativa.png" alt="Boxplots comparando todos los algoritmos" width="100%">
</p>

Fitness medio (Zoo 15 %):

| Algoritmo | Random | Greedy | BL | AGG-SF | BMB | ILS-BL | ES | ILS-ES |
|---|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **Fitness** | 1.918 | 1.502 | 1.069 | 1.071 | 1.029 | 1.009 | 0.986 | **0.980** |

Lo que se ve de un vistazo: Greedy mejora mucho a Random, la Búsqueda Local da otro gran salto y las técnicas de trayectorias de la P3 (ES e ILS-ES) afinan el resultado en Zoo y Glass. En Bupa, con `k = 16`, la Búsqueda Local y sus variantes con BL ganan al Enfriamiento Simulado.

---

## 🚀 Cómo compilarlo y ejecutarlo

Cada práctica es un proyecto CMake independiente.

```bash
cd P3/software
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make
cd ..                      # los datasets se leen desde ./datos
./build/run_all_cases [maxevals] [semilla]   # por defecto: 100000 evaluaciones y semilla 42
```

Cada ejecución lanza los 6 casos (3 datasets × 2 niveles de restricciones), repite 10 veces con semillas consecutivas e imprime fitness, distancia, infactibilidad, evaluaciones y tiempo.

---

## 🧱 Estructura de cada práctica

```text
software/
├── main.cpp      # lanza todos los casos y muestra resultados
├── src/          # implementación de los algoritmos
├── inc/          # cabeceras
├── common/       # clases base (problema, solución, MH, utilidades, aleatorios)
├── datos/        # datasets Zoo, Glass, Bupa y sus restricciones
└── results/      # CSV, boxplots y salida de las ejecuciones
```
