/*Ejercicio 6. Plantilla Generica Caja<T>
Miguel Caiza*/
#include <iostream>
#include <string>

template <typename T>
 class Box {
    private: 
        T value;
    public:
        void saveValue(const T& newValue) {
            value = newValue;
        ;
        }

        T getValue() const {
            return value;
        }

        void showValue() const {  
            std::cout << value << std::endl;
        }
        
};

int main() {
    Box<int> intBox;
    intBox.saveValue(42);
    std::cout << "Valor entero: ";
    intBox.showValue();

    Box<std::string> strBox;
    strBox.saveValue("Hola, Mundo!");
    std::cout << "Valor de cadena: ";
    strBox.showValue();

    Box<double> doubleBox;
    doubleBox.saveValue(3.14159);
    std::cout << "Valor doble: ";
    doubleBox.showValue();

    return 0;
}