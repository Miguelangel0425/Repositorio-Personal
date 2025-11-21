#include <iostream>
#include <string>
using namespace std;

typedef unsigned int Id;
typedef std::string Nombre;

struct Curso {
    Id cursoId;
    Nombre cursoNombre;
};

template <typename T>
struct Nodo {
    T dato;
    Nodo* sig;
};

class Lista {
private:
    Nodo<Curso>* inicio = NULL;

public:
    void agregarCurso() {
        Nodo<Curso>* nuevo = new Nodo<Curso>();
        cout << "Ingrese ID: ";
        cin >> nuevo->dato.cursoId;
        cout << "Ingrese Nombre: ";
        cin >> nuevo->dato.cursoNombre;
        nuevo->sig = NULL;

        if (inicio == NULL) {
            inicio = nuevo;
        } else {
            Nodo<Curso>* aux = inicio;
            while (aux->sig != NULL) {
                aux = aux->sig;
            }
            aux->sig = nuevo;
        }
    }

    void mostrarCurso() {
        Nodo<Curso>* aux = inicio;
        while (aux != NULL) {
            cout << "ID: " << aux->dato.cursoId 
                << " Curso: " << aux->dato.cursoNombre << endl;
            aux = aux->sig;
        }
    }
};

int main() {
    Curso c;
    Lista list;
    int opc;

    do {
        cout << "********************\n";
        cout << "Sistema basico de organizacion de cursos\n";
        cout << "1. Agregar Curso\n";
        cout << "2. Mostrar Curso\n";
        cout << "3. Salir\n";

        cout << "Ingrese una opcion: ";
        cin >> opc;

        switch (opc) {
        case 1:
            list.agregarCurso();
            break;
        case 2:
        	
            list.mostrarCurso();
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

