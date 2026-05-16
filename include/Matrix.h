#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>

class Matrix
{
    protected: // protected - доступно классам-наследникам (SquareMatrix)
        int** data;  // Двумерный массив для хранения элементов
        int rows;    // Количество строк
        int cols;    // Количество столбцов

    public:
        // Конструкторы и деструктор
        Matrix();               // Создаёт матрицу 2x2 с нулями
        Matrix(int r, int c);   // Создаёт матрицу rxc со случайными числами
        ~Matrix();              // Освобождает память

        // Операторы
        Matrix& operator=(const Matrix& other);      // Копирование матрицы
        bool operator==(const Matrix& other) const;  // Сравнение матриц
        Matrix operator+(const Matrix& other) const; // Сложение матриц
        Matrix operator-(const Matrix& other) const; // Вычитание матриц
        Matrix operator*(int scalar) const;          // Умножение на число
        Matrix operator*(const Matrix& other) const; // Умножение матриц

        // Дружественные операторы (имеют доступ к private/protected)
        friend std::ostream& operator<<(std::ostream& os, const Matrix& m);  // Вывод
        friend std::istream& operator>>(std::istream& is, Matrix& m);  // Ввод

        int maxElement() const;  // Находит максимальный элемент
        
        // Геттеры (для получения данных)
        int getRows() const { return rows; }
        int getCols() const { return cols; }
        int getElement(int i, int j) const { return data[i][j]; }
        
        // Сеттер (для установки значения)
        void setElement(int i, int j, int value) { data[i][j] = value; }
};

#endif