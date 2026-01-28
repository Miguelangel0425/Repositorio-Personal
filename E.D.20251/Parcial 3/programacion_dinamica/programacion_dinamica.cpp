/*int dp[n + 1];
    dp[0] = caso_base;
    
    for (int i = 2; i <= n; i++) {
        dp[i] = cobinacion(dp[i - 1], dp[i - 2]);   
    }
    
    return dp[n];
}*/

#include <iostream>
#include <vector>

using namespace std;
int fibonacci(int n){
    if (n == 0) return 0;
    if (n == 1) return 1;
        return fibonacci(n-1) + fibonacci (n-2);
}

int fibonacci_dinamico(int n){
    if (n == 0) return 0;
    if (n == 1) return 1;

    vector<long long> dp(n+1);
    dp[0] = 0;
    dp[1] = 1;

    for (int i = 2; i<= n; i++){
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    return dp[n];
}

int main(){
    int n;
    cout << "Ingrese un numero: ";
    cin >> n;

    cout <<"Fibonacci de" << n << " es: " << fibonacci_dinamico(n) << endl;
    return 0;
}


