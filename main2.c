// main2.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>  // Для динамической загрузки библиотек!

// Объявляем типы указателей на наши функции
typedef float (*SinIntegralFunc)(float, float, float);
typedef int (*PrimeCountFunc)(int, int);

int main() {
    void* library_handle = NULL;
    SinIntegralFunc sin_integral = NULL;
    PrimeCountFunc prime_count = NULL;
    
    int current_library = 1;  // 1 - первая библиотека, 2 - вторая
    char command[256];
    
    printf("Программа с динамической загрузкой библиотек\n");
    printf("Текущая библиотека: %d\n", current_library);
    printf("Команды:\n");
    printf("  0 - переключить библиотеку (1 <-> 2)\n");
    printf("  1 A B e - вычислить интеграл sin(x) на отрезке [A, B] с шагом e\n");
    printf("  2 A B - подсчитать количество простых чисел на отрезке [A, B]\n");
    printf("  exit - выход из программы\n\n");
    
    // Изначально загружаем первую библиотеку
    library_handle = dlopen("./libmlb1.so", RTLD_LAZY);
    if (!library_handle) {
        fprintf(stderr, "Ошибка загрузки библиотеки mlb1.so: %s\n", dlerror());
        return 1;
    }
    
    // Загружаем функции из библиотеки
    sin_integral = (SinIntegralFunc)dlsym(library_handle, "SinIntegral");
    prime_count = (PrimeCountFunc)dlsym(library_handle, "PrimeCount");
    
    if (!sin_integral || !prime_count) {
        fprintf(stderr, "Ошибка загрузки функций: %s\n", dlerror());
        dlclose(library_handle);
        return 1;
    }
    
    printf("Библиотека libmlb1.so успешно загружена!\n\n");
    
    while (1) {
        printf("[Библиотека %d]> ", current_library);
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
        
        // Команда 0 - переключение библиотек
        if (command[0] == '0') {
            // Закрываем текущую библиотеку
            dlclose(library_handle);
            
            // Переключаемся на другую библиотеку
            if (current_library == 1) {
                library_handle = dlopen("./libmlb2.so", RTLD_LAZY);
                if (!library_handle) {
                    fprintf(stderr, "Ошибка загрузки библиотеки libmlb2.so: %s\n", dlerror());
                    // Пытаемся вернуться к первой библиотеке
                    library_handle = dlopen("./libmlb1.so", RTLD_LAZY);
                    if (!library_handle) {
                        fprintf(stderr, "Критическая ошибка: не могу загрузить ни одну библиотеку!\n");
                        return 1;
                    }
                    printf("Ошибка переключения на библиотеку 2. Остаюсь на библиотеке 1.\n");
                    continue;
                }
                current_library = 2;
                printf("Переключились на библиотеку 2 (Метод трапеций + Решето Эратосфена)\n");
            } else {
                library_handle = dlopen("./libmlb1.so", RTLD_LAZY);
                if (!library_handle) {
                    fprintf(stderr, "Ошибка загрузки библиотеки libmlb1.so: %s\n", dlerror());
                    // Пытаемся вернуться ко второй библиотеке
                    library_handle = dlopen("./libmlb2.so", RTLD_LAZY);
                    if (!library_handle) {
                        fprintf(stderr, "Критическая ошибка: не могу загрузить ни одну библиотеку!\n");
                        return 1;
                    }
                    printf("Ошибка переключения на библиотеку 1. Остаюсь на библиотеке 2.\n");
                    continue;
                }
                current_library = 1;
                printf("Переключились на библиотеку 1 (Метод прямоугольников + Наивный алгоритм)\n");
            }
            
            // Заново загружаем функции из новой библиотеки
            sin_integral = (SinIntegralFunc)dlsym(library_handle, "SinIntegral");
            prime_count = (PrimeCountFunc)dlsym(library_handle, "PrimeCount");
            
            if (!sin_integral || !prime_count) {
                fprintf(stderr, "Ошибка загрузки функций из библиотеки %d: %s\n", 
                        current_library, dlerror());
                // Не выходим, пытаемся продолжить
            }
            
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
                    if (sin_integral) {
                        float result = sin_integral(A, B, e);
                        printf("∫sin(x)dx от %.4f до %.4f с шагом %.6f = %.6f\n", 
                               A, B, e, result);
                        printf("(Библиотека %d: ", current_library);
                        printf("%s)\n", current_library == 1 ? "Метод прямоугольников" : "Метод трапеций");
                    } else {
                        printf("Ошибка: функция SinIntegral не загружена!\n");
                    }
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
                    if (prime_count) {
                        int result = prime_count(A, B);
                        if (result >= 0) {
                            printf("Количество простых чисел на отрезке [%d, %d] = %d\n", 
                                   A, B, result);
                            printf("(Библиотека %d: ", current_library);
                            printf("%s)\n", current_library == 1 ? "Наивный алгоритм" : "Решето Эратосфена");
                        } else {
                            printf("Ошибка при подсчете простых чисел!\n");
                        }
                    } else {
                        printf("Ошибка: функция PrimeCount не загружена!\n");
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
    
    // Закрываем библиотеку перед выходом
    if (library_handle) {
        dlclose(library_handle);
    }
    
    return 0;
}