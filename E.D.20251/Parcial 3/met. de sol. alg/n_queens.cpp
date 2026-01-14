#include <iostream>
#include <vector>
#include <string>
using namespace std;

class NReinasASCII {
private:
    int n;
    vector<vector<string>> soluciones;
    
    bool esSeguro(vector<string>& tablero, int fila, int col) {
        for (int i = 0; i < fila; i++) {
            if (tablero[i][col] == 'Q') return false;
        }
        
        for (int i = fila - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
            if (tablero[i][j] == 'Q') return false;
        }
        
        for (int i = fila - 1, j = col + 1; i >= 0 && j < n; i--, j++) {
            if (tablero[i][j] == 'Q') return false;
        }
        
        return true;
    }
    
    void resolver(vector<string>& tablero, int fila) {
        if (fila == n) {
            soluciones.push_back(tablero);
            return;
        }
        
        for (int col = 0; col < n; col++) {
            if (esSeguro(tablero, fila, col)) {
                tablero[fila][col] = 'Q';
                resolver(tablero, fila + 1);
                tablero[fila][col] = '.';
            }
        }
    }
    
    void dibujarLineaHorizontal() {
        cout << "    +";
        for (int i = 0; i < n; i++) {
            cout << "-----+";
        }
        cout << endl;
    }
    
    bool esAtacado(vector<string>& tablero, int fila, int col) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (tablero[i][j] == 'Q') {
                    if (i == fila || j == col) return true;
                    if (abs(i - fila) == abs(j - col)) return true;
                }
            }
        }
        return false;
    }
    
public:
    void resolverNReinas(int tamaño) {
        n = tamaño;
        soluciones.clear();
        vector<string> tablero(n, string(n, '.'));
        resolver(tablero, 0);
    }
    
    void mostrarSolucion(int numSolucion, bool mostrarAtaques = false) {
        if (numSolucion < 0 || numSolucion >= soluciones.size()) {
            cout << "Solución no válida.\n";
            return;
        }
        
        vector<string>& tablero = soluciones[numSolucion];
        
        cout << "\n";
        cout << "    ||====================================||\n";
        cout << "    ||  PROBLEMA DE LAS " << n << " REINAS        ║\n";
        cout << "    ||====================================||\n\n";
        
        cout << "    Solución " << (numSolucion + 1) << " de " << soluciones.size() << "\n\n";
        
        // Letras de columnas
        cout << "      ";
        for (int i = 0; i < n; i++) {
            cout << "  " << (char)('A' + i) << "   ";
        }
        cout << "\n";
        
        dibujarLineaHorizontal();
        
        for (int i = 0; i < n; i++) {
            cout << "  " << (i + 1) << " |";
            
            for (int j = 0; j < n; j++) {
                if (tablero[i][j] == 'Q') {
                    cout << "  Q  |";
                } 
                else if (mostrarAtaques && esAtacado(tablero, i, j)) {
                    cout << "  x  |";
                }
                else {
                    // Patrón de ajedrez
                    if ((i + j) % 2 == 0) {
                        cout << " ... |";
                    } else {
                        cout << "     |";
                    }
                }
            }
            
            cout << " " << (i + 1) << "\n";
            dibujarLineaHorizontal();
        }
        
        // Letras de columnas (abajo)
        cout << "      ";
        for (int i = 0; i < n; i++) {
            cout << "  " << (char)('A' + i) << "   ";
        }
        cout << "\n\n";
        
        if (mostrarAtaques) {
            cout << "    Leyenda: Q = Reina, X = Casilla atacada\n";
        } else {
            cout << "    Leyenda: Q = Reina\n";
        }
    }
    
    void mostrarTodasLasSoluciones() {
        cout << "\n||===============================================||\n";
        cout << "||  TODAS LAS SOLUCIONES DEL PROBLEMA " << n << "-REINAS ||\n";
        cout << "||==============================================||\n";
        
        for (int s = 0; s < soluciones.size(); s++) {
            mostrarSolucion(s);
            cout << "\n";
            
            if (s < soluciones.size() - 1) {
                cout << "Presione ENTER para ver la siguiente solucion...";
                cin.ignore();
                cin.get();
                
                // Limpiar pantalla (multiplataforma)
                #ifdef _WIN32
                    system("cls");
                #else
                    system("clear");
                #endif
            }
        }
    }
    
    void mostrarEstadisticas() {
        cout << "\n||=================================||\n";
        cout << "||       ESTADISTICAS                ||\n";
        cout << "||==================================||\n\n";
        cout << "  Tamanio del tablero: " << n << "x" << n << "\n";
        cout << "  Total de soluciones: " << soluciones.size() << "\n";
        cout << "  Reinas colocadas: " << n << "\n\n";
    }
    
    void menuInteractivo() {
        int opcion;
        bool continuar = true;
        
        while (continuar) {
            cout << "\n||==================================||\n";
            cout << "||     MENU N-REINAS                  ||\n";
            cout << "||====================================||\n";
            cout << "||  1. Resolver nuevo problema        ||\n";
            cout << "||  2. Ver solucion especifica        ||\n";
            cout << "||  3. Ver todas las soluciones       ||\n";
            cout << "||  4. Mostrar estadisticas           ||\n";
            cout << "||  5. Salir                          ||\n";
            cout << "||====================================||\n";
            cout << "\nSeleccione una opcion: ";
            cin >> opcion;
            
            switch (opcion) {
                case 1: {
                    int tam;
                    cout << "\nIngrese el tamanio del tablero (4-8): ";
                    cin >> tam;
                    if (tam >= 4 && tam <= 8) {
                        resolverNReinas(tam);
                        cout << "\n¡Problema resuelto! Se encontraron " 
                             << soluciones.size() << " soluciones.\n";
                    } else {
                        cout << "Tamanio invalido.\n";
                    }
                    break;
                }
                case 2: {
                    if (soluciones.empty()) {
                        cout << "\nPrimero debe resolver un problema.\n";
                        break;
                    }
                    int numSol;
                    char mostrarAtaq;
                    cout << "\nNumero de solucion (1-" << soluciones.size() << "): ";
                    cin >> numSol;
                    cout << "¿Mostrar ataques? (s/n): ";
                    cin >> mostrarAtaq;
                    mostrarSolucion(numSol - 1, mostrarAtaq == 's' || mostrarAtaq == 'S');
                    break;
                }
                case 3: {
                    if (soluciones.empty()) {
                        cout << "\nPrimero debe resolver un problema.\n";
                        break;
                    }
                    mostrarTodasLasSoluciones();
                    break;
                }
                case 4: {
                    if (soluciones.empty()) {
                        cout << "\nPrimero debe resolver un problema.\n";
                        break;
                    }
                    mostrarEstadisticas();
                    break;
                }
                case 5:
                    continuar = false;
                    cout << "\n¡Hasta luego!\n\n";
                    break;
                default:
                    cout << "\nOpcion invalida.\n";
            }
        }
    }
};

int main() {
    NReinasASCII nreinas;
    
    cout << "||========================================||\n";
    cout << "||  BIENVENIDO AL PROBLEMA DE N-REINAS    ||\n";
    cout << "||========================================||\n";
    
    nreinas.menuInteractivo();
    
    return 0;
}