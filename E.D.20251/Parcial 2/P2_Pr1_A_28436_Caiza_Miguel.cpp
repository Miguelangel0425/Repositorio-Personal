#include <iostream>
#include <string>

using namespace std;

typedef unsigned int Id;
typedef std::string Nombre;
typedef double Nota;

struct Estudiante {
    Id estudianteId;
    Nombre estudianteNombre;
    Nota notaFinal;
};
template <typename T>
struct Nodo {
    T dato;
    Nodo* sig;
};

class Lista {
private:
    Nodo<Estudiante>* inicio = NULL;
public:
	
    void agregarEstudiante() {
        Nodo<Estudiante>* nuevo = new Nodo<Estudiante>();
        cout << "Ingrese ID: ";
        cin >> nuevo->dato.estudianteId;
        cout << "Ingrese Nombre: ";
        cin.ignore();
        getline(cin,nuevo->dato.estudianteNombre);
        cout << "Ingrese la Nota Final: ";
        cin >> nuevo->dato.notaFinal;
        
        if (inicio == NULL) {
            inicio = nuevo;
        } else {
            Nodo<Estudiante>* aux = inicio;
            while (aux->sig != NULL) {
                aux = aux->sig;
            }
            aux->sig = nuevo;
        }
    }
    
    void insertionSort() {
        if (inicio == NULL || inicio->sig == NULL){
            return;
        }
        
        Nodo<Estudiante>* actual = inicio;
        Nodo<Estudiante>* sorted = NULL;
        while (actual != NULL) {
            Nodo<Estudiante>* siguiente = actual->sig;
            // Caso 1: insertar al inicio de sorted
            if (sorted == NULL || actual->dato.notaFinal < sorted->dato.notaFinal) {
                actual->sig = sorted;
                sorted = actual;
            }
            else {
                // Buscar posicion en sublista ordenada
                Nodo<Estudiante>* aux = sorted;
                while (aux->sig != NULL &&
                    aux->sig->dato.notaFinal < actual->dato.notaFinal) {
                    aux = aux->sig;
                }
                // Insertar despues de aux
                actual->sig = aux->sig;
                aux->sig = actual;
            }
            actual = siguiente;
            }
            inicio = sorted;
        }
    
    void mostrarEstudiante() {
        Nodo<Estudiante>* aux = inicio;
        if(aux == NULL ){
        	cout << "===============================" << endl;
        	cout << "La lista esta vacia " << endl;
        	return;
		}
        while (aux != NULL) {
            cout << "ID: " << aux->dato.estudianteId 
                << " Estudiante: " << aux->dato.estudianteNombre
                << " Nota Final: " << aux->dato.notaFinal << endl;
            aux = aux->sig;
        }
    }
};
int main() {
    Estudiante e;
    Lista list;
    int opc;
    do {
        cout << "============================================\n";
        cout << "Sistema basico de organizacion de Estudiantes\n";
        cout << "1. Agregar Estudiante\n";
        cout << "2. Mostrar Estudiante\n";
        cout << "3. Salir\n";
        cout << "Ingrese una opcion: ";
        cin >> opc;
        switch (opc) {
        case 1:
            list.agregarEstudiante();
            list.insertionSort();
            break;
        case 2:
            list.mostrarEstudiante();
            break;
        case 3:
            cout << "Saliendo del Programa..." << endl;
            break;
        default:
            cout << "Opcion Invalida\n";
            break;
        }
    } while (opc != 3);
    return 0;
}
