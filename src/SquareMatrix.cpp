#include "SquareMatrix.h"
#include <stdexcept>

// Конструктор по умолчанию (2x2)
SquareMatrix::SquareMatrix() : Matrix(2, 2) {}

// Конструктор с размером n x n
SquareMatrix::SquareMatrix(int n) : Matrix(n, n) {}

// Деструктор
SquareMatrix::~SquareMatrix() {}

// Оператор присваивания
SquareMatrix& SquareMatrix::operator=(const SquareMatrix& other) {
    if(this != &other) {   // проверка на самоприсваивание
        Matrix::operator=(other);   // вызываем оператор присваивания базового класса
    }
    return *this;   // возвращаем ссылку на текущий объект
}

// Вычисление определителя
int SquareMatrix::determinant() const {
    if(rows != cols) {   // проверка, что матрица квадратная
        throw std::logic_error("Определитель можно вычислить только для квадратной матрицы");
    }
    
    int n = rows;   // размер матрицы
    
    if(n == 1) return data[0][0];   // определитель матрицы 1x1 = единственному элементу
    
    if(n == 2) {   // матрица 2x2
        return data[0][0] * data[1][1] - data[0][1] * data[1][0];   // формула ad - bc
    }
    
    int det = 0;   // начальное значение определителя
    int sign = 1;   // знак алгебраического дополнения
    
    for(int j = 0; j < n; j++) {
        SquareMatrix minor(n - 1);   // создаём матрицу минора
        
        for(int mi = 0; mi < n - 1; mi++) {
            for(int mj = 0; mj < n - 1; mj++) {
                int srcRow = mi + 1;   // пропускаем строку 0
                int srcCol = (mj < j) ? mj : mj + 1;   // пропускаем столбец j
                minor.setElement(mi, mj, data[srcRow][srcCol]);   // копируем элемент в минор
            }
        }
        
        det += sign * data[0][j] * minor.determinant();   // рекурсивно вычисляем определитель минора
        sign = -sign;   // меняем знак для следующего элемента
    }
    
    return det;   // возвращаем определитель
}

// Проверка на симметричность
bool SquareMatrix::isSymmetric() const {
    if(rows != cols) return false;   // матрица должна быть квадратной
    
    for(int i = 0; i < rows; i++) {
        for(int j = i + 1; j < cols; j++) {   // сравниваем только элементы выше диагонали
            if(data[i][j] != data[j][i]) {   // если элемент не равен симметричному
                return false;   // матрица не симметрична
            }
        }
    }
    return true;   // все элементы симметричны
}

// Возведение в степень
SquareMatrix SquareMatrix::power(int exponent) const {
    if(rows != cols) {   // проверка, что матрица квадратная
        throw std::logic_error("Возведение в степень возможно только для квадратной матрицы");
    }
    
    if(exponent < 0) {   // проверка отрицательной степени
        throw std::invalid_argument("Отрицательная степень не поддерживается");
    }
    
    if(exponent == 0) {   // нулевая степень
        SquareMatrix result(rows);   // создаём единичную матрицу
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                result.setElement(i, j, (i == j) ? 1 : 0);   // единица на диагонали, ноль вне
            }
        }
        return result;
    }
    
    if(exponent == 1) {   // первая степень
        return *this;   // возвращаем копию текущей матрицы
    }
    
    SquareMatrix result = *this;   // result = A (текущая матрица)
    
    for(int p = 2; p <= exponent; p++) {   // умножаем (exponent-1) раз
        Matrix temp = result * (*this);   // временная матрица для результата умножения
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                result.setElement(i, j, temp.getElement(i, j));   // копируем результат обратно
            }
        }
    }
    
    return result;   // возвращаем результат возведения в степень
}