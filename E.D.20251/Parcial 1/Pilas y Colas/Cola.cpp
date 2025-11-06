#include <iostream>

using namespace std;

#define MAX 5 //tamaño maximo de la cola

//definicion de la estructura
struct Cola{
    int datos[MAX]; //arreglo para almacenar los datos
    int front;
    int rear;
};

//iniciar la cola vacia
void inicializar(Cola &c){
    c.front = 0;
    c.rear = -1;
}

//verificar si la cola esta vacia
bool estaVacia(Cola c){
    return c.front > c.rear;
}

//verificar si esta llena
bool estaLlena (Cola c){
    return c.rear == MAX - 1;
}

//Insertar un nuevo elemento al final de la cola 
void encolar(Cola& c, int valor){
    if(!estaLlena(c)){
        c.datos[++c.rear] = valor;
        cout << "Elemento " << valor << "encontrado.\n";
    } else{
        cout << "Cola llena \n.";
    }
}

//eliminar el elemento del frente 
int desencolar(Cola &c){
    if(!estaVacia(c)){
        return c.datos[c.front++];
    } else {
        cout << "Cola vacia.\n";
        return -1;
    }
}

int main(){
    Cola c;
    inicializar(c);

    //pruebas 
    encolar(c,10);
    encolar(c,20);
    encolar(c,30);

    cout << "Desencolado: " << desencolar(c) << endl;
    cout << "Desencolado: " << desencolar(c) << endl;

    encolar(c,40);
    encolar(c,50);
    encolar(c,60); //intentar encolar cuando esta llena

    cout << "Desencolado: " << desencolar(c) << endl;
    /*Para combrocacion imprime direcciones de memoria contiguas*/

    cout << "Direccion de la cola: " << &c << endl;
    cout << "Direccion del arreglo de datos: " << &c.datos << endl;
    cout << "Direccion del primer elemento: " << &c.datos[0] << endl;
    return 0;
}