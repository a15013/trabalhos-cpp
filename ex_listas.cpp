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
        numeros.push_back(i);
        cout << i << endl;
        multiplicacao = multiplicacao * i;
    }
    if (nmr == 0) {
        multiplicacao = 0;
    }
    if (nmr < 0) {
    for (int j = -1; j >= nmr; j--) {
        multiplicacao = 1;
        multiplicacao = multiplicacao * j;
    }
    }
    cout << "\nA multiplicacao de todos os numeros e : " << multiplicacao << endl;
    
    return 0;
}