#include "matrix.h"
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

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
matrix::matrix(const matrix& m) : n(0), pojemnosc(0), dane(nullptr) {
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

// Ustawia jedynki nad przekątną główną i zera na niej oraz pod nią
matrix& matrix::nad_przekatna(void) {
    if (dane != nullptr) {
        for (int wiersz = 0; wiersz < n; wiersz++) {
            for (int kolumna = 0; kolumna < n; kolumna++) {
                dane[wiersz * n + kolumna] = (wiersz < kolumna) ? 1 : 0;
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

// Wypełnia macierz naprzemiennie zerami i jedynkami jak szachownicę
matrix& matrix::szachownica(void) {
    if (dane != nullptr) {
        for (int wiersz = 0; wiersz < n; wiersz++) {
            for (int kolumna = 0; kolumna < n; kolumna++) {
                dane[wiersz * n + kolumna] = ((wiersz + kolumna) % 2 == 0) ? 0 : 1;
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

// Zamienia wiersze z kolumnami
matrix& matrix::dowroc(void) {
    if (dane != nullptr) {
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                std::swap(dane[i * n + j], dane[j * n + i]);
            }
        }
    }
    return *this;
}

// Wypełnia macierz losowymi cyframi od 0 do 9
matrix& matrix::losuj(void) {
    if (dane != nullptr) {
        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> rozklad(0, 9);
        for (int i = 0; i < n * n; i++) {
            dane[i] = rozklad(generator);
        }
    }
    return *this;
}

// Wypełnia losowymi cyframi x różnych elementów macierzy
matrix& matrix::losuj(int x) {
    if (dane != nullptr && x > 0) {
        const int liczba_elementow = n * n;
        const int liczba_losowan = x < liczba_elementow ? x : liczba_elementow;
        std::vector<int> indeksy(liczba_elementow);
        for (int i = 0; i < liczba_elementow; i++) {
            indeksy[i] = i;
        }

        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> rozklad_cyfr(0, 9);
        for (int i = 0; i < liczba_losowan; i++) {
            std::uniform_int_distribution<int> rozklad_indeksow(i, liczba_elementow - 1);
            int wylosowany_indeks = rozklad_indeksow(generator);
            std::swap(indeksy[i], indeksy[wylosowany_indeks]);
            dane[indeksy[i]] = rozklad_cyfr(generator);
        }
    }
    return *this;
}

// Dodaje elementy macierzy m do tej macierzy
matrix& matrix::operator+(matrix& m) {
	if (dane != nullptr && m.dane != nullptr && n == m.n) {
		for (int i = 0; i < n * n; i++) {
			dane[i] += m.dane[i];
		}
	}
    return *this;
}

// Mnoży tę macierz przez macierz m
matrix& matrix::operator*(matrix& m) {
    if (n != m.n) {
        throw std::invalid_argument("Nie mozna mnozyc macierzy o roznych rozmiarach.");
    }
    if (dane == nullptr || m.dane == nullptr) {
        throw std::logic_error("Nie mozna mnozyc niezainicjalizowanej macierzy.");
    }

    std::vector<int> wynik(n * n, 0);
    for (int wiersz = 0; wiersz < n; wiersz++) {
        for (int kolumna = 0; kolumna < n; kolumna++) {
            for (int k = 0; k < n; k++) {
                wynik[wiersz * n + kolumna] += dane[wiersz * n + k] * m.dane[k * n + kolumna];
            }
        }
    }
    for (int i = 0; i < n * n; i++) {
        dane[i] = wynik[i];
    }
    return *this;
}

// Dodaje liczbę a do każdego elementu macierzy
matrix& matrix::operator+(int a) {
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i] += a;
        }
    }
    return *this;
}

// Mnoży każdy element macierzy przez liczbę a
matrix& matrix::operator*(int a) {
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i] *= a;
        }
    }
    return *this;
}

// Odejmuję liczbę a od każdego elementu macierzy
matrix& matrix::operator-(int a) {
    if (dane != nullptr) {
        for (int i = 0; i < n * n; i++) {
            dane[i] -= a;
        }
    }
    return *this;
}

// Dodaje macierz m do liczby a i zwraca nową macierz
matrix operator+(int a, matrix& m) {
    matrix wynik(m);
    wynik + a;
    return wynik;
}

// Mnoży macierz m przez liczbę a i zwraca nową macierz
matrix operator*(int a, matrix& m) {
    matrix wynik(m);
    wynik * a;
    return wynik;
}

// Odejmuje każdy element macierzy m od liczby a
matrix operator-(int a, matrix& m) {
    matrix wynik(m);
    if (wynik.dane != nullptr) {
        for (int i = 0; i < wynik.n * wynik.n; i++) {
            wynik.dane[i] = a - wynik.dane[i];
        }
    }
    return wynik;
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