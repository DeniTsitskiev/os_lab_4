// main1.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>  // Добавил для strcspn и strcmp
#include "contracts.h"  // Общие контракты функций

int main() {
    char command[256];
    printf("Программа со статической линковкой библиотеки\n");
    printf("Используется библиотека 1 (Метод прямоугольников + Наивный алгоритм)\n");
    printf("Команды:\n");
    printf("  0 - информация о программе (переключение НЕ поддерживается)\n");
    printf("  1 A B e - вычислить интеграл sin(x) на отрезке [A, B] с шагом e\n");
    printf("  2 A B - подсчитать количество простых чисел на отрезке [A, B]\n");
    printf("  exit - выход из программы\n\n");

    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        // Удаляем символ новой строки
        command[strcspn(command, "\n")] = 0;
        
        // Проверяем на команду выхода
        if (strcmp(command, "exit") == 0) {
            printf("Выход из программы...\n");
            break;
        }
        
        // Команда 0 - информация (переключение не поддерживается)
        if (command[0] == '0') {
            printf("Эта программа использует статическую линковку.\n");
            printf("Переключение библиотек НЕ поддерживается.\n");
            printf("Текущая библиотека: mlb1.so (Метод прямоугольников + Наивный алгоритм)\n");
            continue;
        }
        
        // Команда 1 - вычисление интеграла sin(x)
        if (command[0] == '1') {
            float A, B, e;
            int parsed = sscanf(command, "1 %f %f %f", &A, &B, &e);
            
            if (parsed == 3) {
                if (e <= 0) {
                    printf("Ошибка: шаг e должен быть положительным числом!\n");
                } else if (B <= A) {
                    printf("Ошибка: B должен быть больше A!\n");
                } else {
                    float result = SinIntegral(A, B, e);
                    printf("∫sin(x)dx от %.4f до %.4f с шагом %.6f = %.6f\n", 
                           A, B, e, result);
                }
            } else {
                printf("Ошибка формата! Используйте: 1 A B e\n");
                printf("Пример: 1 0 3.14159 0.001\n");
            }
            continue;
        }
        
        // Команда 2 - подсчет простых чисел
        if (command[0] == '2') {
            int A, B;
            int parsed = sscanf(command, "2 %d %d", &A, &B);
            
            if (parsed == 2) {
                if (A < 0 || B < 0) {
                    printf("Ошибка: числа должны быть натуральными или 0!\n");
                } else {
                    int result = PrimeCount(A, B);
                    if (result >= 0) {
                        printf("Количество простых чисел на отрезке [%d, %d] = %d\n", 
                               A, B, result);
                    } else {
                        printf("Ошибка при подсчете простых чисел!\n");
                    }
                }
            } else {
                printf("Ошибка формата! Используйте: 2 A B\n");
                printf("Пример: 2 1 100\n");
            }
            continue;
        }
        
        // Неизвестная команда
        if (command[0] != '\0') {
            printf("Неизвестная команда. Доступные команды: 0, 1, 2, exit\n");
        }
    }
    
    return 0;
}