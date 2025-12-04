#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

// Определяем тип функции для удобства
typedef int (*PrimeCountFunc)(int, int);

int main() {
    void *handle;
    PrimeCountFunc prime_count_naive = NULL;
    PrimeCountFunc prime_count_sieve = NULL;
    char *error;
    
    printf("=== Динамическая загрузка библиотеки (способ 2) ===\n");
    printf("Подсчёт простых чисел на отрезке [A, B]\n\n");
    
    // Загружаем библиотеку
    printf("Загрузка библиотеки primecounter.so...\n");
    handle = dlopen("./primecounter.so", RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "Ошибка загрузки библиотеки: %s\n", dlerror());
        return 1;
    }
    printf("Библиотека успешно загружена!\n\n");
    
    // Загружаем первую реализацию
    prime_count_naive = (PrimeCountFunc)dlsym(handle, "PrimeCountNaive");
    if ((error = dlerror()) != NULL) {
        fprintf(stderr, "Ошибка загрузки PrimeCountNaive: %s\n", error);
        dlclose(handle);
        return 1;
    }
    
    // Загружаем вторую реализацию
    prime_count_sieve = (PrimeCountFunc)dlsym(handle, "PrimeCountSieve");
    if ((error = dlerror()) != NULL) {
        fprintf(stderr, "Ошибка загрузки PrimeCountSieve: %s\n", error);
        dlclose(handle);
        return 1;
    }
    
    printf("Доступные реализации:\n");
    printf("1) Наивный алгоритм (PrimeCountNaive)\n");
    printf("2) Решето Эратосфена (PrimeCountSieve)\n\n");
    
    // Запрашиваем параметры
    int A, B;
    printf("Введите границы отрезка [A, B]:\n");
    printf("A = ");
    scanf("%d", &A);
    printf("B = ");
    scanf("%d", &B);
    
    if (A < 0 || B < 0) {
        printf("Ошибка: A и B должны быть натуральными числами (>= 0)\n");
        dlclose(handle);
        return 1;
    }
    
    printf("\n--- Результаты вычислений ---\n");
    
    // Вычисляем наивным алгоритмом
    int result_naive = prime_count_naive(A, B);
    printf("Наивный алгоритм:    %d простых чисел\n", result_naive);
    
    // Вычисляем решетом Эратосфена
    int result_sieve = prime_count_sieve(A, B);
    printf("Решето Эратосфена:   %d простых чисел\n", result_sieve);
    
    // Проверяем совпадение результатов
    if (result_naive == result_sieve) {
        printf("\n✓ Результаты совпадают!\n");
    } else {
        printf("\n✗ Результаты НЕ совпадают! Проверьте реализации.\n");
    }
    
    // Выводим некоторые простые числа для проверки
    if (result_sieve > 0 && B - A <= 100) {
        printf("\nПростые числа в диапазоне [%d, %d]:\n", A, B);
        int count = 0;
        for (int i = A; i <= B; i++) {
            if (i < 2) continue;
            int is_prime = 1;
            for (int j = 2; j * j <= i; j++) {
                if (i % j == 0) {
                    is_prime = 0;
                    break;
                }
            }
            if (is_prime) {
                printf("%d ", i);
                count++;
                if (count % 10 == 0) printf("\n");
            }
        }
        printf("\n");
    }
    
    // Закрываем библиотеку
    dlclose(handle);
    printf("\nБиблиотека выгружена из памяти.\n");
    
    return 0;
}