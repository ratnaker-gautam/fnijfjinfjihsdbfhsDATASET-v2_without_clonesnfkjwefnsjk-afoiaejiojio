//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to calculate the nth Fibonacci number.
unsigned long long fibonacci(int n) {
    if (n <= 1)
        return n;
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}

// Function to find all prime numbers up to n.
void find_primes(int n) {
    for (int i = 2; i <= n; i++) {
        int is_prime = 1; // Assume i is prime
        for (int j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                is_prime = 0; // Not prime
                break;
            }
        }
        if (is_prime)
            printf("%d ", i);
    }
    printf("\n");
}

int main() {
    int fib_num = 30; // Limit for Fibonacci
    int prime_limit = 100; // Limit for finding primes
    
    printf("🎉 Welcome to the Ultimate C Benchmarking Program! 🎉\n");
    
    // Benchmarking Fibonacci calculation
    printf("⏱️ Starting Fibonacci calculation for the first %d numbers...\n", fib_num);
    clock_t start = clock();
    
    for (int i = 0; i < fib_num; i++) {
        printf("Fibonacci(%d) = %llu\n", i, fibonacci(i));
    }
    
    clock_t end = clock();
    double cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("🕒 Fibonacci calculation took %f seconds.\n", cpu_time_used);
    
    // Benchmarking Prime calculation
    printf("\n⏱️ Now starting to find prime numbers up to %d...\n", prime_limit);
    start = clock();
    
    printf("Prime numbers up to %d are: ", prime_limit);
    find_primes(prime_limit);
    
    end = clock();
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("🕒 Finding primes took %f seconds.\n", cpu_time_used);
    
    // Complete the benchmarking report
    printf("\n🎊 Benchmarking complete! 🎊\n");
    printf("Thank you for participating! Remember, the best code is optimized code! 🛠️\n");
    
    return 0;
}