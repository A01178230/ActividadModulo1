Actividad Módulo 1.
José Manuel Sánchez Pérez — A01178230  

---

## 1. Descripción de la actividad

Esta entrega resuelve, de forma **individual**, los Problemas **1–7** del Módulo 1 (Cap. 1).  
Cuando el enunciado requiere implementación, se usa **C++**; cuando es teórico, se presenta la **demostración/análisis**. Además, agrego un **apéndice opcional** (no evaluado en Módulo 1) con tres métodos de *0/1 knapsack* en C++ para practicar.

**Bloques cubiertos**
- Complejidad (Problemas 1–3).
- Divide y Vencerás (Problemas 4–7), con foco en arreglos **k-sorted**:
  - Verificador de condición `A[i] <= A[i+k]`.
  - Algoritmo para convertir un arreglo arbitrario a *k*-sorted en **O(n log(n/k))**.
  - Ordenar un *k*-sorted en **O(n log k)** con *min-heap*.
  - Versión iterativa del **Algoritmo XX** (mínimo en Θ(n)).

---

## 2. Estructura del proyecto

actividad_modulo1/
├─ README.md
└─ src/
├─ k_sorted.cpp # Problema 5 (c, d, e) + minXX (Prob. 4)
├─ knapsack_methods.hpp # (Apéndice) Greedy, DP y B&B 0/1 knapsack
└─ knapsack_demo.cpp # (Apéndice) programa demo

---

## 3. Cómo compilar y ejecutar

> Requiere g++ (C++17 o superior). En macOS/Linux puedes usar `clang++` en su lugar.

**Problema 5 (+ Algoritmo XX del 4)**  
    g++ -O2 -std=c++17 src/k_sorted.cpp -o ksorted  
    ./ksorted

**(Apéndice opcional) Knapsack demo**  
    g++ -O2 -std=c++17 src/knapsack_demo.cpp -o knap  
    ./knap

**Salida esperada (resumen)**
- `ksorted` imprime: arreglo convertido a *k*-sorted, verificación `A[i] <= A[i+k]` (OK/FAIL), arreglo totalmente ordenado y el mínimo de un arreglo por `minXX`.
- `knap` (apéndice) compara valores Greedy vs DP vs B&B para un catálogo de prueba.

---

## 4. Respuestas y **análisis de complejidad**

### Problema 1 — Comparaciones asintóticas
**(a)** f(n)= (n²−n)/2, g(n)=3n → f(n)=Ω(g(n)) y g(n)=O(f(n)); no son Θ iguales.  
**(b)** f(n)=n log n, g(n)=½ n^{3/2} → f(n)=O(g(n)) y g(n)∉O(f(n)).

### Problema 2 — Sumas geométricas
Σ(7^i + 3·2^i) de i=1..n = (7^{n+1}-7)/6 + 3(2^{n+1}-2) = **Θ(7^n)**.

### Problema 3 — Pseudocódigo de tres bucles
La operación `r += 2` se ejecuta  
2·Σ_{j=2..n} j(j−1) = **(2/3)·n(n+1)(n−1)**.  
**Tiempo:** Θ(n³). **Espacio:** O(1).

### Problema 4 — Algoritmo XX
Devuelve `min(A)`. Recurrencia T(n)=T(n−1)+Θ(1) ⇒ **Θ(n)**. Espacio **Θ(1)** (versión iterativa incluida).

### Problema 5 — Arreglos *k*-sorted
**(a)** 1-sorted ⇔ arreglo no decreciente.  
**(b)** Ejemplo 2-sorted no ordenado: ⟨1,3,2,4,5,7,6,8,9,10⟩.  
**(c)** Equivalencia: con S_i=Σ_{t=0}^{k−1} A[i+t], se cumple S_{i+1}−S_i = A[i+k]−A[i];  
por tanto S_{i+1}≥S_i ⇔ A[i+k]≥A[i] ⇔ *k*-sorted.  
**(d)** *k-sortear* en O(n log(n/k)): ordenar k subsecuencias de índices ≡ r (mod k) (longitud ≈ n/k) y escribir de vuelta.  
**(e)** Ordenar un *k*-sorted en O(n log k): usar *min-heap* de tamaño k+1 (siempre hay a lo más k posiciones de desfase).

### Problema 6 — Profundidad de quicksort con partición fija 1−α : α
Mejor caso (siempre escoges subarreglo pequeño): α^{d_min} n ≈ 1 ⇒ d_min ≈ −log n / log α.  
Peor caso (siempre el grande): (1−α)^{d_max} n ≈ 1 ⇒ d_max ≈ −log n / log(1−α).

### Problema 7 — Recurrencias con costo no polinómico (ejemplo)
T(n)=2T(n/2)+n/log n. Por Akra–Bazzi con p=1:  
T(n)=Θ( n·(1+∫_1^n (1/(u log u)) du) ) = **Θ(n log log n)**.

---

## 5. Cómo validar rápido

1) Ejecuta `./ksorted` y verifica:  
   (i) El arreglo resultante es *k*-sorted (mensaje “OK”),  
   (ii) El arreglo queda totalmente ordenado tras `sort_k_sorted`,  
   (iii) `minXX` coincide con el mínimo evidente.

2) (Opcional) Ejecuta `./knap` y comprueba que **DP** y **B&B** coinciden (óptimos) y que **Greedy** puede diferir en C2.