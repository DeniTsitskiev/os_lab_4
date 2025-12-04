#include <math.h>
#include "sin_integral.h"

// Реализация 1: Метод прямоугольников 
float SinIntegralRect(float A, float B, float e) {
    if (e <= 0.0f || B <= A) return 0.0f;
    
    float integral = 0.0f;
    float x = A;
    while (x < B) {
        float step = (x + e <= B) ? e : (B - x);
        integral += sin(x) * step;  // sin(x) в левой точке
        x += step;
    }
    return integral;
}

// Реализация 2: Метод трапеций
float SinIntegralTrap(float A, float B, float e) {
    if (e <= 0.0f || B <= A) return 0.0f;
    
    float integral = 0.0f;
    float x = A;
    while (x < B) {
        float step = (x + e <= B) ? e : (B - x);
        float y1 = sin(x);
        float y2 = sin(x + step);
        integral += (y1 + y2) * step / 2.0f;
        x += step;
    }
    return integral;
}
