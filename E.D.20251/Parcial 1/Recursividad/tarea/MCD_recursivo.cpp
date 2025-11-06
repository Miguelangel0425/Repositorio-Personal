#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>

using namespace std;
typedef std::string sangria;

class Matematica{
    public:
    int mcd(int a, int b, int profundidad = 0, sangria sangria = ""){
        if (a < 0 || b < 0){
            throw invalid_argument("Los numeros deben ser positivos");
        }
        
        // Encabezado de la llamada actual
        cout << sangria << "|- MCD(" << a << ", " << b << ")";
        if (profundidad > 0) {
            cout << " [Profundidad: " << profundidad << "]";
        }
        cout << endl;
        
        // CASO BASE: Cuando b = 0, el MCD es a
        // Justificación: Según el algoritmo de Euclides, cuando el residuo es 0,
        // el divisor actual (a) es el máximo común divisor
        if (b == 0) {
            cout << sangria << "|  Caso base: b = 0" << endl;
            cout << sangria << "|  Resultado: " << a << endl;
            cout << sangria << "|- return " << a << endl;
            return a;
        }
        
        // PASO RECURSIVO: Aplicación del algoritmo de Euclides
        // Fórmula: mcd(a, b) = mcd(b, a mod b)
        // Justificación: Esta es la esencia del algoritmo de Euclides,
        // que reduce progresivamente el problema hasta llegar al caso base
        cout << sangria << "|  Algoritmo de Euclides:" << endl;
        cout << sangria << "|  " << a << " % " << b << " = " << (a % b) << endl;
        cout << sangria << "|  mcd(" << a << ", " << b << ") = mcd(" << b << ", " << (a % b) << ")" << endl;
        
        // Llamada recursiva con los parámetros reducidos
        string nueva_sangria = sangria + "|  ";
        int resultado = mcd(b, a % b, profundidad + 1, nueva_sangria);
        
        // Retorno del resultado obtenido de la llamada recursiva
        cout << sangria << "|  Resultado final: " << resultado << endl;
        cout << sangria << "|- return " << resultado << endl;
        
        return resultado;
        
        // RIESGO DE RECURSIÓN INFINITA:
        // Existe si la secuencia de residuos nunca llega a cero
        // Control: El algoritmo de Euclides garantiza convergencia porque:
        // 1. a % b < b (el residuo siempre es menor que el divisor)
        // 2. Los residuos forman una secuencia estrictamente decreciente
        // 3. Eventualmente se alcanza residuo 0 (caso base)
        // Para números positivos, la recursión siempre termina
    }

    void mostrarMCD(){
        int a, b;
        
        cout << "==============================================" << endl;
        cout << "   CALCULO DE MCD (ALGORITMO DE EUCLIDES)" << endl;
        cout << "==============================================" << endl;

        cout << "Ingrese el primer numero entero positivo: ";
        while (!(cin >> a) || a <= 0) {
            cout << "Entrada invalida. Ingrese un numero positivo: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Ingrese el segundo numero entero positivo: ";
        while (!(cin >> b) || b <= 0) {
            cout << "Entrada invalida. Ingrese un numero positivo: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "\n" << string(50, '=') << endl;
        cout << "PROCESO RECURSIVO DEL ALGORITMO:" << endl;
        cout << string(50, '=') << endl;
        
        int resultado = mcd(a, b);
        
        cout << "\n" << string(50, '=') << endl;
        cout << "RESULTADO FINAL: MCD(" << a << ", " << b << ") = " << resultado << endl;
        cout << string(50, '=') << endl;
    }
};

int main(){
    Matematica mat;
    mat.mostrarMCD();
    return 0;
}