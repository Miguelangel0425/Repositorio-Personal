#include <iostream>
using namespace std;

int main() {
    const int TAM = 5;       // tamaño fijo del arreglo (memoria estática)
    int numeros[TAM];        // arreglo estático
    int suma = 0;

    // Generar automáticamente los números del 1 al 5
    for (int i = 0; i < TAM; i++) {
        numeros[i] = i + 1;  // genera 1, 2, 3, 4, 5
    }

    // Calcular la suma
    for (int i = 0; i < TAM; i++) {
        suma += numeros[i];
    }

    // Mostrar los números generados
    cout << "Los numeros generados son: ";
    for (int i = 0; i < TAM; i++) {
        cout << numeros[i] << " ";
    }

    // Calcular y mostrar el promedio
    float promedio = (float)suma / TAM;
    cout << "\nEl promedio es: " << promedio << endl;

    return 0;
}