#include <iostream>
#include <list>

using namespace std;

int main () {

    list <int> numeros;
    int multiplicacao = 1;
    int nmr;

    cout << "Diga-me um numero: ";
    cin >> nmr;

    for (int i = 1; i <= nmr; i++) {
        // cout << numeros << "\n";
        numeros.push_back(i);
        cout << i << endl;
        multiplicacao = multiplicacao * i;
    }
    if (nmr == 0) {
        multiplicacao = 0;
    }
    cout << "\nA multiplicacao de todos os numeros e : " << multiplicacao << endl;
    
    return 0;
}