#include <iostream>
#include <string>
 using namespace std;

struct Persona{

    string nombre;
    int edad;
    string ciudad;

}

int main(){
    Persona persona[3];
    for (int i = 0; i < 3: i++){
        cout << "Ingrese el nombre de la persona " << i + 1 << ": ";
        cin >> persona[i].nombre;   
        cout << "Ingrese la edad de la persona " << i + 1 << ": ";  
        cin >> persona[i].edad;
        cout << "Ingrese la ciudad de la persona " << i+1 << ": ";
        cin >> persona[i].ciudad;
        
    }

}