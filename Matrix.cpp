#include "Matrix.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

matrix::matrix(void)
    : dane(nullptr), n(0), pojemnosc(0) {
}

matrix::matrix(int n)
    : dane(nullptr), n(0), pojemnosc(0)
{
    alokuj(n);
    // Wypelnienie zerami
    if (pojemnosc > 0) {
        fill(dane.get(), dane.get() + pojemnosc, 0);
    }
}

matrix::matrix(int n, int* t)
    : dane(nullptr), n(0), pojemnosc(0)
{
    alokuj(n);
    if (pojemnosc > 0 && t != nullptr) {
        copy_n(t, pojemnosc, dane.get());
    }
}

matrix::matrix(matrix& m)
    : dane(nullptr), n(0), pojemnosc(0)
{
    if (m.n > 0) {
        alokuj(m.n);
        if (pojemnosc > 0 && m.dane != nullptr) {
            copy_n(m.dane.get(), pojemnosc, dane.get());
        }
    }
}

matrix::matrix(matrix&& m) noexcept
    : dane(move(m.dane)), n(m.n), pojemnosc(m.pojemnosc)
{
    m.n = 0;
    m.pojemnosc = 0;
}

matrix::~matrix(void)
{
    // unique_ptr automatycznie zwalnia pamiec
}

matrix& matrix::alokuj(int n) {
    if (n <= 0) {
        throw invalid_argument("Wymiar macierzy musi byc liczba dodatnia.");
    }
    int wymagane = n * n;
    if (!dane || pojemnosc < wymagane) {
        dane.reset();
        dane = make_unique<int[]>(wymagane);
        pojemnosc = wymagane;
    }
    else {
        fill_n(dane.get(), wymagane, 0);
    }
    this->n = n;
    return *this;
}

matrix& matrix::operator=(const matrix& m) {
    if (this == &m) {
        return *this;
    }
    if (m.n > 0 && m.dane) {
        alokuj(m.n);
        copy_n(m.dane.get(), n * n, dane.get());
    }
    else {
        n = 0;
    }
    return *this;
}

matrix& matrix::operator=(matrix&& m) noexcept {
    if (this != &m) {
        dane = move(m.dane);
        n = m.n;
        pojemnosc = m.pojemnosc;
        m.n = 0;
        m.pojemnosc = 0;
    }
    return *this;
}