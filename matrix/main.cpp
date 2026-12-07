#include <iostream>
#include <stdexcept>
#include "matrix.h"

int main() {
    // 1. Test konstruktora domyślnego i alokuj
    matrix A;
    A.alokuj(3);
    A.wstaw(0, 0, 5).wstaw(1, 1, 8).wstaw(2, 2, 3);
    std::cout << "Macierz A:\n" << A << "\n";

    // 2. Test konstruktora z tablicą
    int tab[4] = { 1, 2, 3, 4 };
    matrix B(2, tab);
    std::cout << "Macierz B:\n" << B << "\n";

    // 3. Test konstruktora kopiującego
    matrix C(B);
    std::cout << "Macierz C (kopia B):\n" << C << "\n";

    std::cout << "Element B(1, 0) = " << B.pokaz(1, 0) << "\n";

    // Test losuj() - wypełnia wszystkie elementy cyframi od 0 do 9
    matrix D(3);
    D.losuj();
    std::cout << "Macierz D po losuj() (wszystkie elementy):\n" << D << "\n";

    // Test losuj(x) - zmienia x losowych elementów
    std::cout << "Macierz B przed losuj(2):\n" << B << "\n";
    B.losuj(2);
    std::cout << "Macierz B po losuj(2) (dwa losowe elementy):\n" << B << "\n";

    matrix E(3);
    E.nad_przekatna();
    std::cout << "Macierz E po nad_przekatna():\n" << E << "\n";

    matrix F(4);
    F.szachownica();
    std::cout << "Macierz F po szachownica():\n" << F << "\n";

    int dane_g[4] = { 1, 2, 3, 4 };
    int dane_h[4] = { 5, 6, 7, 8 };
    matrix G(2, dane_g);
    matrix H(2, dane_h);
    G + H;
    std::cout << "Macierz G po G + H:\n" << G << "\n";

    G * 2;
    std::cout << "Macierz G po G * 2:\n" << G << "\n";
    matrix I = 10 - G;
    std::cout << "Macierz I po 10 - G:\n" << I << "\n";

    matrix duza_a(30);
    matrix duza_b(30);
    for (int i = 0; i < 30; i++) {
        duza_a.wstaw(i, i, 2);
        duza_b.wstaw(i, i, 3);
    }
    duza_a * duza_b;
    if (duza_a.pokaz(0, 0) != 6 || duza_a.pokaz(29, 29) != 6 || duza_a.pokaz(0, 1) != 0) {
        std::cerr << "Blad testu mnozenia macierzy 30x30.\n";
        return 1;
    }
    std::cout << "Test mnozenia macierzy 30x30 zakonczony powodzeniem.\n";

    matrix niezgodny_rozmiar(29);
    try {
        duza_a * niezgodny_rozmiar;
        std::cerr << "Blad: mnozenie macierzy o roznych rozmiarach nie zostalo zablokowane.\n";
        return 1;
    }
    catch (const std::invalid_argument& blad) {
        std::cout << "Zabezpieczenie roznych rozmiarow: " << blad.what() << "\n";
    }

    return 0;
}