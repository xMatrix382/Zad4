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

    return 0;
}