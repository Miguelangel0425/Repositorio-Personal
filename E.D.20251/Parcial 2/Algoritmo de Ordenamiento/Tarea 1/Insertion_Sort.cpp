#include <iostream>
#include <string>
using namespace std;

typedef unsigned int ID;
typedef string Nombre;

struct Persona {
    Nombre nombrePersona;
    ID idPersona;
};

template <typename T>
struct Nodo {
    T dato;
    Nodo* sig;
};

class Lista {
private:
    Nodo<Persona>* inicio;

public:
    Lista() : inicio(nullptr) {}

    void insertar() {
        Nodo<Persona>* nuevo = new Nodo<Persona>();

        cout << "Ingrese el nombre de la Persona: ";
        cin.ignore();
        getline(cin, nuevo->dato.nombrePersona);

        cout << "Ingrese el ID de la Persona: ";
        cin >> nuevo->dato.idPersona;

        nuevo->sig = nullptr;

        if (inicio == nullptr) {
            inicio = nuevo;
        } else {
            Nodo<Persona>* aux = inicio;
            while (aux->sig != nullptr) {
                aux = aux->sig;
            }
            aux->sig = nuevo;
        }
    }

    void mostrar() {
        if (inicio == nullptr) {
            cout << "La lista esta vacia.\n";
            return;
        }

        Nodo<Persona>* aux = inicio;
        cout << "=== Lista ===\n";
        while (aux != nullptr) {
            cout << "ID: " << aux->dato.idPersona
                << " | Nombre: " << aux->dato.nombrePersona << endl;
            aux = aux->sig;
        }
        cout << endl;
    }


    void insertionSort() {
        if (inicio == nullptr || inicio->sig == nullptr)
            return;

        Nodo<Persona>* sorted = nullptr; // nueva lista ordenada
        Nodo<Persona>* actual = inicio;

        int totalComparaciones = 0;
        int totalMovPunteros = 0;

        while (actual != nullptr) {
            Nodo<Persona>* siguiente = actual->sig;

            // Información de la iteración
            int compIter = 0;
            int desplIter = 0;
            int movIter = 0;

            cout << "\n----------------------------------\n";
            cout << "Insertando clave: ID=" << actual->dato.idPersona
                << ", Nombre=" << actual->dato.nombrePersona << endl;

            // Caso 1: insertar al inicio de sorted
            if (sorted == nullptr || actual->dato.idPersona < sorted->dato.idPersona) {
                compIter++;
                actual->sig = sorted;
                sorted = actual;
                movIter += 2; // actual->sig y sorted = actual
            }
            else {
                // Buscar posición en sublista ordenada
                Nodo<Persona>* aux = sorted;

                while (aux->sig != nullptr &&
                    aux->sig->dato.idPersona < actual->dato.idPersona) {
                    aux = aux->sig;
                    compIter++;
                    desplIter++;
                }

                // Insertar después de aux
                actual->sig = aux->sig;
                aux->sig = actual;
                movIter += 2;
            }

            // Actualizar contadores
            totalComparaciones += compIter;
            totalMovPunteros += movIter;

            // Mostrar métricas de esta iteración
            cout << "Comparaciones realizadas: " << compIter << endl;
            cout << "Nodos desplazados: " << desplIter << endl;
            cout << "Punteros modificados: " << movIter << endl;

            // Mostrar lista actual
            cout << "Lista despues de insertar clave:\n";
            Nodo<Persona>* tmp = sorted;
            while (tmp != nullptr) {
                cout << tmp->dato.idPersona << " (" << tmp->dato.nombrePersona << ") -> ";
                tmp = tmp->sig;
            }
            cout << "NULL\n";

            actual = siguiente;
        }

        inicio = sorted;

        cout << "\n========= ANALISIS FINAL =========\n";
        cout << "Total de comparaciones: " << totalComparaciones << endl;
        cout << "Total de movimientos de punteros: " << totalMovPunteros << endl;
        cout << "Insertion Sort es adecuado para listas porque no mueve datos grandes,\n"
                "solo punteros, y permite insertar en O(1) una vez encontrada la posición.\n";
    }
};


int main() {
    Lista lista;
    int n;

    cout << "Cuantas personas desea ingresar? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nPersona #" << i + 1 << endl;
        lista.insertar();
    }

    cout << "\nLista original:\n";
    lista.mostrar();

    cout << "\nAplicando Insertion Sort...\n";
    lista.insertionSort();

    cout << "\nLista final ordenada por ID:\n";
    lista.mostrar();

    return 0;
}
