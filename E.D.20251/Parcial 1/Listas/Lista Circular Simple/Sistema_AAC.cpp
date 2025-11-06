#include <iostream>
#include <string>
using namespace std;

class Cliente {
private:
    int numeroTurno;
    string nombre;
    string servicio;
    
public:
    // Constructor por defecto
    Cliente() : numeroTurno(0), nombre(""), servicio("") {}
    
    // Constructor con parámetros
    Cliente(int num, const string& nom, const string& serv) 
        : numeroTurno(num), nombre(nom), servicio(serv) {}
    
    // Getters
    int getNumeroTurno() const { return numeroTurno; }
    string getNombre() const { return nombre; }
    string getServicio() const { return servicio; }
    
    // Setters
    void setNumeroTurno(int num) { numeroTurno = num; }
    void setNombre(const string& nom) { nombre = nom; }
    void setServicio(const string& serv) { servicio = serv; }
    
    // Método para mostrar información
    void mostrar() const {
        cout << "Turno #" << numeroTurno << " - " << nombre 
            << " [" << servicio << "]";
    }
    
    // Validar si el cliente tiene datos válidos
    bool esValido() const {
        return numeroTurno > 0 && !nombre.empty() && !servicio.empty();
    }
};

typedef Cliente TipoDato;

// ==================== NODO DE LA LISTA CIRCULAR ====================

template <typename T>
class Nodo {
private:
    T dato;
    Nodo<T>* siguiente;
    
public:
    // Constructores
    Nodo() : siguiente(nullptr) {}
    Nodo(const T& valor) : dato(valor), siguiente(nullptr) {}
    
    // Getters
    T& getDato() { return dato; }
    const T& getDato() const { return dato; }
    Nodo<T>* getSiguiente() const { return siguiente; }
    
    // Setters
    void setDato(const T& valor) { dato = valor; }
    void setSiguiente(Nodo<T>* sig) { siguiente = sig; }
    
    // La clase ListaCircular necesita acceso directo
    template <typename U>
    friend class ListaCircular;
};


template <typename T>
class ListaCircular {
private:
    Nodo<T>* ultimo;  // Apunta al último nodo (último->siguiente es el primero)
    int tamanio;
    
public:
    // Constructor
    ListaCircular() : ultimo(nullptr), tamanio(0) {}
    
    // Destructor
    ~ListaCircular() {
        vaciar();
    }
    
    // Verifica si la lista está vacía
    bool estaVacia() const {
        return ultimo == nullptr;
    }
    
    // Retorna el tamaño de la lista
    int obtenerTamanio() const {
        return tamanio;
    }
    
    // Inserta un elemento al final (antes del primero en términos circulares)
    void insertar(const T& valor) {
        Nodo<T>* nuevo = new Nodo<T>(valor);
        
        if (estaVacia()) {
            // Si la lista está vacía, el nodo apunta a sí mismo
            nuevo->siguiente = nuevo;
            ultimo = nuevo;
        } else {
            // Insertar al final
            nuevo->siguiente = ultimo->siguiente;  // Apunta al primero
            ultimo->siguiente = nuevo;             // El anterior último apunta al nuevo
            ultimo = nuevo;                        // Actualizar el último
        }
        tamanio++;
    }
    
    // Elimina el primer elemento
    bool eliminarPrimero() {
        if (estaVacia()) {
            return false;
        }
        
        Nodo<T>* primero = ultimo->siguiente;
        
        if (ultimo == primero) {
            // Solo hay un nodo
            delete primero;
            ultimo = nullptr;
        } else {
            ultimo->siguiente = primero->siguiente;
            delete primero;
        }
        tamanio--;
        return true;
    }
    
    // Obtiene el primer elemento sin eliminarlo
    T* obtenerPrimero() {
        if (estaVacia()) {
            return nullptr;
        }
        return &(ultimo->siguiente->dato);
    }
    
    // Avanza un turno (rota el primero al final)
    void avanzarTurno() {
        if (!estaVacia() && ultimo->siguiente != ultimo) {
            ultimo = ultimo->siguiente;
        }
    }
    
    // Muestra todos los elementos de forma circular
    void mostrarTodos() const {
        if (estaVacia()) {
            cout << "Lista vacía" << endl;
            return;
        }
        
        Nodo<T>* actual = ultimo->siguiente;  // Comenzar desde el primero
        int contador = 0;
        
        do {
            cout << "[" << (contador + 1) << "] ";
            actual->dato.mostrar();
            cout << endl;
            actual = actual->siguiente;
            contador++;
        } while (actual != ultimo->siguiente && contador < tamanio);
    }
    
    // Muestra los próximos turnos 
    void mostrarProximosN(int n) const {
        if (estaVacia()) {
            cout << "No hay turnos en espera" << endl;
            return;
        }
        
        Nodo<T>* actual = ultimo->siguiente;
        
        for (int i = 0; i < n; i++) {
            cout << "[" << (i + 1) << "] ";
            actual->dato.mostrar();
            cout << endl;
            actual = actual->siguiente;
        }
    }
    
    // Busca un elemento por posición (0-indexado)
    T* buscarPorPosicion(int pos) {
        if (estaVacia() || pos < 0 || pos >= tamanio) {
            return nullptr;
        }
        
        Nodo<T>* actual = ultimo->siguiente;
        for (int i = 0; i < pos; i++) {
            actual = actual->siguiente;
        }
        return &(actual->dato);
    }
    
    // Vacía toda la lista
    void vaciar() {
        if (estaVacia()) return;
        
        Nodo<T>* primero = ultimo->siguiente;
        Nodo<T>* actual = primero;
        
        do {
            Nodo<T>* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        } while (actual != primero);
        
        ultimo = nullptr;
        tamanio = 0;
    }
};

class SistemaAtencion {
private:
    ListaCircular<TipoDato> colaClientes;
    int contadorTurnos;
    
public:
    SistemaAtencion() : contadorTurnos(1) {}
    
    void agregarCliente() {
        string nombre, servicio;
        
        cout << "\n--- NUEVO CLIENTE ---" << endl;
        cout << "Nombre del cliente: ";
        cin.ignore();
        getline(cin, nombre);
        cout << "Servicio solicitado: ";
        getline(cin, servicio);
        
        // Validación básica
        if (nombre.empty() || servicio.empty()) {
            cout << "\n Error: Los datos no pueden estar vacios" << endl;
            return;
        }
        
        Cliente nuevoCliente(contadorTurnos++, nombre, servicio);
        colaClientes.insertar(nuevoCliente);
        
        cout << "\n Cliente agregado exitosamente!" << endl;
        cout << "Numero de turno asignado: " << nuevoCliente.getNumeroTurno() << endl;
    }
    
    void mostrarTurnos() {
        cout << "\n========== ORDEN DE ATENCION ==========" << endl;
        cout << "Total de clientes en espera: " << colaClientes.obtenerTamanio() << endl;
        cout << "=======================================" << endl;
        colaClientes.mostrarTodos();
        cout << "=======================================" << endl;
    }
    
    void atenderCliente() {
        if (colaClientes.estaVacia()) {
            cout << " No hay clientes en espera" << endl;
            return;
        }
        
        Cliente* actual = colaClientes.obtenerPrimero();
        cout << "\n--- ATENDIENDO CLIENTE ---" << endl;
        cout << "Turno: #" << actual->getNumeroTurno() << endl;
        cout << "Nombre: " << actual->getNombre() << endl;
        cout << "Servicio: " << actual->getServicio() << endl;
        cout << "\n Cliente atendido" << endl;
        
        // En lugar de eliminar, avanzamos el turno (comportamiento circular)
        colaClientes.avanzarTurno();
        
        cout << "\nProximo en la fila:" << endl;
        Cliente* siguiente = colaClientes.obtenerPrimero();
        if (siguiente) {
            siguiente->mostrar();
            cout << endl;
        }
    }
    
    void verProximosTurnos() {
        if (colaClientes.estaVacia()) {
            cout << "\n No hay turnos programados" << endl;
            return;
        }
        
        int cantidad;
        cout << "\n¿Cuantos turnos desea visualizar?: ";
        cin >> cantidad;
        
        if (cantidad <= 0) {
            cout << " Cantidad invalida" << endl;
            return;
        }
        
        cout << "\n========== PROXIMOS " << cantidad << " TURNOS ==========" << endl;
        colaClientes.mostrarProximosN(cantidad);
        cout << "=======================================" << endl;
    }
    
    void eliminarTurno() {
        if (colaClientes.estaVacia()) {
            cout << "\n No hay turnos para eliminar" << endl;
            return;
        }
        
        Cliente* cliente = colaClientes.obtenerPrimero();
        cout << "\nEliminando turno: ";
        cliente->mostrar();
        cout << endl;
        
        colaClientes.eliminarPrimero();
        cout << " Turno eliminado exitosamente" << endl;
    }
    
    void mostrarEstadisticas() {
        cout << "\n========== ESTADISTICAS ==========" << endl;
        cout << "Turnos generados: " << (contadorTurnos - 1) << endl;
        cout << "Clientes en espera: " << colaClientes.obtenerTamanio() << endl;
        cout << "Estado: " << (colaClientes.estaVacia() ? "Sistema inactivo" : "Sistema activo") << endl;
        cout << "==================================" << endl;
    }
};


void mostrarMenu() {
    cout << "\n  SISTEMA DE TURNOS     " << endl;
    cout << " 1. Agregar nuevo cliente               " << endl;
    cout << " 2. Mostrar orden de atencion           " << endl;
    cout << " 3. Atender cliente (avanzar turno)     " << endl;
    cout << " 4. Ver proximos turnos               " << endl;
    cout << " 5. Eliminar turno actual               " << endl;
    cout << " 6. Mostrar estadísticas                " << endl;
    cout << " 7. Salir                               " << endl;
    cout << "Opcion: ";
}


int main() {
    SistemaAtencion sistema;
    int opcion;
    
    cout << "  BIENVENIDO AL SISTEMA DE TURNOS CIRCULAR      " << endl;
    
    do {
        mostrarMenu();
        cin >> opcion;
        
        switch (opcion) {
            case 1:
                system("cls");
                sistema.agregarCliente();
                break;
            case 2:
                system("cls");
                sistema.mostrarTurnos();
                break;
            case 3:
                system("cls");
                sistema.atenderCliente();
                break;
            case 4:
                system("cls");
                sistema.verProximosTurnos();
                break;
            case 5:
                system("cls");
                sistema.eliminarTurno();
                break;
            case 6:
                system("cls");
                sistema.mostrarEstadisticas();
                break;
            case 7:
                cout << "\n Gracias por usar el sistema. ¡Hasta pronto!" << endl;
                break;
            default:
                cout << "\n Opción inválida. Intente nuevamente." << endl;
        }
        
        if (opcion != 7) {
            cout << "\nPresione Enter para continuar...";
            cin.ignore();
            cin.get();
        }
        
    } while (opcion != 7);
    
    return 0;
}