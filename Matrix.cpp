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