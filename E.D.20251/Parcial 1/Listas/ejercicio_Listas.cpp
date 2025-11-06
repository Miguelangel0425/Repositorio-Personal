#include <iostream>

using namespace std;

struct NodoSimple{
    int dato;
    NodoSimple* siguiente;
};

struct NodoDoble{
    int dato;
    NodoDoble* siguiente;
    NodoDoble* anterior;
};

struct NodoCircular{
    int dato;
    NodoCircular* siguiente;
};

struct NodoCircularDoble{
    int dato;
    NodoCircularDoble* siguiente;
    NodoCircularDoble* anterior;
};


//insertar lista simple
void insertarSimple(NodoSimple*& cabeza, int valor){
    NodoSimple* nuevo = new NodoSimple();
    nuevo -> dato = valor;
    nuevo -> siguiente = cabeza;
    cabeza = nuevo;
}

void mostrarSimple(NodoSimple* cabeza){
    cout << "\n Lista Simple - Enlazada: ";
    NodoSimple* actual = cabeza;
    while (actual != nullptr)
    {
        cout << actual -> dato << " -> ";
        actual = actual ->siguiente;
    }
}

//Funcion Lista-doble-enlazada

void insertarDoble(NodoDoble*& cabeza, int valor){
    NodoDoble* nuevo = new NodoDoble();
    nuevo -> dato = valor;
    nuevo -> siguiente = cabeza;
    nuevo -> anterior = nullptr;
    if(cabeza !=nullptr){
        cabeza -> anterior = nuevo;
    }
    cabeza = nuevo;
}

void mostrarDoble(NodoDoble* cabeza){
    cout << "\n Doble Enlazada hacia adelante: ";
    NodoDoble* actual = cabeza;
    NodoDoble* ultimo = nullptr;
    
    while (actual != nullptr){
        cout << actual -> dato << " <-> ";
        ultimo = actual;
        actual = actual -> siguiente;
    }
    cout << "Null\n";
    cout << "Lista Doblemente enlazada hacia atras: ";

    while (ultimo != nullptr){
        cout << ultimo -> dato << " <-> ";
        ultimo = ultimo -> anterior;
    }
    cout << "Null\n";
}

//funcion lista circular

void insertarCircular(NodoCircular*& cabeza, int valor){
    NodoCircular* nuevo = new  NodoCircular;
    nuevo->dato = valor;
    if(cabeza == nullptr){
        cabeza = nuevo;
        nuevo->siguiente = cabeza;
    } else {
        NodoCircular* actual = cabeza;
        while (actual->siguiente != cabeza){
            actual = actual->siguiente;
        }
        actual->siguiente = nuevo;
        nuevo->siguiente = cabeza;
    }
}

void mostrarCircular(NodoCircular* cabeza){
    if(cabeza == nullptr){
        cout << "\n Lista Circular Vacia....\n";
        return;
    }

    cout << "\n Lista Circular: ";
    NodoCircular* actual = cabeza;
    do
    {
        cout << actual->dato << "-> ";
        actual = actual->siguiente;
    } while (actual != cabeza);
    cout << "Vuelve al inicio \n";
}

//funcion lista circular doble

void insertarCircularDoble(NodoCircularDoble*& cabeza, int valor){
    NodoCircularDoble* nuevo = new NodoCircularDoble();
    nuevo->dato = valor;
    if (cabeza == nullptr) {
        cabeza = nuevo;
        nuevo -> siguiente = cabeza;
        nuevo -> anterior = cabeza;
    } else {
        NodoCircularDoble* ultimo = cabeza ->anterior;
        ultimo->siguiente = nuevo;
        nuevo->anterior = ultimo;
        nuevo->siguiente = cabeza;
        cabeza->anterior = nuevo;
    }
}

void mostrarCircularDoble(NodoCircularDoble* cabeza){
    if (cabeza == nullptr){
        cout << "\n Lista Circular Doble vacia...\n";
        return;
    }
        cout << "\n Lista Circular Doble: ";
        NodoCircularDoble* actual = cabeza;
        do{
            cout << actual->dato << "<->";
            actual = actual->siguiente; 
        }while (actual!=cabeza);
        cout <<  "Vuelve al inicio\n";
        cout << "\nLista Circular Doble Inversa: ";
        actual  = cabeza->anterior;
        do{
            cout << actual->dato << "<->";
            actual = actual -> anterior;        
        } while (actual != cabeza->anterior);
        cout << "\n vuelve al final";
        
}

int main(){
    int opcion;
    int valor;
    NodoSimple* simple = nullptr;
    NodoDoble* doble = nullptr;
    NodoCircular* circular = nullptr;
    NodoCircularDoble* circularDoble = nullptr;

    do{

    cout << "\n|--------Menu de listas--------|";
    cout << "\n1. Agregar Lista Simple.";
    cout << "\n2. Mostrar Lista Simple.";
    cout << "\n3. Agregar Lista Doble.";
    cout << "\n4. Mostrar Lista Doble.";
    cout << "\n5. Agregar Lista Circular.";
    cout << "\n6. Mostar Lista Circular.";
    cout << "\n7. Agregar Lista Circular Doble.";
    cout << "\n8. Mostrar Lista Circular Doble.";
    cout << "\n9. Salir.";

    cout << "\nIngrese una opcion: ";
    cin >> opcion;
    
    switch (opcion)
    {
    case 1:
        system ("cls");
        cout << "Ingrese un valor: ";
        cin>> valor;
        insertarSimple(simple,valor);
        system("pause");
        break;
    case 2:
        system("cls");
        mostrarSimple(simple);
        system("pause");
        break;
    case 3: 
        system("cls");
        cout << "Ingrese un valor: ";
        cin>> valor;
        insertarDoble(doble,valor);
        system("pause");
        break;
    case 4: 
        system("cls");
        mostrarDoble(doble);
        system("pause");
        break;
    case 5:
        system("cls");
        cout << "Ingrese un valor: ";
        cin>> valor;
        insertarCircular(circular,valor);
        system("pause");
        break;
    case 6:
        system("cls");
        mostrarCircular(circular);
        system("pause");
        break;
    case 7:
        system("cls");
        cout << "ingrese el valor: ";
        cin>>valor;
        insertarCircularDoble(circularDoble,valor);
        system("pause");
        break;
    case 8:
        system("cls");
        mostrarCircularDoble(circularDoble);
        system("pause");
        break;
    case 9:
        system("cls");
        cout << "----- Saliendo del programa. -----";\
        break;
    default:
        cout << " \n Opcion invalida ";
        break;
    }
    
    }while(opcion != 9);
}