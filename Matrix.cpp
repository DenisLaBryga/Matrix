#include "Matrix.h"
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;

matrix::matrix(void)
    : n(0), pojemnosc(0), dane(nullptr){}

matrix::matrix(int n)
    : n(0), pojemnosc(0), dane(nullptr)
{
    alokuj(n);
    // Wypelnienie zerami
    if (pojemnosc > 0) {
        memset(dane.get(), 0, pojemnosc * sizeof(int));
    }
}

matrix::matrix(int n, int* t)
    : n(0), pojemnosc(0), dane(nullptr)
{
    alokuj(n);
    if (pojemnosc > 0 && t != nullptr) {
        memcpy(dane.get(), t, pojemnosc * sizeof(int));
    }
}

matrix::matrix(matrix& m)
    : n(0), pojemnosc(0), dane(nullptr)
{
    alokuj(m.n);
    if (pojemnosc > 0 && m.dane != nullptr) {
        memcpy(dane.get(), m.dane.get(), pojemnosc * sizeof(int));
    }
}

matrix::matrix(matrix&& m) noexcept
    : n(m.n), pojemnosc(m.pojemnosc), dane(move(m.dane))
{
    m.n = 0;
    m.pojemnosc = 0;
}

matrix::~matrix(void)
{
    // unique_ptr automatycznie zwalnia pamiec
}