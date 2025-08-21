//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_NUM 10000

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;

    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0)
            return false;
    }
    return true;
}

// Function to generate prime numbers up to a given limit
void generate_primes(int limit, int* primes, int* count) {
    *count = 0; // Initialize prime count

    for (int num = 2; num <= limit; num++) {
        if (is_prime(num)) {
            primes[(*count)++] = num; // Store prime number
        }
    }
}

// Function to calculate mean of an array
double calculate_mean(int* primes, int count) {
    if (count == 0) return 0.0;

    int sum = 0;
    for (int i = 0; i < count; i++) {
        sum += primes[i];
    }
    return (double)sum / count;
}

// Function to calculate standard deviation of an array
double calculate_std_dev(int* primes, int count, double mean) {
    if (count == 0) return 0.0;

    double variance = 0.0;
    for (int i = 0; i < count; i++) {
        variance += (primes[i] - mean) * (primes[i] - mean);
    }
    variance /= count; // Population variance
    return sqrt(variance);
}

// Function to display the result of prime number statistics
void display_statistics(int* primes, int count) {
    if (count == 0) {
        printf("No prime numbers generated.\n");
        return;
    }

    double mean = calculate_mean(primes, count);
    double std_dev = calculate_std_dev(primes, count, mean);

    printf("Statistics of Prime Numbers:\n");
    printf("Total Count: %d\n", count);
    printf("Mean: %.2f\n", mean);
    printf("Standard Deviation: %.2f\n", std_dev);
    printf("Prime Numbers up to %d:\n", MAX_NUM);

    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n"); // New line for readability
        }
    }
    printf("\n");
}

int main() {
    int primes[MAX_NUM];  // Array to store prime numbers
    int count = 0;       // Count of prime numbers generated

    printf("Generating prime numbers up to %d ...\n", MAX_NUM);
    generate_primes(MAX_NUM, primes, &count);
    
    display_statistics(primes, count);

    return 0;
}