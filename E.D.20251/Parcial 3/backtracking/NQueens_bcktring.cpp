#include <iostream>

using namespace std;

const int N = 8;
int tablero[N];

bool esSeguro(int fila, int columna){
    for(int i = 0; i < fila; i++){
        if(tablero[i] == columna || tablero[i] - i == columna - fila || tablero[i] + i == columna + fila){
            return false;
        }
    }
    return true;
}

void resolverReina(int fila){
    if(fila == N){
        for(int i = 0; i < N ; i++){
            cout << tablero[i] << " ";
        }
        cout << endl;
        return;
    }

    for (int col = 0; col < N; col++){
        if(esSeguro(fila,col)){
            tablero[fila] = col;
            resolverReina(fila + 1);
        }
    }
}

int main(){
    resolverReina(0);
    return 0;
}


