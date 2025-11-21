#include <iostream>
#include <ctime>

using namespace std;

// nodo con valor y prioridad
struct Node
{
    int val;      // valor del elemento
    int priority; // prioridad (mayor = más importante)
    Node *next;   // puntero al siguiente
};

// estructura de la cola de prioridad
struct PQueue
{
    Node *head;
};

// inicializa la cola vacia
void init(PQueue &q) { q.head = nullptr; }
bool empty(const PQueue &q) { return q.head == nullptr; }

// inserta ordenando por prioridad (descendente)
void push(PQueue &q, int v, int p)
{
    Node *n = new Node{v, p, nullptr};
    if (empty(q) || p > q.head->priority)
    {
        n->next = q.head;
        q.head = n;
        return;
    }
    Node *cur = q.head;
    while (cur->next && cur->next->priority >= p)
        cur = cur->next;
    n->next = cur->next;
    cur->next = n;
}

//elimina el elemento de mayor prioridad (al frente)
bool pop(PQueue& q, int& outVal, int& outPri){
    if(empty(q)) return false;
    Node* t = q.head;
    outVal = t->val;
    outPri = t->priority;
    q.head = t->next;
    delete t;
    return true;
}

//funcion que asigne prioridad de forma aleatoria
void inputData(PQueue& q){
    int n, v;
    cout << "Ingrese la cantidad de elementos a insertar: ";
    cin >> n;
    
    int lastPriority = -1;
    for(int i = 0; i < n; i++){
        cout << "Ingrese el valor del elemento " << i + 1 << ": ";
        cin >> v;
        
        int newPriority;
        do{
            newPriority = (rand() % 3) + 1;
        }while(newPriority == lastPriority);
        
        push(q, v, newPriority); // Insertar directamente con prioridad aleatoria
        lastPriority = newPriority;
    }
}

int main(){
    srand(time(NULL)); //Permitir que el rand() genere numeros diferentes por iteracion
    PQueue q;
    init(q);
    /*
    push(q,100,1);
    push(q,200,3);
    push(q,300,2);
    */
    inputData(q);
    int v, p;
    
    while(pop(q,v,p)){
        cout<<"Valor: "<<v<<" con prioridad: "<<p<< " Eliminado" << endl;
    }

    return 0;
}