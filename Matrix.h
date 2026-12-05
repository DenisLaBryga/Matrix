/**
 * @file Matrix.h
 * @brief Deklaracja klasy matrix obslugujacej kwadratowe macierze liczb calkowitych.
 */

#pragma once

#include <iostream>
#include <memory>

using namespace std;

 /**
  * @class matrix
  * @brief Klasa reprezentujaca kwadratowa macierz (n x n) przechowywana w pamieci dynamicznej.
  */
class matrix {
private:
    unique_ptr<int[]> dane; ///< Wskaznik na dynamiczna tablice 1D przechowujaca elementy macierzy.
    int n;                       ///< Aktualny wymiar logiczny macierzy (n x n).
    int pojemnosc;               ///< Faktyczna liczba zaalokowanych elementow w buforze.

public:
    /**
     * @brief Konstruktor domyslny bez alokacji pamieci.
     */
    matrix(void);

    /**
     * @brief Konstruktor alokujacy kwadratowa macierz o wymiarach n x n wypelniona zerami.
     * @param n Wymiar macierzy.
     */
    matrix(int n);

    /**
     * @brief Konstruktor alokujacy pamiec i przepisujacy dane z tablicy jednowymiarowej.
     * @param n Wymiar macierzy (n x n).
     * @param t Wskaznik na tablice zrodlowa o rozmiarze co najmniej n * n.
     */
    matrix(int n, int* t);


    /**
     * @brief Konstruktor kopiujacy.
     * @param m Macierz zrodlowa do skopiowania.
     */
    matrix(matrix& m);

    /**
     * @brief Konstruktor przenoszacy (wymagany do bezpiecznego zwracania obiektow przez wartosc).
     * @param m Tymczasowa macierz zrodlowa.
     */
    matrix(matrix&& m) noexcept;

    /**
     * @brief Operator przypisania kopiujacego.
     * @param m Macierz zrodlowa.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator=(const matrix& m);

    /**
     * @brief Operator przypisania przenoszacego.
     * @param m Tymczasowa macierz zrodlowa.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator=(matrix&& m) noexcept;

    /**
     * @brief Destruktor klasy matrix.
     */
    ~matrix(void);

    /**
     * @brief Alokuje lub dostosowuje pamiec dla macierzy n x n.
     *
     * Jesli macierz nie ma pamieci lub zaalokowany bufor jest mniejszy niz n * n,
     * pamiec jest zwalniana i alokowana ponownie. Jesli bufor jest wiekszy lub rowny,
     * alokacja pozostaje bez zmian.
     *
     * @param n Docelowy wymiar macierzy.
     * @return Referencja do biezacego obiektu.
     */
    matrix& alokuj(int n);

    /**
     * @brief Wstawia wartosc w podany wiersz i kolumne.
     * @param x Indeks wiersza (0..n-1).
     * @param y Indeks kolumny (0..n-1).
     * @param wartosc Wartosc do wpisania.
     * @return Referencja do biezacego obiektu.
     */
    matrix& wstaw(int x, int y, int wartosc);

    /**
     * @brief Zwraca wartosc elementu na pozycji (x, y).
     * @param x Indeks wiersza (0..n-1).
     * @param y Indeks kolumny (0..n-1).
     * @return Wartosc komorki macierzy.
     */
    int pokaz(int x, int y);

    /**
     * @brief Transponuje macierz (zamienia wiersze z kolumnami).
     * @return Referencja do biezacego obiektu.
     */
    matrix& dowroc(void);

    /**
     * @brief Wypelnia cala macierz losowymi cyframi z przedzialu 0..9.
     * @return Referencja do biezacego obiektu.
     */
    matrix& losuj(void);

    /**
     * @brief Wstawia x losowych cyfr (0..9) w losowe miejsca macierzy.
     * @param x Liczba losowanych cyfr.
     * @return Referencja do biezacego obiektu.
     */
    matrix& losuj(int x);

    /**
     * @brief Wpisuje dane z tablicy na glowna przekatna, pozostale elementy zeruje.
     * @param t Wskaznik na tablice o rozmiarze co najmniej n.
     * @return Referencja do biezacego obiektu.
     */
    matrix& diagonalna(int* t);

    /**
     * @brief Wpisuje dane z tablicy na przekatna przesunieta o k, pozostale elementy zeruje.
     * @param k Przesuniecie: 0 - glowna przekatna, k > 0 - w gore, k < 0 - w dol.
     * @param t Wskaznik na tablice z danymi o rozmiarze co najmniej n - |k|.
     * @return Referencja do biezacego obiektu.
     */
    matrix& diagonalna_k(int k, int* t);

    /**
     * @brief Przepisuje dane z tablicy do wskazanej kolumny.
     * @param x Indeks kolumny (0..n-1).
     * @param t Wskaznik na tablice o rozmiarze co najmniej n.
     * @return Referencja do biezacego obiektu.
     */
    matrix& kolumna(int x, int* t);

    /**
     * @brief Przepisuje dane z tablicy do wskazanego wiersza.
     * @param y Indeks wiersza (0..n-1).
     * @param t Wskaznik na tablice o rozmiarze co najmniej n.
     * @return Referencja do biezacego obiektu.
     */
    matrix& wiersz(int y, int* t);

    /**
     * @brief Wypelnia macierz jedynkami na glownej przekatnej oraz zerami poza nia.
     * @return Referencja do biezacego obiektu.
     */
    matrix& przekatna(void);

    /**
     * @brief Wypelnia macierz jedynkami pod glowna przekatna oraz zerami na niej i nad nia.
     * @return Referencja do biezacego obiektu.
     */
    matrix& pod_przekatna(void);

    /**
     * @brief Wypelnia macierz jedynkami nad glowna przekatna oraz zerami na niej i pod nia.
     * @return Referencja do biezacego obiektu.
     */
    matrix& nad_przekatna(void);

    /**
     * @brief Wypelnia macierz wzorem szachownicy (0 i 1, zaczynajac od 0 w lewym gornym rogu).
     * @return Referencja do biezacego obiektu.
     */
    matrix& szachownica(void);

    /**
     * @brief Dodaje macierz m do biezacej macierzy (A + B).
     * @param m Druga macierz o takim samym rozmiarze.
     * @return Referencja do zmodyfikowanej biezacej macierzy.
     */
    matrix& operator+(matrix& m);

    /**
     * @brief Mnozy biezaca macierz przez macierz m (A * B).
     * @param m Druga macierz o takim samym rozmiarze.
     * @return Referencja do zmodyfikowanej biezacej macierzy.
     */
    matrix& operator*(matrix& m);

    /**
     * @brief Dodaje liczbe calkowita do kazdego elementu macierzy (A + int).
     * @param a Wartosc dodawana.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator+(int a);

    /**
     * @brief Mnozy kazdy element macierzy przez liczbe calkowita (A * int).
     * @param a Mnoznik.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator*(int a);

    /**
     * @brief Odejmuje liczbe calkowita od kazdego elementu macierzy (A - int).
     * @param a Odjemnik.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator-(int a);

    /**
     * @brief Dodaje liczbe calkowita do macierzy z lewej strony (int + A).
     * @param a Skladnik calkowity.
     * @param m Macierz.
     * @return Nowy obiekt macierzy bedacy wynikiem dzialania.
     */
    friend matrix operator+(int a, matrix& m);

    /**
     * @brief Mnozy liczbe calkowita przez macierz z lewej strony (int * A).
     * @param a Mnoznik calkowity.
     * @param m Macierz.
     * @return Nowy obiekt macierzy bedacy wynikiem dzialania.
     */
    friend matrix operator*(int a, matrix& m);

    /**
     * @brief Odejmuje elementy macierzy od liczby calkowitej (int - A).
     * @param a Odjemna calkowita.
     * @param m Macierz.
     * @return Nowy obiekt macierzy bedacy wynikiem dzialania.
     */
    friend matrix operator-(int a, matrix& m);

    /**
     * @brief Postfiksowy operator inkrementacji zwiekszajacy kazdy element o 1 (A++).
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator++(int);

    /**
     * @brief Postfiksowy operator dekrementacji zmniejszajacy kazdy element o 1 (A--).
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator--(int);

    /**
     * @brief Zwieksza kazdy element macierzy o wartosc a.
     * @param a Wartosc dodawana.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator+=(int a);

    /**
     * @brief Zmniejsza kazdy element macierzy o wartosc a.
     * @param a Wartosc odejmowana.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator-=(int a);

    /**
     * @brief Mnozy kazdy element macierzy przez wartosc a.
     * @param a Mnoznik.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator*=(int a);

    /**
     * @brief Zwieksza kazdy element macierzy o czesc calkowita podanej liczby zmiennoprzecinkowej.
     * @param val Liczba typu double.
     * @return Referencja do biezacego obiektu.
     */
    matrix& operator()(double val);

    /**
     * @brief Wypisuje zawartosc macierzy do strumienia wyjsciowego.
     * @param o Strumien wyjsciowy.
     * @param m Macierz do wypisania.
     * @return Referencja do strumienia wyjsciowego.
     */
    friend std::ostream& operator<<(ostream& o, matrix& m);

    /**
     * @brief Sprawdza, czy kazdy element biezacej macierzy jest rowny odpowiadajacemu elementowi macierzy m.
     * @param m Macierz porownywana.
     * @return true jesli wymiary i wszystkie elementy sa rowne, w przeciwnym razie false.
     */
    bool operator==(const matrix& m);

    /**
     * @brief Sprawdza, czy kazdy element biezacej macierzy jest ostro wiekszy od elementu macierzy m.
     * @param m Macierz porownywana.
     * @return true jesli wszystkie elementy spelniaja nierownosc A(i,j) > B(i,j), w przeciwnym razie false.
     */
    bool operator>(const matrix& m);

    /**
     * @brief Sprawdza, czy kazdy element biezacej macierzy jest ostro mniejszy od elementu macierzy m.
     * @param m Macierz porownywana.
     * @return true jesli wszystkie elementy spelniaja nierownosc A(i,j) < B(i,j), w przeciwnym razie false.
     */
    bool operator<(const matrix& m);
};