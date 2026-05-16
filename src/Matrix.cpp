#include "Matrix.h"
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <stdexcept>

// Конструктор по умолчанию (нулевая матрица 2x2)
Matrix::Matrix() : rows(2), cols(2) {
    data = new int*[rows];   // выделяем память под массив указателей на строки
    for(int i = 0; i < rows; i++) {
        data[i] = new int[cols]();   // выделяем память под каждую строку и обнуляем
    }
}

// Конструктор с размерами
Matrix::Matrix(int r, int c) : rows(r), cols(c) {
    static bool seeded = false;   // статический флаг для однократной инициализации
    if(!seeded) {
        srand(time(nullptr));   // инициализируем генератор случайных чисел
        seeded = true;   // устанавливаем флаг, чтобы больше не инициализировать
    }
    
    data = new int*[rows];   // выделяем память под массив указателей на строки
    for(int i = 0; i < rows; i++) {
        data[i] = new int[cols];   // выделяем память под каждую строку
        for(int j = 0; j < cols; j++) {
            data[i][j] = rand() % 100;   // заполняем случайными числами от 0 до 99
        }
    }
}

// Деструктор
Matrix::~Matrix() {
    for(int i = 0; i < rows; i++) {
        delete[] data[i];   // удаляем каждую строку
    }
    delete[] data;   // удаляем массив указателей на строки
}

// Оператор присваивания
Matrix& Matrix::operator=(const Matrix& other) {
    if(this == &other) return *this;   // проверка на самоприсваивание
    
    for(int i = 0; i < rows; i++) {
        delete[] data[i];   // удаляем старые строки
    }
    delete[] data;   // удаляем старый массив указателей
    
    rows = other.rows;   // копируем количество строк
    cols = other.cols;   // копируем количество столбцов
    
    data = new int*[rows];   // выделяем память под новый массив указателей
    for(int i = 0; i < rows; i++) {
        data[i] = new int[cols];   // выделяем память под каждую новую строку
        for(int j = 0; j < cols; j++) {
            data[i][j] = other.data[i][j];   // копируем элементы из другой матрицы
        }
    }
    
    return *this;   // возвращаем ссылку на текущий объект
}

// Оператор сравнения
bool Matrix::operator==(const Matrix& other) const {
    if(rows != other.rows || cols != other.cols) return false;   // разные размеры - не равны
    
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            if(data[i][j] != other.data[i][j]) return false;   // нашли разный элемент
        }
    }
    return true;   // все элементы совпадают
}

// Оператор сложения
Matrix Matrix::operator+(const Matrix& other) const {
    if(rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Размеры матриц должны совпадать для сложения");
    }
    
    Matrix result(rows, cols);   // создаём матрицу для результата
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            result.data[i][j] = data[i][j] + other.data[i][j];   // поэлементное сложение
        }
    }
    return result;   // возвращаем результат
}

// Оператор вычитания
Matrix Matrix::operator-(const Matrix& other) const {
    if(rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Размеры матриц должны совпадать для вычитания");
    }
    
    Matrix result(rows, cols);   // создаём матрицу для результата
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            result.data[i][j] = data[i][j] - other.data[i][j];   // поэлементное вычитание
        }
    }
    return result;   // возвращаем результат
}

// Оператор умножения на число
Matrix Matrix::operator*(int scalar) const {
    Matrix result(rows, cols);   // создаём матрицу для результата
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            result.data[i][j] = data[i][j] * scalar;   // каждый элемент умножаем на скаляр
        }
    }
    return result;   // возвращаем результат
}

// Оператор умножения матриц
Matrix Matrix::operator*(const Matrix& other) const {
    if(cols != other.rows) {
        throw std::invalid_argument("Неправильные размеры матриц для умножения");
    }
    
    Matrix result(rows, other.cols);   // результат: строки первой, столбцы второй
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < other.cols; j++) {
            result.data[i][j] = 0;   // обнуляем элемент
            for(int k = 0; k < cols; k++) {
                result.data[i][j] += data[i][k] * other.data[k][j];   // сумма произведений
            }
        }
    }
    return result;   // возвращаем результат
}

// Оператор вывода
std::ostream& operator<<(std::ostream& os, const Matrix& m) {
    for(int i = 0; i < m.rows; i++) {
        os << "[ ";   // начало строки
        for(int j = 0; j < m.cols; j++) {
            os << std::setw(4) << m.data[i][j] << " ";   // выводим элемент с шириной 4
        }
        os << "]\n";   // конец строки
    }
    return os;   // возвращаем поток
}

// Оператор ввода
std::istream& operator>>(std::istream& is, Matrix& m) {
    std::cout << "Введите элементы матрицы (" << m.rows << " x " << m.cols << "):\n";
    for(int i = 0; i < m.rows; i++) {
        for(int j = 0; j < m.cols; j++) {
            std::cout << "Элемент [" << i << "][" << j << "]: ";
            is >> m.data[i][j];   // вводим элемент
        }
    }
    return is;   // возвращаем поток
}

// Метод для нахождения максимального элемента
int Matrix::maxElement() const {
    if(rows == 0 || cols == 0) return 0;   // пустая матрица - возвращаем 0
    
    int maxVal = data[0][0];   // начинаем с первого элемента
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            if(data[i][j] > maxVal) {   // если нашли больше
                maxVal = data[i][j];   // обновляем максимум
            }
        }
    }
    return maxVal;   // возвращаем максимальный элемент
}