#ifndef SQUAREMATRIX_H
#define SQUAREMATRIX_H

#include "Matrix.h"

class SquareMatrix : public Matrix
{
    public:
        // Конструкторы
        SquareMatrix();  // Конструктор по умолчанию (2x2)
        SquareMatrix(int n);  // Конструктор с размером n x n
        ~SquareMatrix();  // Деструктор
        
        // Оператор присваивания
        SquareMatrix& operator=(const SquareMatrix& other);
        
        // Методы
        int determinant() const;  // Вычисление определителя
        bool isSymmetric() const;  // Проверка на симметричность
        SquareMatrix power(int exponent) const;  // Возведение в степень
};

#endif