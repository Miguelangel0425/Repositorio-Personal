#include <iostream>
using namespace std;

class Factorial {
    public:
    int calculoFactorial(int n){
        if ( n == 0  || n == 1){
            return 1;
        }  else {
            return calculoFactorial(n - 1);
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