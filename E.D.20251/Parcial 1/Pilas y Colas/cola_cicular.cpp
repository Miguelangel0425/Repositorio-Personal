/**/
#include <iostream>

using namespace std;

const int MAXQ = 5; // capacidad de la cola

struct ColaCircular{
    int data[MAXQ]; //arreglo que amacena los elementos
    int front; //indice del frente
    int rear; //indice del final
    int count; // contador de elementos en la cola
};

//inicializar la cola circular vacia
void inicializar(ColaCircular& c){
    c.front = 0;
    c.rear = -1;
    c.count = 0;
}

//verificar si esta vacia o llena 
bool vacia(const ColaCircular& c){return c.count== 0; }
bool llena(const ColaCircular& c) {return c.count == MAXQ;}


//agregar un elemento al final de la cola
bool encolar(ColaCircular& c, int v){
    if(llena(c)) return false;
    c.rear = (c.rear + 1) % MAXQ;//avanza el indice circularmente
    c.data[c.rear] = v;
    c.count++;
    return true;
}

//eliminar un elemento del frente
bool desencolar(ColaCircular& c, int out){
    if(llena(c)) return false;
    out = c.data[c.front];
    c.front = (c.front + 1) % MAXQ; //avanzar circularmente
    c.count --;
    return true;
}

int main(){
    ColaCircular c;
    inicializar(c);

    for (int i = 1; i <= 5; i++){
        cout << (encolar(c,i*10) ? "Encolado.\n" : "Cola llena.\n");
    }

    int x;

    //Quitamos un valor y volvemos a agregar 
    desencolar(c,x); cout << "Desencolado: " << x << "\n";
    encolar(c,60); //reutiliza el espacio liberado

    while(desencolar(c,x))
        cout << "Desencolado: " << x << "\n";
    

    return 0;
}