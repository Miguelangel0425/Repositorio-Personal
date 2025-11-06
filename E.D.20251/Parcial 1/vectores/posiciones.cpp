#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

int main(){
    vector<int> valores = {10, 20, 30, 40 ,50};

    try
    {
        for(int i = 1; i <= valores.size();i++){
            cout << "Elemento en " << i << ":" << valores.at(i) << endl;
        }
    }
    catch(const std::out_of_range& e)
    {
        cout << "Error: Intentaste acceder a una poscion inexistente" << endl;
    }
    
    return 0;
}