#include <iostream>
#include <stdio.h>

class sumaRecursiva
{
public:
    int sumaNautral(int n){
        if (n == 1)
        {
            return 1;
        }
        else
        {
            return n + sumaNautral(n - 1);
        }
    };
};

int main(){
    sumaRecursiva suma;
    int n = 5;
    int resultado = suma.sumaNautral(n);
    std::cout << "la suma de los primeros " << n << "numeros naturales es: " << resultado;
    
    return 0;
}