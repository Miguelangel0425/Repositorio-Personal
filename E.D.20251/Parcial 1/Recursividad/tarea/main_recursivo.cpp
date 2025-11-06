#include <iostream>
#include <stdexcept>

using namespace std;

int main(){
    static int contador = 0;
    contador ++;
    cout << "Llamada recursiva Nro. : " << contador << endl;
    
    // CASO BASE: Cuando el contador alcanza 10
    // Justificación: Establecemos un límite explícito para evitar recursión infinita
    // Sin este límite, el programa continuaría hasta desbordar la pila
    if (contador < 10) {
        cout << "Realizando siguiente llamada recursiva......." << endl;
        
        // PASO RECURSIVO: Llamada recursiva a main()
        // CARACTERÍSTICA INUSUAL: En C++, llamar a main() directamente es
        // comportamiento indefinido según el estándar, aunque algunos compiladores lo permiten
        main();
    } else {
        // TERMINACIÓN: Se alcanza el caso base
        cout << "¡Límite alcanzado! La recursión ha terminado." << endl;
        cout << "Se realizaron " << contador << " llamadas en total." << endl;
    }
    return 0;
    
    // RIESGO DE RECURSIÓN INFINITA:
    // Existe si no se establece un límite adecuado al contador
    // Control: El caso base (contador < 10) garantiza terminación
    // Sin embargo, el verdadero riesgo es el DESBORDAMIENTO DE PILA:
    // Cada llamada a main() consume espacio en el stack, y eventualmente
    // se agotaría la memoria incluso con el límite de 10, aunque más lentamente
}