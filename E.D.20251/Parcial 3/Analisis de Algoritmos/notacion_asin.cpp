#include <iostream>
using namespace std;


int sumaArray(int arr[], int n) {
    int suma = 0;              // 1 OE (asignación)
    
    for (int i = 0; i < n; i++) {
        // Inicialización: i = 0           → 1 OE
        // Condición: i < n                → n+1 OE (se evalúa n+1 veces)
        // Incremento: i++                 → n OE (se ejecuta n veces)
        
        suma = suma + arr[i];  // 2n OE (acceso al array + suma + asignación)
    }
    
    return suma;               // 1 OE (retorno)
}

/*
═══════════════════════════════════════════════════════════════════════
CONTEO TOTAL DE OPERACIONES ELEMENTALES:
═══════════════════════════════════════════════════════════════════════

1. Asignación inicial (suma = 0):                    1 OE
2. Inicialización del for (i = 0):                   1 OE
3. Comparación i < n (se hace n+1 veces):            (n+1) OE
4. Incremento i++ (se hace n veces):                 n OE
5. Operaciones dentro del ciclo (se hace n veces):   2n OE
   - Acceso arr[i]:                                  n OE
   - Suma y asignación:                              n OE
6. Retorno:                                          1 OE

═══════════════════════════════════════════════════════════════════════
FUNCIÓN DE EJECUCIÓN T(n):
═══════════════════════════════════════════════════════════════════════

T(n) = 1 + 1 + (n+1) + n + 2n + 1
T(n) = 1 + 1 + n + 1 + n + 2n + 1
T(n) = 4n + 4

═══════════════════════════════════════════════════════════════════════
FUNCIÓN ASINTÓTICA (Notación Big O):
═══════════════════════════════════════════════════════════════════════

T(n) = 4n + 4

Cuando n → ∞:
- El término 4n crece linealmente
- El término constante 4 es insignificante comparado con 4n
- Los coeficientes constantes (4) no afectan el orden de crecimiento

Por lo tanto:
T(n) = O(n)  ← COMPLEJIDAD LINEAL

═══════════════════════════════════════════════════════════════════════
VERIFICACIÓN EMPÍRICA:
═══════════════════════════════════════════════════════════════════════
*/

int main() {
    cout << "╔══════════════════════════════════════════════════════════╗\n";
    cout << "║         ANÁLISIS DE COMPLEJIDAD - SUMA DE ARRAY         ║\n";
    cout << "╚══════════════════════════════════════════════════════════╝\n\n";
    
    // Ejemplo con n = 5
    int arr[] = {10, 20, 30, 40, 50};
    int n = 5;
    
    cout << "Array: [10, 20, 30, 40, 50]\n";
    cout << "Tamaño n = " << n << "\n\n";
    
    cout << "--- EJECUCIÓN PASO A PASO ---\n\n";
    
    // Simulación manual con conteo de operaciones
    int oe = 0; // Contador de operaciones elementales
    
    int suma = 0;                    
    oe++; 
    cout << "1. suma = 0               → OE: " << oe << "\n";
    
    oe++; // Inicialización i = 0
    cout << "2. i = 0                  → OE: " << oe << "\n\n";
    
    for (int i = 0; i < n; i++) {
        oe++; // Comparación i < n
        cout << "Iteración " << (i+1) << ":\n";
        cout << "  - Comparar i < n      → OE: " << oe << "\n";
        
        oe++; // Acceso a arr[i]
        cout << "  - Acceder arr[" << i << "] = " << arr[i] << " → OE: " << oe << "\n";
        
        suma = suma + arr[i];
        oe++; // Suma y asignación
        cout << "  - suma = " << suma << "        → OE: " << oe << "\n";
        
        if (i < n-1) {
            oe++; // Incremento i++
            cout << "  - i++                 → OE: " << oe << "\n\n";
        }
    }
    
    oe++; // Última comparación i < n (cuando sale del ciclo)
    cout << "\n3. Comparación final (i < n) falsa → OE: " << oe << "\n";
    
    oe++; // Return
    cout << "4. return suma            → OE: " << oe << "\n\n";
    
    cout << "═══════════════════════════════════════════════════════════\n";
    cout << "RESULTADO: suma = " << suma << "\n";
    cout << "TOTAL OPERACIONES ELEMENTALES: " << oe << " OE\n\n";
    
    cout << "--- VERIFICACIÓN DE LA FÓRMULA ---\n\n";
    cout << "T(n) = 4n + 4\n";
    cout << "T(" << n << ") = 4(" << n << ") + 4 = " << (4*n + 4) << " OE\n\n";
    
    if (oe == 4*n + 4) {
        cout << "✓ CORRECTO: " << oe << " = " << (4*n + 4) << "\n\n";
    }
    
    cout << "--- ANÁLISIS ASINTÓTICO ---\n\n";
    cout << "Función de ejecución: T(n) = 4n + 4\n";
    cout << "Complejidad asintótica: O(n)\n\n";
    
    cout << "Cuando n crece:\n";
    cout << "  n = 10    → T(10) = 44 OE\n";
    cout << "  n = 100   → T(100) = 404 OE\n";
    cout << "  n = 1000  → T(1000) = 4004 OE\n";
    cout << "  n = 10000 → T(10000) = 40004 OE\n\n";
    
    cout << "Observación: El crecimiento es LINEAL (proporcional a n)\n";
    cout << "Si n se duplica, las operaciones también se duplican.\n\n";
    return 0;
}
/*

═══════════════════════════════════════════════════════════════════════
TABLA DE COMPARACIÓN:
═══════════════════════════════════════════════════════════════════════

  n    │  T(n) = 4n + 4  │  Aproximación O(n)
───────┼─────────────────┼──────────────────────
   1   │       8         │         1
   5   │      24         │         5
  10   │      44         │        10
  50   │     204         │        50
 100   │     404         │       100
1000   │    4004         │      1000
Para valores grandes de n, la constante +4 y el coeficiente 4 
se vuelven insignificantes.
═══════════════════════════════════════════════════════════════════════
*/