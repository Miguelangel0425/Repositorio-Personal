#include <iostream>
using namespace std;

class Factorial {
    public:
    int calculoFactorial(int n, int resultado = 1){
        if ( n == 0 ){
            return resultado;
        }  else {
            return calculoFactorial(n - 1, n * resultado);
        }
    };
};

int main(){
    Factorial factorial;
    int numero;

    cout << "ingrese un numero para calcular su factorial: ";
    cin >> numero;
    cout << "Factorial de " << numero << ":" << factorial.calculoFactorial(numero) << endl;
}