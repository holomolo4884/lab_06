#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Matrix.h"
#include "SquareMatrix.h"

int main() {
    // 1. Конструктор по умолчанию
    std::cout << "1. Конструктор по умолчанию (нулевая матрица 2x2):\n";
    Matrix defaultMatrix;
    std::cout << defaultMatrix << "\n";

    // 2. Конструктор с параметрами
    std::cout << "2. Конструктор с параметрами (случайная матрица 3x4):\n";
    Matrix m1(3, 4);
    std::cout << m1 << "\n";
    
    // 3. Максимальный элемент
    std::cout << "3. Максимальный элемент матрицы: " << m1.maxElement() << "\n" << "\n";

    // 4. Оператор ввода
    std::cout << "4. Ввод матрицы через оператор >>:\n";
    Matrix m2(2, 2);
    std::cin >> m2;
    std::cout << "Введённая матрица:\n";
    std::cout << m2 << "\n";
    
    // 5. Оператор сложения
    std::cout << "5. Сложение матриц:\n";
    Matrix a(2, 2);
    Matrix b(2, 2);
    std::cout << "Первая матрица:\n" << a;
    std::cout << "Вторая матрица:\n" << b;
    Matrix sum = a + b;
    std::cout << "Сумма:\n" << sum << "\n";
    
    // 6. Оператор вычитания
    std::cout << "6. Вычитание матриц:\n";
    Matrix diff = a - b;
    std::cout << "Разность:\n" << diff << "\n";
    
    // 7. Оператор умножения на число
    std::cout << "7. Умножение матрицы на число 3:\n";
    Matrix scaled = a * 3;
    std::cout << scaled << "\n";
    
    // 8. Оператор умножения матриц
    std::cout << "8. Умножение матриц:\n";
    Matrix x(2, 3);
    Matrix y(3, 2);
    std::cout << "Матрица A (2x3):\n" << x;
    std::cout << "Матрица B (3x2):\n" << y;
    Matrix product = x * y;
    std::cout << "Произведение A * B (2x2):\n" << product << "\n";
    
    // 9. Оператор сравнения
    std::cout << "9. Сравнение матриц:\n";
    std::cout << "Матрицы a и b " << ((a == b) ? "равны\n" : "не равны\n") << "\n";
    
    // 10. Оператор присваивания
    std::cout << "10. Присваивание матриц:" << "\n";
    Matrix c;
    c = a;
    std::cout << "После присваивания c = a:\n" << c << "\n";
    
    // 11. Создание квадратной матрицы
    std::cout << "11. Квадратная матрица 3x3:" << "\n";
    SquareMatrix sq1(3);
    std::cout << sq1 << "\n";
    
    // 12. Вычисление определителя
    std::cout << "12. Определитель матрицы: " << sq1.determinant() << "\n" << "\n";
    
    // 13. Проверка на симметричность
    std::cout << "13. Проверка на симметричность: ";
    std::cout << (sq1.isSymmetric() ? "Симметрична\n" : "Не симметрична\n") << "\n";
    
    // 13. Возведение в степень
    std::cout << "14. Возведение квадратной матрицы в степень:" << "\n";
    SquareMatrix sq2(2);
    std::cout << "Исходная матрица 2x2:\n" << sq2;
    SquareMatrix sq2_pow2 = sq2.power(2);
    std::cout << "Вторая степень:\n" << sq2_pow2 << "\n";
    
    return 0;
}