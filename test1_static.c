#include <stdio.h>
#include <math.h>
#include "sin_integral.h"

int main() {
    float A, B, e;
    
    printf("=== Вычисление интеграла sin(x) двумя способами ===\n");
    printf("Способ использования: линковка на этапе компиляции\n\n");
    
    // Запрос параметров один раз
    printf("Введите параметры:\n");
    printf("A (начало отрезка): ");
    scanf("%f", &A);
    printf("B (конец отрезка): ");
    scanf("%f", &B);
    printf("e (шаг интегрирования): ");
    scanf("%f", &e);
    
    // Проверка корректности
    if (e <= 0.0f) {
        printf("Ошибка: шаг e должен быть > 0\n");
        return 1;
    }
    
    if (B <= A) {
        printf("Ошибка: B должно быть больше A\n");
        return 1;
    }
    
    printf("\n--- Результаты вычислений ---\n");
    
    // Вычисление методом прямоугольников
    float result_rect = SinIntegralRect(A, B, e);
    printf("Метод прямоугольников: %.8f\n", result_rect);
    
    // Вычисление методом трапеций
    float result_trap = SinIntegralTrap(A, B, e);
    printf("Метод трапеций:        %.8f\n", result_trap);
    
    // Точное значение для сравнения
    float exact = -cos(B) + cos(A);
    printf("Точное значение:      %.8f\n", exact);
    
    printf("\n--- Разница с точным значением ---\n");
    printf("Прямоугольники: %.8f\n", result_rect - exact);
    printf("Трапеции:       %.8f\n", result_trap - exact);
    
    printf("\n--- Относительная погрешность ---\n");
    printf("Прямоугольники: %.2e\n", fabs((result_rect - exact) / exact));
    printf("Трапеции:       %.2e\n", fabs((result_trap - exact) / exact));
    
    return 0;
}