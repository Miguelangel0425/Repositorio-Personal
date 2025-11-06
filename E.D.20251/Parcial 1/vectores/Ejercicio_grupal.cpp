#include <vector>
#include <stdexcept>
#include <iostream>

using namespace std;

typedef std::string nombrePersona;
typedef unsigned int edadPersona;
typedef unsigned long int cedulaPersona;

class Persona {
    private: 
    nombrePersona nombre;
    edadPersona edad;
    cedulaPersona cedula;

    public:

    Persona() {
        nombre = "";
        edad = 0;
        cedula = 0;
    };

    ~Persona() {};

    void agregarPersona(){
        cout << "Ingrese el Nombre: " << endl;
        cin.ignore();
        getline(cin,nombre);
        cout << "Ingrese la edad: << " << endl;
        cin >> edad;
        cout << "Ingrese la cedula: << " << endl;
        cin >> cedula;
    }

    void mostrarPersona(){
        cout << "Nombre: " << nombre << endl;
        cout << "Cedula: " << cedula << endl;
        cout << "Edad: " << edad << endl;
    }

        edadPersona getEdad() {
        return edad;
    }

};

template <typename T>

class Gestor{
    private: 
    vector<T> listaElement;
    public:
    void agregarElemento (T& Elemento){
        listaElement.push_back(Elemento);
    };

    void mostrarElemento() const{
        for 
        
    }
};

int main(){




};