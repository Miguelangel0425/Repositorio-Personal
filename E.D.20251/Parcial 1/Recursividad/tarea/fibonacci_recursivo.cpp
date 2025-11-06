#include <iostream>
#include <stdexcept>
#include <string>
#include <limits>

using namespace std;
typedef std::string sangria;

class Serie{
    public:

    int fibonacci(int n){
        // CASO BASE: 
        // F(0) = 0 y F(1) = 1 por definición matemática
        // Estos son los puntos de terminación de la recursión
        if (n == 0) return 0;
        if (n == 1) return 1;
        
        // PASO RECURSIVO:
        // F(n) = F(n-1) + F(n-2) - sigue la definición matemática de Fibonacci
        // Justificación: Cada término es la suma de los dos anteriores
        else return fibonacci(n - 1) + fibonacci(n - 2);
        
        // RIESGO DE RECURSIÓN INFINITA:
        // Existe si n no se reduce hacia los casos base
        // Control: n se decrementa en 1 y 2 en cada llamada, garantizando que 
        // eventualmente llegue a 0 o 1. Sin embargo, para n negativo habría recursión infinita.
    }

    void mostrarSerie(){
        int numero;
        cout << "Ingrese un numero entero positivo: ";
        while(!(cin >> numero) || numero < 0) {
            cout << "Entrada invalida. Ingrese un numero positivo: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }

        //Mostrar la serie completa 
        cout << "\n|========Serie de Fibonacci========|" << endl;
        for (int i = 0; i < numero; i++){
            cout << "F(" << i << ") = " << fibonacci(i) << endl;
        }

        // Mostrar la serie con arbol de llamadas 
        cout << "\n|========= Arbol de Llamadas Recursivas =========|" << endl; 
        for (int i = 0; i < numero; i++){
            cout << "\n--- Calculando F(" << i <<") ---" << endl;
            fibonacciLlamadas(i);
            cout << "--- Fin F(" << i <<") ---" << endl;
        }
    }

    int fibonacciLlamadas(int serie, string sangria = ""){
        cout << sangria << "Llamada: F(" << serie << ")" << endl;
        
        // CASO BASE: F(0) = 0, F(1) = 1
        // Puntos de terminación que evitan recursión infinita
        if(serie == 0){
            cout << sangria << "Retorno: 0" << endl;
            return 0;
        } else if (serie == 1){
            cout << sangria << "Retorno: 1" << endl;
            return 1;
        } else {
            // PASO RECURSIVO: F(n) = F(n-1) + F(n-2)
            // Se realizan dos llamadas recursivas para calcular los términos anteriores
            string nueva_sangria = sangria + "|   ";
            cout << sangria << "Calculando: F(" << serie << ") = F(" << serie-1 << ") + F(" << serie-2 << ")" << endl;
            
            int fib1 = fibonacciLlamadas(serie-1, nueva_sangria);
            int fib2 = fibonacciLlamadas(serie-2, nueva_sangria);
            int resultado = fib1 + fib2;
            
            cout << sangria << "Resultado: F(" << serie << ") = " << fib1 << " + " << fib2 << " = " << resultado << endl;
            return resultado;
        }
        
        // RIESGO DE RECURSIÓN INFINITA:
        // Controlado por los casos base, pero la validación de entrada es crucial
        // Para valores negativos entraría en recursión infinita
    }
};

int main(){
    Serie serie;
    serie.mostrarSerie();
    return 0;
}