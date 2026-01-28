#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Estructura para almacenar información de cada elemento
struct Elemento {
    int id;
    int costo;
    int beneficio;
};

// Clase para resolver el problema de la mochila usando programación dinámica
class Mochila {
private:
    vector<Elemento> elementos;
    int capacidad;
    vector<vector<int>> dp;

public:
    Mochila(int cap) : capacidad(cap) {}

    void agregarElemento(int id, int costo, int beneficio) {
        elementos.push_back({id, costo, beneficio});
    }

    int resolver() {
        int n = elementos.size();
        dp.assign(n + 1, vector<int>(capacidad + 1, 0));

        for (int i = 1; i <= n; i++) {
            for (int w = 0; w <= capacidad; w++) {
                dp[i][w] = dp[i - 1][w];
                if (elementos[i - 1].costo <= w) {
                    dp[i][w] = max(
                        dp[i][w],
                        elementos[i - 1].beneficio +
                        dp[i - 1][w - elementos[i - 1].costo]
                    );
                }
            }
        }
        return dp[n][capacidad];
    }

    void mostrarTablaDP() {
        int n = elementos.size();

        cout << "\n===== TABLA DE PROGRAMACION DINAMICA =====\n";
        cout << setw(6) << "i/w | ";
        for (int w = 0; w <= capacidad; w++)
            cout << setw(4) << w << " ";
        cout << "\n" << string(8 + (capacidad + 1) * 5, '-') << "\n";

        for (int i = 0; i <= n; i++) {
            cout << setw(4) << i << " | ";
            for (int w = 0; w <= capacidad; w++)
                cout << setw(4) << dp[i][w] << " ";
            cout << "\n";
        }
    }

    vector<Elemento> obtenerSolucion() {
        vector<Elemento> solucion;
        int w = capacidad;

        for (int i = elementos.size(); i > 0 && w > 0; i--) {
            if (dp[i][w] != dp[i - 1][w]) {
                solucion.push_back(elementos[i - 1]);
                w -= elementos[i - 1].costo;
            }
        }
        return solucion;
    }

    void mostrarSolucion() {
        auto solucion = obtenerSolucion();
        int costoTotal = 0, beneficioTotal = 0;

        cout << "\n===== SOLUCION OPTIMA =====\n";
        cout << setw(5) << "ID" << " | "
             << setw(6) << "Costo" << " | "
             << setw(9) << "Beneficio\n";
        cout << string(30, '-') << "\n";

        for (const auto& e : solucion) {
            cout << setw(5) << e.id << " | "
                 << setw(6) << e.costo << " | "
                 << setw(9) << e.beneficio << "\n";
            costoTotal += e.costo;
            beneficioTotal += e.beneficio;
        }

        cout << string(30, '-') << "\n";
        cout << "Costo total: " << costoTotal << "/" << capacidad << "\n";
        cout << "Beneficio maximo: " << beneficioTotal << "\n";
    }

    void explicarConstruccion() {
        int w = capacidad;
        int n = elementos.size();

        cout << "\n===== CONSTRUCCION DE LA SOLUCION =====\n";
        cout << "Partiendo de dp[" << n << "][" << capacidad << "] = "
             << dp[n][capacidad] << "\n\n";

        for (int i = n; i > 0; i--) {
            cout << "Evaluando elemento ID " << elementos[i - 1].id << ":\n";
            if (dp[i][w] != dp[i - 1][w]) {
                cout << "  -> Incluido\n";
                w -= elementos[i - 1].costo;
            } else {
                cout << "  -> No incluido\n";
            }
        }
    }
};

int main() {
    int n, capacidad;

    cout << "===== MOCHILA 0/1 - PROGRAMACION DINAMICA =====\n";
    cout << "Capacidad maxima: ";
    cin >> capacidad;

    cout << "Numero de elementos: ";
    cin >> n;

    Mochila mochila(capacidad);

    for (int i = 0; i < n; i++) {
        int id, costo, beneficio;
        cout << "\nElemento " << i + 1 << "\nID: ";
        cin >> id;
        cout << "Costo: ";
        cin >> costo;
        cout << "Beneficio: ";
        cin >> beneficio;

        mochila.agregarElemento(id, costo, beneficio);
    }

    mochila.resolver();
    mochila.mostrarTablaDP();
    mochila.mostrarSolucion();
    mochila.explicarConstruccion();

    return 0;
}
