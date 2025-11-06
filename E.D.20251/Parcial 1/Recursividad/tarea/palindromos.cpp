#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>

using namespace std;

class CadenaOps {
private:
    // Método recursivo privado
    bool esPalindromoRec(const string& texto, int inicio, int fin, int profundidad = 0) {
        string sangria(profundidad * 2, ' ');
        
        cout << sangria << "Llamada: esPalindromoRec(texto, " << inicio << ", " << fin << ")" << endl;
        cout << sangria << "Comparando: '" << texto[inicio] << "' vs '" << texto[fin] << "'" << endl;
        
        // CASO BASE 1: Los índices se cruzaron (inicio >= fin)
        // Justificación: Hemos comparado todos los pares de caracteres
        // Si llegamos aquí, todos los caracteres coincidieron - ES palíndromo
        if (inicio >= fin) {
            cout << sangria << "Caso base: inicio >= fin" << endl;
            cout << sangria << "Los indices se cruzaron - ES palindromo" << endl;
            return true;
        }
        
        // CASO BASE 2: Caracteres diferentes encontrados
        // Justificación: Si algún par de caracteres no coincide, no es palíndromo
        // Este caso base termina la recursión inmediatamente con resultado false
        if (texto[inicio] != texto[fin]) {
            cout << sangria << " Caso base: '" << texto[inicio] << "' != '" << texto[fin] << "'" << endl;
            cout << sangria << " Caracteres diferentes - NO es palindromo" << endl;
            return false;
        }
        
        // PASO RECURSIVO: Los caracteres actuales coinciden, avanzar hacia el centro
        // Estrategia: Comparar el siguiente par de caracteres (inicio+1, fin-1)
        // Justificación: Dividimos el problema en un subproblema más pequeño
        // del mismo tipo - verificar si el substring interno es palíndromo
        cout << sangria << "'" << texto[inicio] << "' == '" << texto[fin] << "'" << endl;
        cout << sangria << "Llamando recursivamente: esPalindromo(texto, " << inicio+1 << ", " << fin-1 << ")..." << endl;
        
        bool resultado = esPalindromoRec(texto, inicio + 1, fin - 1, profundidad + 1);
        
        cout << sangria << " Retornando resultado: " << (resultado ? "true" : "false") << endl;
        return resultado;
        
        // RIESGO DE RECURSIÓN INFINITA:
        // Existe si los índices no convergen hacia el centro
        // Control: Garantizado porque inicio aumenta y fin disminuye en cada llamada
        // La distancia entre índices se reduce: (fin-inicio) → (fin-inicio)-2 → ... → 0
        // Eventualmente se alcanza inicio >= fin
    }
    
    // Método para limpiar texto (opcional)
    string limpiarTexto(const string& texto) {
        string resultado;
        for (char c : texto) {
            if (!isspace(c)) {
                resultado += tolower(c);
            }
        }
        return resultado;
    }

public:
    
    bool esPalindromo(const string& texto, bool ignorarEspaciosYMayusculas = false) {
        cout << "\n=== VERIFICACION DE PALINDROMO ===" << endl;
        cout << "Texto original: \"" << texto << "\"" << endl;
        
        string textoProcesado = texto;
        if (ignorarEspaciosYMayusculas) {
            textoProcesado = limpiarTexto(texto);
            cout << "Texto procesado: \"" << textoProcesado << "\"" << endl;
        }
        
        cout << "Longitud: " << textoProcesado.length() << endl;
        
        if (textoProcesado.empty()) {
            cout << "La cadena esta vacia." << endl;
            return true;
        }
        
        if (textoProcesado.length() == 1) {
            cout << "Solo un caracter - ES palindromo" << endl;
            return true;
        }
        
        cout << "=====================================" << endl;
        cout << "Proceso recursivo:" << endl;
        
        bool resultado = esPalindromoRec(textoProcesado, 0, textoProcesado.length() - 1);
        
        cout << "=====================================" << endl;
        cout << "Resultado final: " << (resultado ? "ES palindromo " : "NO es palindromo ") << endl;
        
        return resultado;
    }
};

int main() {
    CadenaOps cadenaOps;
    string texto;
    char opcion;
    
    cout << "Ingrese una palabra o frase: ";
    getline(cin, texto);
    
    cout << "Ignorar espacios y mayusculas? (s/n): ";
    cin >> opcion;
    
    bool ignorar = (opcion == 's' || opcion == 'S');
    
    cadenaOps.esPalindromo(texto, ignorar);
    
    return 0;
}