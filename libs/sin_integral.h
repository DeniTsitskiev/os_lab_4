#ifndef SIN_INTEGRAL_H
#define SIN_INTEGRAL_H

// Основной контракт
float SinIntegral(float A, float B, float e);

// Вспомогательные функции для разных реализаций
float SinIntegralRect(float A, float B, float e);    // Метод прямоугольников
float SinIntegralTrap(float A, float B, float e);    // Метод трапеций

#endif