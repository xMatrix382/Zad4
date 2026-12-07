/**
 * @file matrix.h
 * @brief Deklaracje klasy i funkcji operujacych na macierzach.
 */

#pragma once
#include <iostream>
#include <memory>

/**
 * @brief Reprezentuje kwadratowa macierz liczb cakowitych.
 *
 * Elementy sa przechowywane w ukadzie wierszowym. Metody zwracajace
 * `matrix&` zazwyczaj modyfikuja biezacy obiekt i umozliwiaja aczenie wywoan.
 */
class matrix {
private:
    int n;                          
    int pojemnosc;                  
    std::unique_ptr<int[]> dane;    

public:
    /** @brief Tworzy pusta macierz bez alokowania pamieci. */
    matrix(void);

    /**
     * @brief Tworzy macierz kwadratowa o wymiarach @p n  @p n.
     * @param n Liczba wierszy i kolumn; wartosc niedodatnia pozostawia macierz pusta.
     */
    matrix(int n);

    /**
     * @brief Tworzy macierz i kopiuje do niej @p n  @p n elementow z tablicy.
     * @param n Liczba wierszy i kolumn.
     * @param t Tablica zawierajaca co najmniej @p n  @p n elementow; wskaznik null
     *          pozostawia elementy macierzy zainicjalizowane zerami.
     */
    matrix(int n, int* t);

    /** @brief Tworzy niezalezna kopie macierzy @p m. */
    matrix(const matrix& m);

    /** @brief Zwalnia pamiec zajmowana przez macierz. */
    ~matrix(void);

    /**
     * @brief Alokuje lub zmienia wymiar macierzy na @p n  @p n.
     * @param n Nowa liczba wierszy i kolumn; wartosc niedodatnia nie zmienia obiektu.
     * @return Referencja do tej macierzy.
     */
    matrix& alokuj(int n);

    /**
     * @brief Ustawia wartosc pojedynczego elementu.
     * @param x Indeks wiersza, liczony od zera.
     * @param y Indeks kolumny, liczony od zera.
     * @param wartosc Wartosc do zapisania.
     * @return Referencja do tej macierzy.
     */
    matrix& wstaw(int x, int y, int wartosc);

    /**
     * @brief Kopiuje wartosci z tablicy do wskazanego wiersza.
     * @param y Indeks wiersza, liczony od zera.
     * @param t Tablica zawierajaca co najmniej @c n elementow.
     * @return Referencja do tej macierzy.
     */
    matrix& wiersz(int y, int* t);

    /** @brief Ustawia jedynki na przekatnej gownej, a pozostae elementy zeruje. */
    matrix& przekatna(void);

    /** @brief Ustawia jedynki nad przekatna gowna, a pozostae elementy zeruje. */
    matrix& nad_przekatna(void);

    /** @brief Ustawia jedynki pod przekatna gowna, a pozostae elementy zeruje. */
    matrix& pod_przekatna(void);

    /** @brief Wypenia macierz naprzemiennie zerami i jedynkami, zaczynajac od zera. */
    matrix& szachownica(void);

    /**
     * @brief Ustawia wartosci z tablicy na przekatnej gownej, a pozostae zeruje.
     * @param t Tablica zawierajaca co najmniej @c n wartosci.
     * @return Referencja do tej macierzy.
     */
    matrix& diagonalna(int* t);

    /**
     * @brief Ustawia wartosci z tablicy na przekatnej przesunietej o @p k.
     * @param k Przesuniecie przekatnej wzgledem gownej: dodatnie w prawo,
     *          ujemne w lewo, zero oznacza przekatna gowna.
     * @param t Tablica zawierajaca co najmniej @c n - abs(@p k) wartosci,
     *          gdy @p k miesci sie w zakresie macierzy.
     * @return Referencja do tej macierzy.
     */
    matrix& diagonalna_k(int k, int* t);

    /**
     * @brief Kopiuje wartosci z tablicy do wskazanej kolumny.
     * @param x Indeks kolumny, liczony od zera.
     * @param t Tablica zawierajaca co najmniej @c n elementow.
     * @return Referencja do tej macierzy.
     */
    matrix& kolumna(int x, int* t);

    /** @brief Zwieksza kazdy element macierzy o jeden. */
    matrix& operator++(int);

    /** @brief Zmniejsza kazdy element macierzy o jeden. */
    matrix& operator--(int);

    /** @brief Dodaje @p a do kazdego elementu macierzy. */
    matrix& operator+=(int a);

    /** @brief Odejmuje @p a od kazdego elementu macierzy. */
    matrix& operator-=(int a);

    /** @brief Mnozy kazdy element macierzy przez @p a. */
    matrix& operator*=(int a);

    /**
     * @brief Dodaje czesc cakowita @p a do kazdego elementu macierzy.
     * @param a Liczba, ktorej czesc cakowita jest dodawana.
     * @return Referencja do tej macierzy.
     */
    matrix& operator()(double a);

    /**
     * @brief Sprawdza, czy macierze maja ten sam wymiar i identyczne elementy.
     * @param m Macierz porownywana.
     * @return @c true, jesli macierze sa rowne; w przeciwnym razie @c false.
     */
    bool operator==(const matrix& m) const;

    /**
     * @brief Sprawdza, czy kazdy element tej macierzy jest wiekszy od odpowiadajacego mu elementu @p m.
     * @param m Macierz porownywana o takim samym wymiarze.
     * @return @c true, jesli warunek zachodzi dla wszystkich elementow; w przeciwnym razie @c false.
     */
    bool operator>(const matrix& m) const;

    /**
     * @brief Sprawdza, czy kazdy element tej macierzy jest mniejszy od odpowiadajacego mu elementu @p m.
     * @param m Macierz porownywana o takim samym wymiarze.
     * @return @c true, jesli warunek zachodzi dla wszystkich elementow; w przeciwnym razie @c false.
     */
    bool operator<(const matrix& m) const;

    /**
     * @brief Zwraca wartosc wskazanego elementu.
     * @param x Indeks wiersza, liczony od zera.
     * @param y Indeks kolumny, liczony od zera.
     * @return Wartosc elementu lub zero, jesli indeksy sa poza zakresem albo macierz jest pusta.
     */
    int pokaz(int x, int y);

    /** @brief Transponuje macierz, zamieniajac wiersze z kolumnami. */
    matrix& dowroc(void);

    /** @brief Wypenia wszystkie elementy losowymi cyframi z zakresu 09. */
    matrix& losuj(void);

    /**
     * @brief Wpisuje losowe cyfry do wybranej liczby roznych elementow.
     * @param x Maksymalna liczba elementow do zmiany; wartosc wieksza od liczby
     *          elementow macierzy jest ograniczana do tej liczby.
     * @return Referencja do tej macierzy.
     */
    matrix& losuj(int x);

    /**
     * @brief Dodaje element po elemencie macierz @p m do tej macierzy.
     * @param m Macierz o takim samym wymiarze; przy roznych wymiarach operacja nic nie zmienia.
     * @return Referencja do tej macierzy.
     */
    matrix& operator+(matrix& m);

    /**
     * @brief Mnozy te macierz przez macierz @p m.
     * @param m Macierz o takim samym wymiarze.
     * @return Referencja do tej macierzy, zawierajacej wynik mnozenia.
     * @throws std::invalid_argument Gdy macierze maja rozne wymiary.
     * @throws std::logic_error Gdy co najmniej jedna macierz jest pusta.
     */
    matrix& operator*(matrix& m);

    /** @brief Dodaje @p a do kazdego elementu tej macierzy. */
    matrix& operator+(int a);

    /** @brief Mnozy kazdy element tej macierzy przez @p a. */
    matrix& operator*(int a);

    /** @brief Odejmuje @p a od kazdego elementu tej macierzy. */
    matrix& operator-(int a);

    /**
     * @brief Dodaje skalar @p a do kazdego elementu macierzy @p m i zwraca nowa macierz.
     * @param a Skadnik skalarny.
     * @param m Macierz, ktorej elementy zostana skopiowane przed wykonaniem dziaania.
     * @return Nowa macierz bedaca wynikiem dziaania.
     */
    friend matrix operator+(int a, matrix& m);

    /**
     * @brief Mnozy kazdy element macierzy @p m przez skalar @p a i zwraca nowa macierz.
     * @param a Mnoznik.
     * @param m Macierz, ktorej elementy zostana skopiowane przed wykonaniem dziaania.
     * @return Nowa macierz bedaca wynikiem dziaania.
     */
    friend matrix operator*(int a, matrix& m);

    /**
     * @brief Odejmuje kazdy element macierzy @p m od skalara @p a.
     * @param a Odjemna.
     * @param m Macierz, ktorej elementy zostana skopiowane przed wykonaniem dziaania.
     * @return Nowa macierz, ktorej elementy wynosza @p a minus odpowiednie elementy @p m.
     */
    friend matrix operator-(int a, matrix& m);

    /**
     * @brief Zapisuje macierz do strumienia wyjsciowego.
     * @param o Strumien wyjsciowy.
     * @param m Macierz do zapisania.
     * @return Referencja do strumienia @p o.
     */

    friend std::ostream& operator<<(std::ostream& o, matrix& m);
};