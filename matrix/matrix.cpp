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

// Przepisuje dane z tablicy t do wiersza y
matrix& matrix::wiersz(int y, int* t) {
    if (dane != nullptr && t != nullptr && y >= 0 && y < n) {
        for (int kolumna = 0; kolumna < n; kolumna++) {
            dane[y * n + kolumna] = t[kolumna];
        }
    }
    return *this;
}

// Ustawia jedynki na przekątnej głównej i zera poza nią
matrix& matrix::przekatna(void) {
    if (dane != nullptr) {
        for (int wiersz = 0; wiersz < n; wiersz++) {
            for (int kolumna = 0; kolumna < n; kolumna++) {
                dane[wiersz * n + kolumna] = (wiersz == kolumna) ? 1 : 0;
            }
        }
    }
    return *this;
}

// Ustawia jedynki poniżej przekątnej głównej i zera na niej oraz nad nią
matrix& matrix::pod_przekatna(void) {
    if (dane != nullptr) {
        for (int wiersz = 0; wiersz < n; wiersz++) {
            for (int kolumna = 0; kolumna < n; kolumna++) {
                dane[wiersz * n + kolumna] = (wiersz > kolumna) ? 1 : 0;
            }
        }
    }
    return *this;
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