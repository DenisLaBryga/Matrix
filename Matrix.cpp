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

matrix& matrix::wstaw(int x, int y, int wartosc)
{
    if (x >= 0 && x < n && y >= 0 && y < n && dane != nullptr) {
        dane[x * n + y] = wartosc;
    }
    return *this;
}

int matrix::pokaz(int x, int y)
{
    if (x >= 0 && x < n && y >= 0 && y < n && dane != nullptr) {
        return dane[x * n + y];
    }
    return 0;
}

matrix& matrix::dowroc(void)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            swap(dane[i * n + j], dane[j * n + i]);
        }
    }

    return *this;
}

matrix& matrix::losuj(void)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < pojemnosc; ++i) {
        dane[i] = rand() % 10;
    }

    return *this;
}

matrix& matrix::losuj(int x)
{
    if (dane == nullptr || n <= 0 || x <= 0) {
        return *this;
    }

    for (int i = 0; i < x; ++i) {
        int pozycja = rand() % n*n;
        dane[pozycja] = rand() % 10;
    }

    return *this;
}

matrix& matrix::diagonalna(int* t)
{
    if (dane == nullptr || n <= 0 || t == nullptr) {
        return *this;
    }

    // Zerowanie calej macierzy
    fill(dane.get(), dane.get() + pojemnosc, 0);

    // Wpisanie danych na glowna przekatna
    for (int i = 0; i < n; ++i) {
        dane[i * n + i] = t[i];
    }

    return *this;
}

matrix& matrix::diagonalna_k(int k, int* t)
{
    if (dane == nullptr || n <= 0 || t == nullptr) {
        return *this;
    }

    // Zerowanie calej macierzy
    fill(dane.get(), dane.get() + pojemnosc, 0);

    int dlugosc = n - abs(k);

    if (dlugosc <= 0) {
        return *this;
    }

    for (int i = 0; i < dlugosc; ++i) {
        int wiersz, kolumna;

        if (k >= 0) {
            // Przekatna powyzej glownej
            wiersz = i;
            kolumna = i + k;
        }
        else {
            // Przekatna ponizej glownej
            wiersz = i - k;
            kolumna = i;
        }

        dane[wiersz * n + kolumna] = t[i];
    }

    return *this;
}

matrix& matrix::kolumna(int x, int* t)
{
    if (dane == nullptr || n <= 0 || t == nullptr || x < 0 || x >= n) {
        return *this;
    }

    for (int i = 0; i < n; ++i) {
        dane[i * n + x] = t[i];
    }

    return *this;
}

matrix& matrix::wiersz(int y, int* t)
{
    if (dane == nullptr || n <= 0 || t == nullptr || y < 0 || y >= n) {
        return *this;
    }

    for (int i = 0; i < n; ++i) {
        dane[y * n + i] = t[i];
    }

    return *this;
}

matrix& matrix::przekatna(void)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            dane[i * n + j] = (i == j) ? 1 : 0;
        }
    }

    return *this;
}

matrix& matrix::pod_przekatna(void)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            dane[i * n + j] = (i > j) ? 1 : 0;
        }
    }

    return *this;
}

matrix& matrix::nad_przekatna(void)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            dane[i * n + j] = (i < j) ? 1 : 0;
        }
    }

    return *this;
}

matrix& matrix::szachownica(void)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            dane[i * n + j] = (i + j) % 2;
        }
    }

    return *this;
}

matrix& matrix::operator+(matrix& m)
{
    if (dane == nullptr || m.dane == nullptr || n != m.n) {
        return *this;
    }

    for (int i = 0; i < n*n; ++i) {
        dane[i] += m.dane[i];
    }

    return *this;
}

matrix& matrix::operator+(int a)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n*n; ++i) {
        dane[i] += a;
    }

    return *this;
}

matrix operator+(int a, matrix& m)
{
    matrix wynik(m);
    wynik + a;
    return wynik;
}

matrix& matrix::operator-(int a)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n*n; ++i) {
        dane[i] -= a;
    }

    return *this;
}

matrix operator-(int a, matrix& m)
{
    matrix wynik(m.n);

    if (m.dane != nullptr && m.n > 0) {
        for (int i = 0; i < m.n * m.n; ++i) {
            wynik.dane[i] = a - m.dane[i];
        }
    }

    return wynik;
}

matrix& matrix::operator*(matrix& m)
{
    if (dane == nullptr || m.dane == nullptr || n != m.n) {
        cerr << "Blad: niezgodne wymiary macierzy\n";
        return *this;
    }

    // Tworzymy tymczasowa macierz na wynik
    matrix wynik(n);

    // Mnozenie macierzy: C[i][j] = suma(A[i][k] * B[k][j])
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int suma = 0;
            for (int k = 0; k < n; ++k) {
                suma += dane[i * n + k] * m.dane[k * n + j];
            }
            wynik.dane[i * n + j] = suma;
        }
    }

    // Kopiujemy wynik do biezacej macierzy
    copy_n(wynik.dane.get(), n * n, dane.get());

    return *this;
}

matrix& matrix::operator*(int a)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n * n; ++i) {
        dane[i] *= a;
    }

    return *this;
}

matrix operator*(int a, matrix& m)
{
    matrix wynik(m);
    wynik* a;
    return wynik;
}

matrix& matrix::operator++(int)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n * n; ++i) {
        dane[i]++;
    }

    return *this;
}

matrix& matrix::operator--(int)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n * n; ++i) {
        dane[i]--;
    }

    return *this;
}

matrix& matrix::operator+=(int a)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n * n; ++i) {
        dane[i] += a;
    }

    return *this;
}

matrix& matrix::operator-=(int a)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n * n; ++i) {
        dane[i] -= a;
    }

    return *this;
}

matrix& matrix::operator*=(int a)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    for (int i = 0; i < n * n; ++i) {
        dane[i] *= a;
    }

    return *this;
}

matrix& matrix::operator()(double val)
{
    if (dane == nullptr || n <= 0) {
        return *this;
    }

    int czesc_calkowita = static_cast<int>(val);

    for (int i = 0; i < n * n; ++i) {
        dane[i] += czesc_calkowita;
    }

    return *this;
}

ostream& operator<<(ostream& o, matrix& m)
{
    if (m.dane == nullptr || m.n <= 0) {
        o << "Macierz pusta\n";
        return o;
    }

    for (int i = 0; i < m.n; ++i) {
        for (int j = 0; j < m.n; ++j) {
            o << m.dane[i * m.n + j] << " ";
        }
        o << "\n";
    }

    return o;
}

bool matrix::operator==(const matrix& m)
{
    if (n != m.n) {
        return false;
    }

    if (dane == nullptr && m.dane == nullptr) {
        return true;
    }

    if (dane == nullptr || m.dane == nullptr) {
        return false;
    }

    for (int i = 0; i < n * n; ++i) {
        if (dane[i] != m.dane[i]) {
            return false;
        }
    }

    return true;
}

bool matrix::operator>(const matrix& m)
{
    if (n != m.n || dane == nullptr || m.dane == nullptr) {
        return false;
    }

    for (int i = 0; i < n * n; ++i) {
        if (dane[i] <= m.dane[i]) {
            return false;
        }
    }

    return true;
}

bool matrix::operator<(const matrix& m)
{
    if (n != m.n || dane == nullptr || m.dane == nullptr) {
        return false;
    }

    for (int i = 0; i < n * n; ++i) {
        if (dane[i] >= m.dane[i]) {
            return false;
        }
    }

    return true;
}