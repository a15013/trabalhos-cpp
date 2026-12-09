#include <iostream>
#include <list>

using namespace std;

int recebeNumeros (int n1, int n2);

int main () {

    int nmr1, nmr2;

    cout << "Diga-me dois numeros. ";
    cout << "\nPrimeiro numero: ";
    cin >> nmr1;
    cout << "\nSegundo numero: ";
    cin >> nmr2;

    recebeNumeros(nmr1, nmr2);

    
    
    return 0;
}

int recebeNumeros (int n1, int n2) {

    list <int> numeros;
    int resultado = 0;

    if (n1 > 0 && n2 > 0) {
        for (int i = n1; i <= n2; i++) {
        numeros.push_back(i);
        i += 1;
        resultado += (i - 1);
    }
    for (int nums : numeros) {
        cout << nums;
        cout << " ";
    }

    }
    else if (n1 < 0 && n2 < 0) {
        for (int j = n1; j <= n2; j++) {
            numeros.push_back(j);
            j += 1;
            resultado += (j - 1);
        }
    }
    cout << "\nA soma dos numeros intermetentes e: " << resultado;

    return 0;
}