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
    int pokaz(int x, int y);
    matrix& dowroc(void);
    matrix& losuj(void);
    matrix& losuj(int x);

    friend std::ostream& operator<<(std::ostream& o, matrix& m);
};