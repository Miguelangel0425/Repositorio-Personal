#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

long long fibonacciDinamico(int n, bool mostrarPasos);
long long fibonacciRecursivo(int n);
int contarLlamadas(int n);
void mostrarMenu();
void compararMetodos();
void explicarProgramacionDinamica();
void mostrarArbolRecursion(int n, int nivel = 0);

int main() {
    int opcion;
    
    cout << "========================================\n";
    cout << "  FIBONACCI - PROGRAMACION DINAMICA\n";
    cout << "========================================\n\n";
    
    do {
        mostrarMenu();
        cout << "\nSeleccione una opcion: ";
        cin >> opcion;
        cout << "\n";
        
        switch(opcion) {
            case 1: {
                // Fibonacci con Programación Dinámica (con pasos)
                int n;
                cout << "Ingrese n: ";
                cin >> n;
                
                if (n < 0) {
                    cout << "Error: n debe ser no negativo\n";
                    break;
                }
                
                cout << "\n--- PROGRAMACION DINAMICA (PASO A PASO) ---\n";
                auto inicio = high_resolution_clock::now();
                long long resultado = fibonacciDinamico(n, true);
                auto fin = high_resolution_clock::now();
                
                duration<double, milli> duracion = fin - inicio;
                
                cout << "\nResultado: Fibonacci(" << n << ") = " << resultado << endl;
                cout << "Tiempo: " << fixed << setprecision(4) << duracion.count() << " ms\n";
                break;
            }
            
            case 2: {
                // Fibonacci Recursivo
                int n;
                cout << "Ingrese n (recomendado <= 40): ";
                cin >> n;
                
                if (n < 0) {
                    cout << "Error: n debe ser no negativo\n";
                    break;
                }
                
                if (n > 40) {
                    cout << "Advertencia: esto puede tardar mucho tiempo...\n";
                }
                
                cout << "\n--- METODO RECURSIVO ---\n";
                auto inicio = high_resolution_clock::now(); // Tiempo de inicio
                long long resultado = fibonacciRecursivo(n); // Cálculo recursivo
                auto fin = high_resolution_clock::now(); // Tiempo de finalización
                
                duration<double, milli> duracion = fin - inicio;  // Tiempo en milisegundos
                
                cout << "Resultado: Fibonacci(" << n << ") = " << resultado << endl;
                cout << "Tiempo: " << fixed << setprecision(4) << duracion.count() << " ms\n";
                cout << "Llamadas recursivas realizadas: " << contarLlamadas(n) << endl;
                break;
            }
            
            case 3: {
                // Comparar métodos
                compararMetodos();
                break;
            }
            
            case 4: {
                // Visualizar árbol de recursión
                int n;
                cout << "Ingrese n (recomendado <= 8 para visualizar): ";
                cin >> n;
                
                if (n < 0 || n > 10) {
                    cout << "Error: n debe estar entre 0 y 10 para visualizacion\n";
                    break;
                }
                
                cout << "\n--- ARBOL DE RECURSION ---\n";
                cout << "Muestra como se llama recursivamente:\n\n";
                mostrarArbolRecursion(n);
                cout << "\nLos calculos se repiten varias veces de forma innecesaria.\n";
                break;
            }
            
            case 0:
                cout << "Saliendo del programa...\n";
                break;
                
            default:
                cout << "Opcion invalida\n";
        }
        
        if (opcion != 0) {
            cout << "\nPresione Enter para continuar...";
            cin.ignore();
            cin.get();
            cout << "\n\n";
        }
        
    } while(opcion != 0);
    
    return 0;
}

void mostrarMenu() {
    cout << "========================================\n";
    cout << "              MENU PRINCIPAL\n";
    cout << "========================================\n";
    cout << "1. Fibonacci con Programacion Dinamica (ver pasos)\n";
    cout << "2. Fibonacci Recursivo\n";
    cout << "3. Comparar ambos metodos\n";
    cout << "4. Visualizar arbol de recursion\n";
    cout << "0. Salir\n";
}

// Programación Dinámica con visualización paso a paso
long long fibonacciDinamico(int n, bool mostrarPasos) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    
    vector<long long> dp(n + 1);
    dp[0] = 0;
    dp[1] = 1;
    
    if (mostrarPasos) {
        cout << "\nCreando arreglo dp de tamano " << (n + 1) << endl;
        cout << "Inicializando: dp[0] = 0, dp[1] = 1\n\n";
        cout << "Calculando valores iterativamente:\n";
        cout << "-----------------------------------\n";
    }
    
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
        
        if (mostrarPasos) {
            cout << "dp[" << i << "] = dp[" << (i-1) << "] + dp[" << (i-2) 
                << "] = " << dp[i-1] << " + " << dp[i-2] 
                << " = " << dp[i] << endl;
        }
    }
    
    if (mostrarPasos) {
        cout << "\nArreglo final: [";
        for (int i = 0; i <= n; i++) {
            cout << dp[i];
            if (i < n) cout << ", ";
        }
        cout << "]\n";
    }
    
    return dp[n];
}

// Recursivo puro
long long fibonacciRecursivo(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fibonacciRecursivo(n - 1) + fibonacciRecursivo(n - 2);
}

// Contar llamadas recursivas
int contarLlamadas(int n) {
    if (n == 0 || n == 1) return 1;
    return 1 + contarLlamadas(n - 1) + contarLlamadas(n - 2);
}

// Comparar ambos métodos
void compararMetodos() {
    cout << "========================================\n";
    cout << "     COMPARACION DE METODOS\n";
    cout << "========================================\n\n";
    
    cout << left << setw(8) << "n" 
        << setw(20) << "Dinamico (ms)" 
        << setw(20) << "Recursivo (ms)"
        << setw(15) << "Llamadas Rec." << endl;
    cout << string(63, '-') << endl;
    
    for (int n : {5, 10, 15, 20, 25, 30, 35}) {
        // Dinámico
        auto inicioDin = high_resolution_clock::now(); // Tiempo de inicio
        long long resDin = fibonacciDinamico(n, false); // Cálculo dinámico
        auto finDin = high_resolution_clock::now(); // Tiempo de finalización
        duration<double, milli> duracionDin = finDin - inicioDin;
        
        // Recursivo
        auto inicioRec = high_resolution_clock::now(); // Tiempo de inicio
        long long resRec = fibonacciRecursivo(n); // Cálculo recursivo
        auto finRec = high_resolution_clock::now(); // Tiempo de finalización
        duration<double, milli> duracionRec = finRec - inicioRec;
        
        int llamadas = contarLlamadas(n);
        
        cout << left << setw(8) << n
            << setw(20) << fixed << setprecision(6) << duracionDin.count()
            << setw(20) << duracionRec.count()
            << setw(15) << llamadas << endl;
    }
    
    cout << "\nCONCLUSION:\n";
    cout << "- Programacion Dinamica: Tiempo crece LINEALMENTE O(n)\n";
    cout << "- Recursion: Tiempo crece EXPONENCIALMENTE O(2^n)\n";
    cout << "- A mayor n, la diferencia se hace grande.\n";
}


// Visualizar árbol de recursión
void mostrarArbolRecursion(int n, int nivel) {
    // Indentación
    for (int i = 0; i < nivel; i++) {
        cout << "  ";
    }
    
    cout << "fib(" << n << ")";
    
    if (n == 0 || n == 1) {
        cout << " = " << n << " (caso base)" << endl;
        return;
    }
    
    cout << endl;
    mostrarArbolRecursion(n - 1, nivel + 1);
    mostrarArbolRecursion(n - 2, nivel + 1);
}