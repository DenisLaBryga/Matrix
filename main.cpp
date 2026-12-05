#include "Matrix.h"
#include <iostream>
#include <utility>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    cout << "=== TESTY KLASY MATRIX ===\n\n";

    // ========== KONSTRUKTORY ==========
    cout << "--- Konstruktory ---\n";

    // Konstruktor domyslny
    matrix m1;
    cout << "1. Konstruktor domyslny: OK\n";

    // Konstruktor z wymiarem
    matrix m2(3);
    cout << "2. Konstruktor matrix(3):\n" << m2 << "\n";

    // Konstruktor z tablica
    int tab[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    matrix m3(3, tab);
    cout << "3. Konstruktor matrix(3, tab):\n" << m3 << "\n";

    // Konstruktor kopiujacy
    matrix m4(m3);
    cout << "4. Konstruktor kopiujacy matrix(m3):\n" << m4 << "\n";

    // Konstruktor przenoszacy
    matrix m5(move(m4));
    cout << "5. Konstruktor przenoszacy matrix(move(m4)):\n" << m5 << "\n";

    // ========== OPERATORY PRZYPISANIA ==========
    cout << "--- Operatory przypisania ---\n";

    matrix m6;
    m6 = m3;
    cout << "6. Operator przypisania kopiujacego m6 = m3:\n" << m6 << "\n";

    matrix m7;
    m7 = move(m6);
    cout << "7. Operator przypisania przenoszacego m7 = move(m6):\n" << m7 << "\n";

    // ========== METODA ALOKUJ ==========
    cout << "--- Metoda alokuj ---\n";

    matrix m8;
    m8.alokuj(4);
    cout << "8. Alokacja 4x4:\n" << m8 << "\n";

    m8.alokuj(2);
    cout << "9. Zmniejszenie do 2x2 (pojemnosc pozostaje):\n" << m8 << "\n";

    // ========== METODY WSTAW I POKAZ ==========
    cout << "--- Metody wstaw i pokaz ---\n";

    matrix m9(3);
    m9.wstaw(0, 0, 10);
    m9.wstaw(1, 1, 20);
    m9.wstaw(2, 2, 30);
    cout << "10. Po wstaw(0,0,10), wstaw(1,1,20), wstaw(2,2,30):\n" << m9 << "\n";

    cout << "11. pokaz(0,0) = " << m9.pokaz(0, 0) << "\n";
    cout << "    pokaz(1,1) = " << m9.pokaz(1, 1) << "\n";
    cout << "    pokaz(2,2) = " << m9.pokaz(2, 2) << "\n\n";

    // ========== METODA DOWROC (TRANSPOZYCJA) ==========
    cout << "--- Metoda dowroc (transpozycja) ---\n";

    matrix m10(3, tab);
    cout << "12. Przed transpozycja:\n" << m10 << "\n";
    m10.dowroc();
    cout << "13. Po transpozycji:\n" << m10 << "\n";

    // ========== METODY LOSUJ ==========
    cout << "--- Metody losuj ---\n";

    matrix m11(4);
    m11.losuj();
    cout << "14. losuj() - cala macierz losowa:\n" << m11 << "\n";

    matrix m12(4);
    m12.losuj(5);
    cout << "15. losuj(5) - 5 losowych cyfr:\n" << m12 << "\n";

    // ========== METODY DIAGONALNA ==========
    cout << "--- Metody diagonalna ---\n";

    int diag[3] = { 7, 8, 9 };
    matrix m13(3);
    m13.diagonalna(diag);
    cout << "16. diagonalna({7,8,9}):\n" << m13 << "\n";

    int diag_k[2] = { 5, 6 };
    matrix m14(3);
    m14.diagonalna_k(1, diag_k);
    cout << "17. diagonalna_k(1, {5,6}) - przekatna nad glowna:\n" << m14 << "\n";

    matrix m15(3);
    m15.diagonalna_k(-1, diag_k);
    cout << "18. diagonalna_k(-1, {5,6}) - przekatna pod glowna:\n" << m15 << "\n";

    // ========== METODY KOLUMNA I WIERSZ ==========
    cout << "--- Metody kolumna i wiersz ---\n";

    int kol[3] = { 100, 200, 300 };
    matrix m16(3);
    m16.kolumna(1, kol);
    cout << "19. kolumna(1, {100,200,300}):\n" << m16 << "\n";

    int wier[3] = { 400, 500, 600 };
    matrix m17(3);
    m17.wiersz(1, wier);
    cout << "20. wiersz(1, {400,500,600}):\n" << m17 << "\n";

    // ========== METODY WZORCOWE ==========
    cout << "--- Metody wzorcowe ---\n";

    matrix m18(4);
    m18.przekatna();
    cout << "21. przekatna() - macierz jednostkowa:\n" << m18 << "\n";

    matrix m19(4);
    m19.pod_przekatna();
    cout << "22. pod_przekatna() - trojkatna dolna:\n" << m19 << "\n";

    matrix m20(4);
    m20.nad_przekatna();
    cout << "23. nad_przekatna() - trojkatna gorna:\n" << m20 << "\n";

    matrix m21(4);
    m21.szachownica();
    cout << "24. szachownica():\n" << m21 << "\n";

    // ========== OPERATORY ARYTMETYCZNE MACIERZ + MACIERZ ==========
    cout << "--- Operatory arytmetyczne (macierz + macierz) ---\n";

    int tabA[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    int tabB[9] = { 9, 8, 7, 6, 5, 4, 3, 2, 1 };

    matrix mA(3, tabA);
    matrix mB(3, tabB);

    cout << "25. Macierz A:\n" << mA << "\n";
    cout << "26. Macierz B:\n" << mB << "\n";

    matrix mC(mA);
    mC + mB;
    cout << "27. A + B:\n" << mC << "\n";

    // ========== OPERATORY ARYTMETYCZNE MACIERZ * MACIERZ ==========
    cout << "--- Operatory arytmetyczne (macierz * macierz) ---\n";

    matrix mD(mA);
    mD* mB;
    cout << "28. A * B (mnozenie macierzy):\n" << mD << "\n";

    // ========== OPERATORY ARYTMETYCZNE MACIERZ + LICZBA ==========
    cout << "--- Operatory arytmetyczne (macierz + liczba) ---\n";

    matrix mE(mA);
    mE + 5;
    cout << "29. A + 5:\n" << mE << "\n";

    matrix mF(mA);
    mF - 2;
    cout << "30. A - 2:\n" << mF << "\n";

    matrix mG(mA);
    mG * 3;
    cout << "31. A * 3:\n" << mG << "\n";

    // ========== OPERATORY ARYTMETYCZNE LICZBA + MACIERZ ==========
    cout << "--- Operatory arytmetyczne (liczba + macierz) ---\n";

    matrix mH = 10 + mA;
    cout << "32. 10 + A:\n" << mH << "\n";

    matrix mI = 2 * mA;
    cout << "33. 2 * A:\n" << mI << "\n";

    matrix mJ = 100 - mA;
    cout << "34. 100 - A:\n" << mJ << "\n";

    // ========== OPERATORY INKREMENTACJI I DEKREMENTACJI ==========
    cout << "--- Operatory inkrementacji i dekrementacji ---\n";

    matrix mK(mA);
    mK++;
    cout << "35. A++ (inkrementacja):\n" << mK << "\n";

    matrix mL(mA);
    mL--;
    cout << "36. A-- (dekrementacja):\n" << mL << "\n";

    // ========== OPERATORY PRZYPISANIA ZLOZONEGO ==========
    cout << "--- Operatory przypisania zlozonego ---\n";

    matrix mM(mA);
    mM += 5;
    cout << "37. A += 5:\n" << mM << "\n";

    matrix mN(mA);
    mN -= 3;
    cout << "38. A -= 3:\n" << mN << "\n";

    matrix mO(mA);
    mO *= 2;
    cout << "39. A *= 2:\n" << mO << "\n";

    // ========== OPERATOR() (FUNKTOR) ==========
    cout << "--- Operator() (funktor) ---\n";

    matrix mP(mA);
    mP(7.8);
    cout << "40. A(7.8) - dodanie czesci calkowitej:\n" << mP << "\n";

    // ========== OPERATORY POROWNANIA ==========
    cout << "--- Operatory porownania ---\n";

    matrix mQ(mA);
    matrix mR(mA);
    matrix mS(mB);

    cout << "41. A == A: " << (mQ == mR ? "true" : "false") << "\n";
    cout << "42. A == B: " << (mQ == mS ? "true" : "false") << "\n";

    int tabC[9] = { 10, 10, 10, 10, 10, 10, 10, 10, 10 };
    matrix mT(3, tabC);

    cout << "43. B > A: " << (mS > mQ ? "true" : "false") << "\n";
    cout << "44. A < C (wszystkie 10): " << (mQ < mT ? "true" : "false") << "\n";
    cout << "45. C > A: " << (mT > mQ ? "true" : "false") << "\n\n";

    // ========== OPERATOR << (WYJSCIE) ==========
    cout << "--- Operator << (wyjscie) ---\n";

    cout << "46. Wypisanie macierzy A:\n" << mA << "\n";

    // ========== TEST LANCUCHOWANIA ==========
    cout << "--- Test lancuchowania operacji ---\n";

    matrix mU(3);
    mU.losuj().dowroc().wstaw(0, 0, 99);
    cout << "47. losuj().dowroc().wstaw(0,0,99):\n" << mU << "\n";

    cout << "=== KONIEC TESTOW ===\n";
    cout << "Wszystkie testy zakonczone pomyslnie!\n";

    return 0;
}