#include "Matrix.h"
#include <iostream>
#include <utility>

using namespace std;

int main() {

    srand(static_cast<unsigned int>(time(nullptr)));

    matrix m1;                 // domyœlny
    m1.alokuj(5);              // alokacja 5x5
    m1.alokuj(2);              // zmniejszenie (pojemnoœæ powinna zostaæ 25)

    int tab[4] = { 1, 2, 3, 4 };
    matrix m2(2, tab);         // z tablicy
    matrix m3(m2);             // kopiuj¹cy

    m1 = m2;                   // przypisanie kopiuj¹ce 
    matrix m4(move(m3));  // przenosz¹cy
    m1 = move(m4);        // przypisanie przenosz¹ce

    cout << "Skompilowano i wykonano bez bledu.\n";
    return 0;
}