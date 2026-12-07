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
    matrix(const matrix& m);
    ~matrix(void);

    matrix& alokuj(int n);
    matrix& wstaw(int x, int y, int wartosc);
    matrix& wiersz(int y, int* t);
    matrix& przekatna(void);
    matrix& nad_przekatna(void);
    matrix& pod_przekatna(void);
    matrix& szachownica(void);
    matrix& diagonalna(int* t);
    matrix& diagonalna_k(int k, int* t);
    matrix& kolumna(int x, int* t);
    matrix& operator++(int);
    matrix& operator--(int);
    matrix& operator+=(int a);
    matrix& operator-=(int a);
    matrix& operator*=(int a);
    matrix& operator()(double a);
    bool operator==(const matrix& m) const;
    bool operator>(const matrix& m) const;
    bool operator<(const matrix& m) const;
    int pokaz(int x, int y);
    matrix& dowroc(void);
    matrix& losuj(void);
    matrix& losuj(int x);

    matrix& operator+(matrix& m);
    matrix& operator*(matrix& m);
    matrix& operator+(int a);
    matrix& operator*(int a);
    matrix& operator-(int a);

    friend matrix operator+(int a, matrix& m);
    friend matrix operator*(int a, matrix& m);
    friend matrix operator-(int a, matrix& m);
    friend std::ostream& operator<<(std::ostream& o, matrix& m);
};