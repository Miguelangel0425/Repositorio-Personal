#include <iostream>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

typedef unsigned int Reproduccion;
typedef std::string Nombre;

struct Cancion{
    Nombre nombreCancion;
    Reproduccion numReproduccion;
};

template <typename T>
struct Nodo {
    T dato;
    Nodo* sig;
};

class Lista {
private:
    Nodo<Cancion>* inicio = NULL;

    bool cancionExiste(const string& nombre){
        Nodo<Cancion>* aux = inicio;
        while(aux != nullptr){
            if(aux->dato.nombreCancion == nombre){
                return true;
            }
            aux = aux->sig;
        }
        return false;
    }

public:
    ~Lista(){
        while(inicio != nullptr){
            Nodo<Cancion>* temp = inicio;
            inicio = inicio->sig;
            delete temp;
        }
        cout << "\nMemoria liberada correctamente." << endl;
    }

    void agregarLista(){ 
        Nodo<Cancion>* nuevo = new(nothrow) Nodo<Cancion>();
        if(nuevo == nullptr){
            cout << "Error: No hay memoria disponible." << endl;
            return;
        }

        cout << "Ingrese el nombre de la cancion:";
        cin.ignore();
        getline(cin, nuevo->dato.nombreCancion);
        
        while(nuevo->dato.nombreCancion.empty() || 
            nuevo->dato.nombreCancion.find_first_not_of(' ') == string::npos){
            cout << "El nombre no puede estar vacio. Ingrese nuevamente: ";
            getline(cin, nuevo->dato.nombreCancion);
        }
        

        if(cancionExiste(nuevo->dato.nombreCancion)){
            cout << "Error: Esta cancion ya existe en la playlist." << endl;
            delete nuevo;
            return;
        }
        
        cout << "Ingrese el numero de reproducciones: ";
        while(!(cin >> nuevo->dato.numReproduccion)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Ingrese un numero valido (mayor o igual a 0): ";
        }
        cin.ignore();
        
        nuevo->sig = nullptr;

        if(inicio == nullptr){
            inicio = nuevo;
        } else{
            Nodo<Cancion>* aux = inicio;
            while(aux->sig != nullptr){
                aux = aux->sig;
            }
            aux->sig = nuevo;
        }
        
        cout << "Cancion agregada exitosamente!" << endl;
    }

    void mostrarDatos(){
        if(inicio == nullptr){
            cout << "\nLa lista esta vacia. No hay canciones para mostrar." << endl;
            return;
        }

        Nodo<Cancion>* aux = inicio;
        int contador = 1;
        
        cout << "\n========== LISTA DE CANCIONES ==========\n" << endl;
        while(aux != nullptr){
            cout << "Cancion #" << contador << endl;
            cout << "Nombre: " << aux->dato.nombreCancion << endl;
            cout << "Reproducciones: " << aux->dato.numReproduccion << endl;
            cout << "----------------------------------------" << endl;
            aux = aux->sig;
            contador++;
        }
        cout << "Total de canciones: " << (contador - 1) << endl;
    }

    void reproducirCancion(const string& nombre){
        if(inicio == nullptr){ //O(1)
            cout << "\nLa lista esta vacia. No hay canciones para reproducir." << endl;
            return;
        }
        
        Nodo<Cancion>* aux = inicio;//O(1)
        bool encontrado = false;//O(1)
        
        while(aux != nullptr){//O(n)
            if(aux->dato.nombreCancion == nombre){//O(1)
                aux->dato.numReproduccion++;
                cout << "\nReproduciendo: " << aux->dato.nombreCancion << endl;
                cout << "Reproducciones totales: " << aux->dato.numReproduccion << endl;
                encontrado = true;
                break;
            }
            aux = aux->sig;
        }
        
        if(!encontrado){//O(1)
            cout << "\nCancion no encontrada en la playlist." << endl;
        }
    }

    void ordenarPoNombre(){
        if(inicio == nullptr){
            cout << "\nNo hay canciones para ordenar. La lista esta vacia." << endl;
            return;
        }
        
        if(inicio->sig == nullptr){
            cout << "\nSolo hay una cancion. No es necesario ordenar." << endl;
            return;
        }
        
        bool intercambio;
        do{
            intercambio = false;
            Nodo<Cancion>* actual = inicio;
            while(actual->sig != nullptr){
                if(actual->dato.nombreCancion > actual->sig->dato.nombreCancion){
                    Cancion temp = actual->dato;
                    actual->dato = actual->sig->dato;
                    actual->sig->dato = temp;
                    intercambio = true;
                }
                actual = actual->sig;
            }
        }while(intercambio);

        cout << "\nLista ordenada por nombre exitosamente." << endl;
    }

    void ordenarPorReproducciones(){
        if(inicio == nullptr){
            cout << "\nNo hay canciones para ordenar. La lista esta vacia." << endl;
            return;
        }
        
        if(inicio->sig == nullptr){
            cout << "\nSolo hay una cancion. No es necesario ordenar." << endl;
            return;
        }
        
        bool intercambio;
        do{
            intercambio = false;
            Nodo<Cancion>* actual = inicio;
            while(actual->sig != nullptr){
                if(actual->dato.numReproduccion < actual->sig->dato.numReproduccion){
                    Cancion temp = actual->dato;
                    actual->dato = actual->sig->dato;
                    actual->sig->dato = temp;
                    intercambio = true;
                }
                actual = actual->sig;
            }
        }while(intercambio);

        cout << "\nLista ordenada por reproducciones (Mayor a Menor) exitosamente." << endl;
    }

    void guardarEnArchivo(){
        if(inicio == nullptr){
            cout << "\nNo hay canciones para guardar. La lista esta vacia." << endl;
            return;
        }
        
        ofstream archivo("playlist.txt");
        
        if(!archivo.is_open()){
            cout << "\nError: No se pudo abrir el archivo para guardar." << endl;
            cout << "Verifique los permisos de escritura." << endl;
            return;
        }
        
        Nodo<Cancion>* aux = inicio;
        int contador = 0;
        while(aux != nullptr){
            archivo << aux->dato.nombreCancion << endl;
            archivo << aux->dato.numReproduccion << endl;
            aux = aux->sig;
            contador++;
        }
        
        archivo.close();
        cout << "\nPlaylist guardada exitosamente (" << contador << " canciones)." << endl;
    }

    void cargarDesdeArchivo(){
        ifstream archivo("playlist.txt");
        
        if(!archivo.is_open()){
            cout << "\nNo se encontro archivo previo. Iniciando con playlist vacia." << endl;
            return;
        }
        
        string nombre;
        Reproduccion reproducciones;
        int contador = 0;
        
        while(getline(archivo, nombre)){
            if(archivo >> reproducciones){
                archivo.ignore();
                
                if(!nombre.empty() && nombre.find_first_not_of(' ') != string::npos){
                    Nodo<Cancion>* nuevo = new(nothrow) Nodo<Cancion>();
                    if(nuevo == nullptr){
                        cout << "\nError: Memoria insuficiente al cargar canciones." << endl;
                        break;
                    }
                    
                    nuevo->dato.nombreCancion = nombre;
                    nuevo->dato.numReproduccion = reproducciones;
                    nuevo->sig = nullptr;
                    
                    if(inicio == nullptr){
                        inicio = nuevo;
                    } else{
                        Nodo<Cancion>* aux = inicio;
                        while(aux->sig != nullptr){
                            aux = aux->sig;
                        }
                        aux->sig = nuevo;
                    }
                    contador++;
                }
            }
        }
        
        archivo.close();
        if(contador > 0){
            cout << "\nPlaylist cargada exitosamente (" << contador << " canciones)." << endl;
        }
    }

    bool estaVacia(){
        return inicio == nullptr;
    }
};

int leerOpcion(){
    int opcion;
    while(true){
        if(cin >> opcion){
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return opcion;
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nError: Ingrese un numero valido: ";
        }
    }
}

string leerString(const string& mensaje){
    string texto;
    cout << mensaje;
    getline(cin, texto);
    
    while(texto.empty() || texto.find_first_not_of(' ') == string::npos){
        cout << "El texto no puede estar vacio. Intente nuevamente: ";
        getline(cin, texto);
    }
    
    return texto;
}

int main(){
    Lista playlist;
    
    cout << "========================================" << endl;
    cout << "   SISTEMA DE GESTION DE PLAYLIST" << endl;
    cout << "========================================" << endl;
    
    playlist.cargarDesdeArchivo();
    
    int opcion;
    string nombreCancion;

    do{
        cout << "\n========== MENU PRINCIPAL ==========\n";
        cout << "1. Agregar cancion\n";
        cout << "2. Mostrar todas las canciones\n";
        cout << "3. Reproducir cancion\n";
        cout << "4. Ordenar por nombre\n";
        cout << "5. Ordenar por reproducciones\n";
        cout << "6. Guardar y salir\n";
        cout << "====================================\n";
        cout << "Seleccione una opcion: ";
        
        opcion = leerOpcion();
        
        switch(opcion){
            case 1:
                playlist.agregarLista();
                playlist.guardarEnArchivo();
                break;
                
            case 2:
                playlist.mostrarDatos();
                break;
                
            case 3:
                if(playlist.estaVacia()){
                    cout << "\nLa lista esta vacia. Agregue canciones primero." << endl;
                } else {
                    nombreCancion = leerString("Ingrese el nombre de la cancion a reproducir: ");
                    playlist.reproducirCancion(nombreCancion);
                    playlist.guardarEnArchivo();
                }
                break;
                
            case 4:
                playlist.ordenarPoNombre();
                if(!playlist.estaVacia()){
                    playlist.guardarEnArchivo();
                }
                break;
                
            case 5:
                playlist.ordenarPorReproducciones();
                if(!playlist.estaVacia()){
                    playlist.guardarEnArchivo();
                }
                break;
                
            case 6:
                playlist.guardarEnArchivo();
                cout << "\nGracias por usar el sistema. Hasta pronto!" << endl;
                break;
                
            default:
                cout << "\nOpcion invalida." << endl;
        }
        
    } while(opcion != 6);
    
    return 0;
}