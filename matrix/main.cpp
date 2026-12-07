#include <iostream>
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

    return 0;
}