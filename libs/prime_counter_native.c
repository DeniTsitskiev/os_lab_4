#include <math.h>
#include <string.h>
#include <stdlib.h>

// Реализация 1: Наивный алгоритм
int PrimeCountNaive(int A, int B) {
    if (A < 2) A = 2;
    if (B < 2) return 0;
    
    int count = 0;
    
    for (int num = A; num <= B; num++) {
        int is_prime = 1;
        
        // Проверка делимости на все числа до sqrt(num)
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



