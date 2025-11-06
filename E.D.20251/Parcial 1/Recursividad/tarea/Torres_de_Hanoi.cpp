#include <iostream>
#include <stdexcept>
#include <string> 
#include <limits>

using namespace std;

class Hanoi{
private:
    int contadorMovimientos;

public:
    Hanoi() : contadorMovimientos(0) {}
    
    void mover(int n, char origen, char destino, char auxiliar, int profundidad = 0, string sangria = ""){
        cout << sangria << "|-----Llamada: mover(" << n << ", '" << origen << "', '" << destino << "', '" << auxiliar << "')-----|" << endl;
        
        // CASO BASE: Cuando solo hay 1 disco
        // Justificación: Un solo disco se puede mover directamente de origen a destino
        // Este es el movimiento más simple y termina esta rama de recursión
        if (n == 1) {
            contadorMovimientos++;
            cout << sangria << "Mover disco 1 de " << origen << " a " << destino << " [Movimiento #" << contadorMovimientos << "]" << endl;
            return;
        } 
        
        // PASO RECURSIVO 1: Mover n-1 discos de origen a auxiliar
        // Estrategia: Usar destino como torre auxiliar temporal
        // Justificación: Para poder acceder al disco más grande (n), debemos primero
        // mover todos los discos más pequeños a otra torre
        cout << sangria << "Paso 1: Mover " << (n-1) << " discos de " << origen << " a " << auxiliar << endl;
        mover(n-1, origen, auxiliar, destino, profundidad + 1, sangria + "  ");
        
        // MOVIMIENTO DEL DISCO MÁS GRANDE: Mover disco n de origen a destino
        // Justificación: Ahora que el disco más grande está libre, lo movemos a su posición final
        contadorMovimientos++;
        cout << sangria << "Mover disco " << n << " de " << origen << " a " << destino << " [Movimiento #" << contadorMovimientos << "]" << endl;
        
        // PASO RECURSIVO 2: Mover n-1 discos de auxiliar a destino
        // Estrategia: Usar origen como nueva torre auxiliar
        // Justificación: Los discos más pequeños deben colocarse sobre el disco más grande
        // que ahora está en la torre destino
        cout << sangria << "Paso 2: Mover " << (n-1) << " discos de " << auxiliar << " a " << destino << endl;
        mover(n-1, auxiliar, destino, origen, profundidad + 1, sangria + "  ");
        
        // RIESGO DE RECURSIÓN INFINITA:
        // Existe si n no se reduce hacia el caso base (n == 1)
        // Control: Garantizado porque n se decrementa en 1 en cada llamada recursiva
        // La secuencia: n → n-1 → n-2 → ... → 1 asegura la terminación
        // Para n > 0, siempre se alcanza el caso base
    }

    void mostrarSecuencia(){
        int n;
        char origen='O', auxiliar='A', destino='D';
        contadorMovimientos = 0; // Reiniciar contador

        cout << "==============================================" << endl;
        cout << "      TORRES DE HANOI - SOLUCION RECURSIVA" << endl;
        cout << "==============================================" << endl;

        cout << "Ingrese el numero de discos: ";
        while(!(cin >> n) || n <= 0 ){
            cout << "Entrada Invalida. Ingrese un numero entero positivo: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
        }
        
        cout << "\n========== SECUENCIA DE MOVIMIENTOS ==========" << endl;
        cout << "O = Origen, A = Auxiliar, D = Destino" << endl;
        cout << "==============================================" << endl;
        
        mover(n, origen, destino, auxiliar);
        
        cout << "==============================================" << endl;
        cout << "TOTAL DE MOVIMIENTOS: " << contadorMovimientos << endl;
        cout << "MOVIMIENTOS TEORICOS: " << ((1 << n) - 1) << " (2^" << n << " - 1)" << endl;
        cout << "==============================================" << endl;
    }
};

int main(){
    Hanoi hanoi;
    hanoi.mostrarSecuencia();
    return 0;
}