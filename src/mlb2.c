#include <math.h>
#include <stdlib.h>
#include <string.h>

// Реализация SinIntegral методом трапеций
float SinIntegral(float A, float B, float e) {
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

// Реализация PrimeCount решетом Эратосфена
int PrimeCount(int A, int B) {
    if (A < 2) A = 2;
    if (B < 2) return 0;
    
    char *is_prime = (char*)malloc((B + 1) * sizeof(char));
    if (!is_prime) return -1;
    
    memset(is_prime, 1, (B + 1) * sizeof(char));
    is_prime[0] = is_prime[1] = 0;
    
    for (int i = 2; i * i <= B; i++) {
        if (is_prime[i]) {
            for (int j = i * i; j <= B; j += i) {
                is_prime[j] = 0;
            }
        }
    }
    
    int count = 0;
    for (int i = A; i <= B; i++) {
        if (is_prime[i]) {
            count++;
        }
    }
    
    free(is_prime);
    return count;
}