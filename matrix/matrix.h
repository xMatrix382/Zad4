#pragma once
#include <iostream>
#include <memory>

class matrix {
private:
    int n;                          
    int pojemnosc;                  
    std::unique_ptr<int[]> dane;    

public:
    matrix(void);
    matrix(int n);
    matrix(int n, int* t);
    matrix(matrix& m);
    ~matrix(void);

    matrix& alokuj(int n);
    matrix& wstaw(int x, int y, int wartosc);
    matrix& wiersz(int y, int* t);
    matrix& przekatna(void);
    matrix& pod_przekatna(void);
    int pokaz(int x, int y);

    friend std::ostream& operator<<(std::ostream& o, matrix& m);
};