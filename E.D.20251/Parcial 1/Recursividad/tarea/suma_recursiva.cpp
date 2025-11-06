#include <iostream>
#include <vector>
#include <limits>

using namespace std;

class ArregloOps {
private:

    int sumaRec(const vector<int>& v, int n, int profundidad = 0) {
        string sangria(profundidad * 2, ' ');
        
        cout << sangria << "Llamada: sumaRec(v, " << n << ")" << endl;
        
        // CASO BASE: Cuando n == 0 (no hay más elementos que sumar)
        // Justificación: La suma de 0 elementos es 0 por definición matemática
        // Este es el punto de terminación que evita la recursión infinita
        if (n == 0) {
            cout << sangria << "Caso base: retornando 0" << endl;
            return 0;
        }
        
        // Mostrar el elemento que se está procesando
        cout << sangria << "Procesando elemento: v[" << n-1 << "] = " << v[n-1] << endl;
        
        // PASO RECURSIVO: Llamada recursiva para sumar los primeros n-1 elementos
        // Estrategia: suma(v, n) = v[n-1] + suma(v, n-1)
        // Justificación: Dividimos el problema en el último elemento más la suma
        // de todos los elementos anteriores
        cout << sangria << "Llamando a sumaRec(v, " << n-1 << ")..." << endl;
        int sumaParcial = sumaRec(v, n-1, profundidad + 1);
        
        // Combinación de resultados: elemento actual + suma parcial anterior
        int resultado = v[n-1] + sumaParcial;
        cout << sangria << v[n-1] << " + " << sumaParcial << " = " << resultado << endl;
        cout << sangria << "Retornando: " << resultado << endl;
        
        return resultado;
        
        // RIESGO DE RECURSIÓN INFINITA:
        // Existe si n no se reduce hacia el caso base (n == 0)
        // Control: Garantizado porque n se decrementa en 1 en cada llamada
        // La secuencia n → n-1 → n-2 → ... → 0 asegura la terminación
        // Para n >= 0, siempre se alcanza el caso base
    }

public:

    int suma(const vector<int>& v) {
        cout << "\nIniciando suma recursiva..." << endl;
        cout << "Vector: [";
        for (size_t i = 0; i < v.size(); i++) {
            cout << v[i];
            if (i < v.size() - 1) cout << ", ";
        }
        cout << "]" << endl;
        cout << "Tamanio: " << v.size() << endl;
        cout << "==================================" << endl;
        
        int resultado = sumaRec(v, v.size());
        
        cout << "==================================" << endl;
        cout << "Suma total: " << resultado << endl;
        
        return resultado;
    }
};

int main() {
    ArregloOps operaciones;
    vector<int> numeros;
    int cantidad, numero;
    
    cout << "Ingrese la cantidad de numeros (al menos 5): ";
    
    while (!(cin >> cantidad)||cantidad < 5) {
        cout << "Error de ingreso. Por favor ingrese un numero mayor o igual a 5: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    
    cout << "Ingrese " << cantidad << " numeros:" << endl;
    for (int i = 0; i < cantidad; i++) {
        cout << "Numero " << (i + 1) << ": ";
        cin >> numero;
        numeros.push_back(numero);
    }
    
    operaciones.suma(numeros);
    
    return 0;
}