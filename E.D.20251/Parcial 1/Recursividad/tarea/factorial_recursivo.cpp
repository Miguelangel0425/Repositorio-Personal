#include <iostream>
#include <stdexcept>
#include <limits>
#include <string>

typedef std::string sangria;

using namespace std;

class Matematica{
    public: 
    int calculo_factorial(int n, int nivel ){
        sangria sangria(nivel * 3, ' ');
        cout << sangria << "-> Llamada: Factorial ("<< n << ")" << endl;
        
        // CASO BASE: Cuando n <= 0, retornamos 1
        // Justificación: Por definición matemática, el factorial de 0 es 1
        // Este es el punto de terminación de la recursión
        if (n <= 0){ 
            int resultado = 1;
            cout << sangria << "<- Retorno(Base): " << resultado << endl;
            return resultado;
        }
        else{ 
            // PASO RECURSIVO: Llamada a factorial(n-1)
            // Justificación: Por definición matemática, n! = n × (n-1)!
            // Esta es la esencia del enfoque recursivo - dividir el problema
            // en subproblemas más pequeños del mismo tipo
            int resultado_parcial = calculo_factorial(n - 1, nivel + 1);
            int resultado = n * resultado_parcial;
            cout << sangria << "Calculo: " << n << "*" << resultado_parcial << endl;
            cout << sangria << "<- Retorno: " << resultado << endl;
            return resultado;
        }
        
        // RIESGO DE RECURSIÓN INFINITA: 
        // Existe si no se garantiza que n disminuya en cada llamada recursiva
        // En este caso, el riesgo está controlado porque n se decrementa en 1
        // en cada llamada, eventualmente llegando al caso base (n <= 0)
    }

    void agregarNumero(){
        int numero;
        cout << "Ingrese un numero entero positivo: ";
        while(!(cin >> numero) || numero < 0 || numero > 20){
            cout << "Entrada invalida. Ingrese un numero entero positivo (0-20): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        factorial(numero);
    }

    int factorial(int n) {
        if (n < 0)  {
            std::cerr << "Error: El numero debe ser un entero positivo.\n" << endl;
            return -1;
        } 
        cout << "Calculando el factorial de " << n << "..." << endl;
        int resultado = calculo_factorial(n, 0);
        cout << "----------------------------------------------------------------" << endl;
        return resultado;
    }
};

int main(){
    Matematica calculo_fact;
    calculo_fact.agregarNumero();
    return 0;   
}