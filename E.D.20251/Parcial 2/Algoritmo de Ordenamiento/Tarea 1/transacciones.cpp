#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Producto {
    string codigo;
    string descripcion;
    double precio;
};

void insertar(vector<Producto>& v) {
    Producto p;
    cout << "Codigo: "; cin >> p.codigo;
    cout << "Descripcion: "; cin.ignore(); getline(cin, p.descripcion);
    cout << "Precio: "; cin >> p.precio;
    v.push_back(p);
}

void mostrar(const vector<Producto>& v) {
    if (v.empty()) { cout << "Sin productos\n"; return; }
    for (size_t i=0;i<v.size();++i)
        cout << i+1 << ") " << v[i].codigo << " | " << v[i].descripcion << " | $" << v[i].precio << '\n';
}

void eliminarPorDescripcion(vector<Producto>& v, const string& desc) {
    for (auto it = v.begin(); it != v.end(); ++it) {
        if (it->descripcion == desc) { v.erase(it); cout << "Eliminado\n"; return; }
    }
    cout << "No encontrado\n";
}

int main() {
    vector<Producto> productos;
    int opc;
    do {
        cout << "\n1) Insertar  2) Eliminar por descripcion  3) Mostrar  0) Salir\nOpcion: ";
        cin >> opc;
        if (opc==1) insertar(productos);
        else if (opc==2) { cout << "Descripcion a eliminar: "; string d; cin.ignore(); getline(cin,d); eliminarPorDescripcion(productos,d); }
        else if (opc==3) mostrar(productos);
    } while (opc!=0);
    return 0;
}
