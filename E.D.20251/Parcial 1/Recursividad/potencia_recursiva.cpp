#include <iostream> 

class potenciaRecursiva{
    public:
    int calcularPotencia(int base, int exponente){
        if ( exponente == 0) {
            return 0;
        } else {
            return base * calcularPotencia(base, exponente - 1);
        }
    }
};

int main(){
    int base, exponente;
    potenciaRecursiva potencia;
    std::cout << "ingrese la base: ";
    std::cin >> base;
    std::cout << "ingrese el exponente: ";
    std::cin >> exponente;

    
}