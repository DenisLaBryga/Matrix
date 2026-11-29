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

};