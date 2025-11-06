#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
using namespace std;
typedef std::string sangria;

class RecursividadDemo{
    public:
    int factorialTrazado(int n, int nivel){
        sangria sangria(nivel*3,' ');
        cout << sangria << "-> llamada Factorial(" << n << ")" << endl;
        
        // CASO BASE: Cuando n == 0
        // Justificación: Por definición matemática, 0! = 1
        // Este es el punto de terminación que evita la recursión infinita
        if (n == 0){
            int resultado = 1;
            cout << sangria << "<-Retorno: "<< resultado << endl;
            return resultado;
        } else { 
            // CASO RECURSIVO: n * factorial(n-1)
            // Justificación: Sigue la definición matemática del factorial
            // n! = n × (n-1)! para n > 0
            cout << sangria << n << " * " << "Factorial(" << n - 1 << ")" << endl;
            
            // PASO RECURSIVO: Llamada a factorial(n-1)
            // El problema se reduce a un subproblema más pequeño del mismo tipo
            int resultado_parcial = factorialTrazado(n - 1, nivel + 1);
            
            // Cálculo del resultado combinando el valor actual con el resultado parcial
            int resultado = n * resultado_parcial;
            cout << sangria << "Calculo : " << n << "*" << resultado_parcial << endl;
            cout << sangria << "<- Retorno: " << resultado << endl;
            return resultado;
        }
        
        // RIESGO DE RECURSIÓN INFINITA:
        // Existe si n no se reduce hacia el caso base (n == 0)
        // Control: Garantizado porque n se decrementa en 1 en cada llamada recursiva
        // La secuencia n → n-1 → n-2 → ... → 0 asegura la terminación
        // Para n >= 0, siempre se alcanza el caso base
    }

    void mostrarFactorial(){
        int n, nivel = 0;
        cout << "Ingrese el numero: ";
        while(!(cin >> n) || n < 0){
            cout << "Entrada invalida. Ingrese un numero entero positivo (0-20): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "========== CALCULO DE FACTORIAL TRAZADO ==========" << endl;
        factorialTrazado(n, nivel);
    }

};

int main(){
    RecursividadDemo factorial;
    factorial.mostrarFactorial();
}