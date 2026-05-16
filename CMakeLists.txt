cmake_minimum_required(VERSION 3.10.0)
project(lab_06 VERSION 0.1.0 LANGUAGES C CXX)

# настройки компиляции
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# название исполняемого файла
set(TARGET_NAME lab_06)

# пути к исходным файлам
set(SOURCES
    src/main.cpp
    src/Matrix.cpp
    src/SquareMatrix.cpp
)

# пути к заголовочным файлам
include_directories(include)

# создаем исполняемый файл
add_executable(${TARGET_NAME} ${SOURCES})

# сообщаем о успешной конфигурации
message(STATUS "Project configured for g++ compiler")