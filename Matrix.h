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

}