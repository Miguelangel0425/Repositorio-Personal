#include <iostream>
#include <vector>
#include <string>

using namespace std;
typedef vector<vector<int>> Lab;
typedef vector<vector<bool>> Visita;
typedef vector<pair<int, int>> Camino;
class Laberinto {
private:
    Lab laberinto;
    Visita visitado;
    Camino camino;
    int filas, columnas;
    
    // Direcciones: arriba, derecha, abajo, izquierda
    Camino direcciones = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

public:
    // Constructor que recibe el laberinto
    Laberinto(Lab lab) : laberinto(lab) {
        filas = laberinto.size();
        columnas = laberinto[0].size();
        visitado = vector<vector<bool>>(filas, vector<bool>(columnas, false));
    }
    
    // Método recursivo principal
    bool resolver(int x, int y, int profundidad = 0) {
        string sangria(profundidad * 2, ' ');
        
        cout << sangria << " Explorando posicion (" << x << ", " << y << ")" << endl;
        
        // Caso base 1: fuera de los límites
        if (x < 0 || x >= filas || y < 0 || y >= columnas) {
            cout << sangria << "X Fuera de limites" << endl;
            return false;
        }
        
        // Caso base 2: es una pared o ya visitado
        if (laberinto[x][y] == 0 || visitado[x][y]) {
            cout << sangria << "X Pared o ya visitado" << endl;
            return false;
        }
        
        // Marcar como visitado
        visitado[x][y] = true;
        camino.push_back({x, y});
        
        // Caso base 3: encontramos la salida
        if (laberinto[x][y] == 2) {
            cout << sangria << "SALIDA ENCONTRADA en (" << x << ", " << y << ")!!!!!" << endl;
            return true;
        }
        
        cout << sangria << "+ Celda valida - Marcando como visitada" << endl;
        
        // Explorar en las 4 direcciones
        for (int i = 0; i < direcciones.size(); i++) {
            int nuevoX = x + direcciones[i].first;
            int nuevoY = y + direcciones[i].second;
            
            string dirNombre;
            switch(i) {
                case 0: dirNombre = "ARRIBA"; break;
                case 1: dirNombre = "DERECHA"; break;
                case 2: dirNombre = "ABAJO"; break;
                case 3: dirNombre = "IZQUIERDA"; break;
            }
            
            cout << sangria << "-> Intentando direccion: " << dirNombre << " (" << nuevoX << ", " << nuevoY << ")" << endl;
            
            if (resolver(nuevoX, nuevoY, profundidad + 1)) {
                return true;
            }
            
            cout << sangria << "**  Retrocediendo desde direccion: " << dirNombre << endl;
        }
        
        // Backtracking: desmarcar y retroceder
        cout << sangria << " BACKTRACKING - Eliminando (" << x << ", " << y << ") del camino" << endl;
        camino.pop_back();
        return false;
    }
    
    // Método para mostrar el laberinto
    void mostrarLaberinto() {
        cout << "\n=== LABERINTO ===" << endl;
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                if (laberinto[i][j] == 0) {
                    cout << " || "; // Pared
                } else if (laberinto[i][j] == 1) {
                    cout << "   "; // Camino libre
                } else {
                    cout << " S "; // Salida
                }
            }
            cout << endl;
        }
    }
    
    // Método para mostrar el camino encontrado
    void mostrarCamino() {
        if (camino.empty()) {
            cout << "X No se encontro camino hacia la salida" << endl;
            return;
        }
        
        cout << "\n=== CAMINO ENCONTRADO ===" << endl;
        cout << "Coordenadas del camino (" << camino.size() << " pasos):" << endl;
        
        // Crear una copia del laberinto para mostrar el camino
        vector<vector<string>> visualizacion(filas, vector<string>(columnas, "   "));
        
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                if (laberinto[i][j] == 0) {
                    visualizacion[i][j] = "|| ";
                } else if (laberinto[i][j] == 2) {
                    visualizacion[i][j] = " M ";
                }
            }
        }
        
        // Marcar el camino
        for (int i = 0; i < camino.size(); i++) {
            int x = camino[i].first;
            int y = camino[i].second;
            
            if (laberinto[x][y] != 2) { // No sobreescribir la salida
                if (i == 0) {
                    visualizacion[x][y] = "I "; // Inicio
                } else if (i == camino.size() - 1) {
                    visualizacion[x][y] = "S "; // Final (salida)
                } else {
                    visualizacion[x][y] = " *  "; // Camino intermedio
                }
            }
            
            cout << "Paso " << i + 1 << ": (" << x << ", " << y << ")" << endl;
        }
        
        cout << "\nVisualizacion del camino:" << endl;
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < columnas; j++) {
                cout << visualizacion[i][j];
            }
            cout << endl;
        }
    }
    
    // Método público para iniciar la resolución
    void resolverDesde(int inicioX, int inicioY) {
        cout << "=== INICIANDO RESOLUCION DEL LABERINTO ===" << endl;
        mostrarLaberinto();
        cout << "\nPosicion inicial: (" << inicioX << ", " << inicioY << ")" << endl;
        cout << "===========================================" << endl;
        
        bool exito = resolver(inicioX, inicioY);
        
        cout << "\n===========================================" << endl;
        if (exito) {
            cout << ":D ¡LABERINTO RESUELTO!" << endl;
        } else {
            cout << "X NO HAY SALIDA POSIBLE" << endl;
        }
        
        mostrarCamino();
    }
};

int main() {
    // Laberinto pequeño (6x6) con salida
    Lab laberinto = {
    {1, 1, 0, 1, 1},
    {0, 1, 1, 1, 0},
    {1, 1, 0, 1, 0},
    {1, 0, 0, 1, 1},
    {1, 1, 1, 0, 2}
};
    
    Laberinto lab(laberinto);
    lab.resolverDesde(0, 0); // Comenzar en la posición (0,0)
    
    return 0;
}