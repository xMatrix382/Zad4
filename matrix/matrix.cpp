#include "matrix.h"

// Konstruktor domyślny bez alokacji pamięci
matrix::matrix(void) : n(0), pojemnosc(0), dane(nullptr) {}

// Konstruktor alokujący macierz n x n
matrix::matrix(int n) : n(0), pojemnosc(0), dane(nullptr) {
    alokuj(n);
}

// Konstruktor alokujący pamięć i przepisujący dane z tablicy t
matrix::matrix(int n, int* t) : n(0), pojemnosc(0), dane(nullptr) {
    alokuj(n);
    if (t != nullptr && n > 0) {
        for (int i = 0; i < n * n; i++) {
            dane[i] = t[i];
        }
    }
}

// Konstruktor kopiujący
matrix::matrix(matrix& m) : n(0), pojemnosc(0), dane(nullptr) {
    if (m.n > 0 && m.dane != nullptr) {
        alokuj(m.n);
        for (int i = 0; i < n * n; i++) {
            dane[i] = m.dane[i];
        }
    }
}

// Destruktor (unique_ptr sam zwalnia pamięć, zerujemy tylko pola)
matrix::~matrix(void) {
    dane.reset();
    n = 0;
    pojemnosc = 0;
}

// Alokacja
matrix& matrix::alokuj(int nowy_n) {
    if (nowy_n <= 0) return *this;

    int potrzebna_pamiec = nowy_n * nowy_n;

    if (dane == nullptr) {
        dane = std::make_unique<int[]>(potrzebna_pamiec);
        pojemnosc = potrzebna_pamiec;
        n = nowy_n;
        for (int i = 0; i < pojemnosc; i++) dane[i] = 0;
    }
    else if (pojemnosc < potrzebna_pamiec) {
        // Pamięci jest za mało -> zwalniamy i alokujemy ponownie
        dane.reset();
        dane = std::make_unique<int[]>(potrzebna_pamiec);
        pojemnosc = potrzebna_pamiec;
        n = nowy_n;
        for (int i = 0; i < pojemnosc; i++) dane[i] = 0;
    }
    else {
        // Pamięci jest tyle samo lub więcej -> zostawiamy alokację bez zmian
        n = nowy_n;
    }

    return *this;
}

// Wstawia wartość do wiersza x i kolumny y
matrix& matrix::wstaw(int x, int y, int wartosc) {
    if (dane != nullptr && x >= 0 && x < n && y >= 0 && y < n) {
        dane[x * n + y] = wartosc;
    }
    return *this;
}

// Ustawia wartości z tablicy na przekątnej, a pozostałe elementy zeruje
matrix& matrix::diagonalna(int* t) {
    if (dane != nullptr && t != nullptr) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dane[i * n + j] = (i == j) ? t[i] : 0;
            }
        }
    }
    return *this;
}

// Ustawia wartości z tablicy na przekątnej przesuniętej o k
matrix& matrix::diagonalna_k(int k, int* t) {
    if (dane != nullptr && t != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i] = 0;
        }

        if (k > -n && k < n) {
            int pierwszy_wiersz = (k < 0) ? -k : 0;
            int koniec_wiersza = (k > 0) ? n - k : n;
            int indeks_t = 0;

            for (int i = pierwszy_wiersz; i < koniec_wiersza; i++) {
                int j = i + k;
                dane[i * n + j] = t[indeks_t++];
            }
        }
    }
    return *this;
}

// Przepisuje wartości z tablicy do wskazanej kolumny
matrix& matrix::kolumna(int x, int* t) {
    if (dane != nullptr && t != nullptr && x >= 0 && x < n) {
        for (int i = 0; i < n; i++) {
            dane[i * n + x] = t[i];
        }
    }
    return *this;
}

matrix& matrix::operator++(int) {
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i]++;
        }
    }
    return *this;
}

matrix& matrix::operator--(int) {
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i]--;
        }
    }
    return *this;
}

matrix& matrix::operator+=(int a) {
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i] += a;
        }
    }
    return *this;
}

matrix& matrix::operator-=(int a) {
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i] -= a;
        }
    }
    return *this;
}

matrix& matrix::operator*=(int a) {
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i] *= a;
        }
    }
    return *this;
}

matrix& matrix::operator()(double a) {
    int czesc_calkowita = static_cast<int>(a);
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i] += czesc_calkowita;
        }
    }
    return *this;
}

bool matrix::operator==(const matrix& m) const {
    if (n != m.n) {
        return false;
    }
    if (dane == nullptr || m.dane == nullptr) {
        return dane == nullptr && m.dane == nullptr;
    }
    for (int i = 0; i < n * n; i++) {
        if (dane[i] != m.dane[i]) {
            return false;
        }
    }
    return true;
}

bool matrix::operator>(const matrix& m) const {
    if (n != m.n || n <= 0 || dane == nullptr || m.dane == nullptr) {
        return false;
    }
    for (int i = 0; i < n * n; i++) {
        if (dane[i] <= m.dane[i]) {
            return false;
        }
    }
    return true;
}

bool matrix::operator<(const matrix& m) const {
    if (n != m.n || n <= 0 || dane == nullptr || m.dane == nullptr) {
        return false;
    }
    for (int i = 0; i < n * n; i++) {
        if (dane[i] >= m.dane[i]) {
            return false;
        }
    }
    return true;
}

// Zwraca wartość elementu (x, y)
int matrix::pokaz(int x, int y) {
    if (dane != nullptr && x >= 0 && x < n && y >= 0 && y < n) {
        return dane[x * n + y];
    }
    return 0;
}

// Wypisanie macierzy na ekran
std::ostream& operator<<(std::ostream& o, matrix& m) {
    if (m.dane == nullptr || m.n <= 0) {
        o << "Macierz pusta\n";
        return o;
    }

    for (int i = 0; i < m.n; i++) {
        for (int j = 0; j < m.n; j++) {
            o << m.dane[i * m.n + j] << "\t";
        }
        o << "\n";
    }
    return o;
}