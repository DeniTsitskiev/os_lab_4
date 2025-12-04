#include <math.h>
#include <stdlib.h>
#include <string.h>

// Реализация SinIntegral методом прямоугольников
float SinIntegral(float A, float B, float e) {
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

// Реализация PrimeCount наивным алгоритмом
int PrimeCount(int A, int B) {
    if (A < 2) A = 2;
    if (B < 2) return 0;
    
    int count = 0;
    
    for (int num = A; num <= B; num++) {
        int is_prime = 1;
        
        for (int i = 2; i * i <= num; i++) {
            if (num % i == 0) {
                is_prime = 0;
                break;
            }
        }
        
        if (is_prime) {
            count++;
        }
    }
    
    return count;
}