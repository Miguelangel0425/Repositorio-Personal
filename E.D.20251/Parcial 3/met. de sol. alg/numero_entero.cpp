#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void search(int num) {
    int cont = 0;   // contador de divisores

    cout << "Divisores de " << num << ":" << endl;

    for (int i = 1; i <= num; i++) {
        if (num % i == 0) {
            cout << i << " es divisor" << endl;
            cont++;
        }
    }

    // Verificación de número primo (corrección mínima)
    if (cont == 2)
        cout << "Es primo" << endl;
    else
        cout << "No es primo" << endl;
}

int main() {
    srand(time(NULL));
    int numero = rand() % 100 + 1; // limitamos el rango (pequeña mejora)

    search(numero);
    return 0;
}
