#include <iostream>
#include <vector>
#include <limits>
#include <stdexcept>

using namespace std;

class CadenaOPS{
    private:
    void imprimirInversa(const string& texto, int indice){
        // CASO BASE: Cuando el índice es menor que 0
        // Justificación: Hemos procesado todos los caracteres de la cadena
        // Este es el punto de terminación que evita la recursión infinita
        if (indice < 0) return;
        
        cout << texto[indice];
        
        // PASO RECURSIVO: Llamada recursiva con índice decrementado
        // Estrategia: Imprimir desde el final hacia el principio
        // Justificación: Avanzamos hacia el inicio de la cadena para luego
        // imprimir en orden inverso durante el retorno
        imprimirInversa(texto, indice - 1);
        
        // RIESGO DE RECURSIÓN INFINITA:
        // Existe si el índice no se reduce hacia el caso base (indice < 0)
        // Control: Garantizado porque el índice se decrementa en 1 en cada llamada
        // La secuencia: n → n-1 → n-2 → ... → -1 asegura la terminación
    }
    
    void imprimirInversaLlamada(const string& texto, int indice, int profundidad = 0){
        string sangria(profundidad * 2, ' ');
        cout << sangria << "Llamada: imprimirInversa(texto, " << indice << ")" << endl;
        
        // CASO BASE: cuando llegamos al inicio de la cadena (índice < 0)
        // Justificación: No hay más caracteres que procesar
        // Importante: Este caso base detiene las llamadas recursivas
        if (indice < 0) {
            cout << sangria << "Caso base alcanzado (indice < 0)" << endl;
            cout << sangria << "Iniciando retorno de llamadas..." << endl;
            return;
        }
        
        // Mostrar el carácter actual que se procesará al retornar
        cout << sangria << "Caracter en posicion " << indice << ": '" << texto[indice] << "'" << endl;
        cout << sangria << "Llamando a imprimirInversaRec(texto, " << indice-1 << ")..." << endl;
        
        // PASO RECURSIVO: Llamada recursiva con índice reducido
        // Estrategia: Primero llegamos al caso base, luego imprimimos al retornar
        // Justificación: Esta es una recursión de "ida y vuelta" donde el trabajo
        // real (imprimir) se hace durante el retorno de las llamadas
        imprimirInversaLlamada(texto, indice - 1, profundidad + 1);
        
        // TRABAJO DURANTE EL RETORNO: Imprimir el carácter actual
        // Característica clave: La impresión ocurre después de la llamada recursiva
        // Esto crea el orden inverso naturalmente
        cout << sangria << "Retornando - Imprimiendo: '" << texto[indice] << "'" << endl;
    }

    public:

    void mostrarCdenaInv(const string& texto){
        cout << "\n=== INICIANDO INVERSION RECURSIVA ===" << endl;
        cout << "Texto original: \"" << texto << "\"" << endl;
        cout << "Longitud: " << texto.length() << endl;
        cout << "=====================================" << endl;
        
        if (texto.empty()) {
            cout << "La cadena esta vacia." << endl;
            return;
        }
        cout << "Proceso recursivo:" << endl;
        imprimirInversaLlamada(texto, texto.length() - 1);
        
        cout << "=====================================" << endl;
        cout << "Texto invertido: ";
        // Mostrar el resultado final
        imprimirInversa(texto, texto.length() - 1);
        cout << endl;
    }
};

int main(){
    CadenaOPS cadenaOps;
    string texto;
    
    cout << "Ingrese una palabra o frase corta: ";
    getline(cin, texto);
    
    cadenaOps.mostrarCdenaInv(texto);
    
    return 0;
}