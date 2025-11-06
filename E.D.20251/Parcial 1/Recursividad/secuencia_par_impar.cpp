#include <iostream>

using namespace std;

class SecuenciaParImpar{
    public:
    void generarSecuencia(int n){
        if (n  == 1 ){
            cout << n << "";
            if ( n % 2 == 0){
                generarSecuencia(n/2);
            } else {
                (generarSecuencia( 3 * n + 1));
            }
        }
    };
};

int main () {
    SecuenciaParImpar spi;
    cout << "secuencia para 7: ";
    spi.generarSecuencia(7);
    cout << endl;
    return 0;
}