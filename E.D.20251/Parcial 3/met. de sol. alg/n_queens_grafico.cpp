#include <iostream>
#include <vector>
#include <windows.h>
#include <conio.h>
using namespace std;

// Colores para consola de Windows
#define COLOR_BLANCO 15
#define COLOR_NEGRO 0
#define COLOR_GRIS 8
#define COLOR_AMARILLO 14
#define COLOR_VERDE 10
#define COLOR_ROJO 12
#define COLOR_AZUL 9

class NReinasGrafico {
private:
    int n;
    vector<vector<string>> soluciones;
    int solucionActual;
    HANDLE hConsole; 
    
    void setColor(int color) {
        SetConsoleTextAttribute(hConsole, color);
    }
    
    void gotoxy(int x, int y) {
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(hConsole, coord);
    }
    
    void limpiarPantalla() {
        system("cls");
    }
    
    bool esSeguro(vector<string>& tablero, int fila, int col) {
        // Verificar columna hacia arriba
        for (int i = 0; i < fila; i++) {
            if (tablero[i][col] == 'Q') return false;
        }
        
        // Verificar diagonal superior izquierda
        for (int i = fila - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
            if (tablero[i][j] == 'Q') return false;
        }
        
        // Verificar diagonal superior derecha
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
    
public:
    NReinasGrafico() {
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        solucionActual = 0;
    }
    
    void resolverNReinas(int tamaño) {
        n = tamaño;
        soluciones.clear();
        vector<string> tablero(n, string(n, '.'));
        resolver(tablero, 0);
    }
    
    void dibujarTablero(bool mostrarAtaques = false) {
        limpiarPantalla();
        
        if (soluciones.empty()) {
            cout << "No hay soluciones para mostrar." << endl;
            return;
        }
        
        vector<string>& tablero = soluciones[solucionActual];
        
        // Título
        setColor(COLOR_AMARILLO);
        cout << "\n  ╔═══════════════════════════════════════════╗\n";
        cout << "  ║    PROBLEMA DE LAS " << n << " REINAS           ║\n";
        cout << "  ╚═══════════════════════════════════════════╝\n\n";
        
        // Información
        setColor(COLOR_VERDE);
        cout << "  Solucion: " << (solucionActual + 1) << " / " << soluciones.size() << endl;
        cout << "  Total de soluciones encontradas: " << soluciones.size() << "\n\n";
        
        // Dibujar borde superior
        setColor(COLOR_BLANCO);
        cout << "     ";
        for (int i = 0; i < n; i++) {
            cout << "   " << (char)('A' + i) << "  ";
        }
        cout << endl;
        
        cout << "    ╔";
        for (int i = 0; i < n; i++) {
            cout << "═════";
            if (i < n - 1) cout << "╦";
        }
        cout << "╗" << endl;
        
        // Dibujar tablero
        for (int i = 0; i < n; i++) {
            // Número de fila
            setColor(COLOR_BLANCO);
            cout << "  " << (i + 1) << " ║";
            
            for (int j = 0; j < n; j++) {
                // Determinar color de fondo
                bool esCeldaBlanca = (i + j) % 2 == 0;
                int colorFondo = esCeldaBlanca ? COLOR_GRIS : COLOR_NEGRO;
                
                // Verificar si hay reina
                if (tablero[i][j] == 'Q') {
                    setColor(COLOR_AMARILLO + (colorFondo * 16));
                    cout << "  ♛  ";
                } 
                else if (mostrarAtaques && esAtacado(tablero, i, j)) {
                    setColor(COLOR_ROJO + (colorFondo * 16));
                    cout << "  ●  ";
                }
                else {
                    setColor(COLOR_BLANCO + (colorFondo * 16));
                    cout << "     ";
                }
                
                setColor(COLOR_BLANCO);
                cout << "║";
            }
            cout << " " << (i + 1) << endl;
            
            // Separador entre filas
            if (i < n - 1) {
                cout << "    ╠";
                for (int j = 0; j < n; j++) {
                    cout << "═════";
                    if (j < n - 1) cout << "╬";
                }
                cout << "╣" << endl;
            }
        }
        
        // Borde inferior
        cout << "    ╚";
        for (int i = 0; i < n; i++) {
            cout << "═════";
            if (i < n - 1) cout << "╩";
        }
        cout << "╝" << endl;
        
        cout << "     ";
        for (int i = 0; i < n; i++) {
            cout << "   " << (char)('A' + i) << "  ";
        }
        cout << "\n\n";
        
        // Controles
        setColor(COLOR_AZUL);
        cout << "  ┌───────────────────────────────────────────┐\n";
        cout << "  │  CONTROLES:                               │\n";
        cout << "  │  [←] Anterior  [→] Siguiente  [Q] Salir  │\n";
        cout << "  │  [A] Mostrar ataques  [N] Nuevo tamaño   │\n";
        cout << "  └───────────────────────────────────────────┘\n";
        
        setColor(COLOR_BLANCO);
    }
    
    bool esAtacado(vector<string>& tablero, int fila, int col) {
        // Verificar si la posición es atacada por alguna reina
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (tablero[i][j] == 'Q') {
                    // Misma fila o columna
                    if (i == fila || j == col) return true;
                    // Diagonal
                    if (abs(i - fila) == abs(j - col)) return true;
                }
            }
        }
        return false;
    }
    
    void siguiente() {
        if (!soluciones.empty() && solucionActual < soluciones.size() - 1) {
            solucionActual++;
        }
    }
    
    void anterior() {
        if (solucionActual > 0) {
            solucionActual--;
        }
    }
    
    void ejecutar() {
        int tamaño = 4;
        bool mostrarAtaques = false;
        bool ejecutando = true;
        
        resolverNReinas(tamaño);
        
        while (ejecutando) {
            dibujarTablero(mostrarAtaques);
            
            char tecla = _getch();
            
            switch (tecla) {
                case 75: // Flecha izquierda
                    anterior();
                    break;
                case 77: // Flecha derecha
                    siguiente();
                    break;
                case 'q':
                case 'Q':
                    ejecutando = false;
                    break;
                case 'a':
                case 'A':
                    mostrarAtaques = !mostrarAtaques;
                    break;
                case 'n':
                case 'N':
                    limpiarPantalla();
                    setColor(COLOR_VERDE);
                    cout << "\n  Ingrese nuevo tamaño (4-8): ";
                    setColor(COLOR_BLANCO);
                    cin >> tamaño;
                    if (tamaño >= 4 && tamaño <= 8) {
                        solucionActual = 0;
                        resolverNReinas(tamaño);
                    } else {
                        cout << "  Tamaño inválido. Usando tamaño anterior.\n";
                        Sleep(1500);
                    }
                    break;
            }
        }
        
        limpiarPantalla();
        setColor(COLOR_VERDE);
        cout << "\n  ¡Gracias por usar N-Reinas!\n\n";
        setColor(COLOR_BLANCO);
    }
};

int main() {
    // Configurar consola para Unicode (para mostrar símbolos)
    SetConsoleOutputCP(CP_UTF8);
    
    NReinasGrafico juego;
    juego.ejecutar();
    
    return 0;
}