//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_NUM 1000 // Define maximum range for prime number generation
#define SAMPLE_SIZE 100 // Define number of samples for statistical purposes

// Function to check if a number is prime
bool is_prime(int number) {
    if (number <= 1) return false;
    if (number <= 3) return true;
    if (number % 2 == 0 || number % 3 == 0) return false;
    
    for (int i = 5; i <= sqrt(number); i += 6) {
        if (number % i == 0 || number % (i + 2) == 0) 
            return false;
    }
    return true;
}

// Function to generate prime numbers up to max_num
void generate_primes(int max_num, int *primes, int *count) {
    *count = 0;
    for (int i = 2; i <= max_num; i++) {
        if (is_prime(i)) {
            primes[(*count)++] = i;
        }
    }
}

// Function to calculate mean of an array
double calculate_mean(int *arr, int count) {
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += arr[i];
    }
    return count > 0 ? sum / count : 0;
}

// Function to calculate the standard deviation of an array
double calculate_std_dev(int *arr, int count, double mean) {
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += (arr[i] - mean) * (arr[i] - mean);
    }
    return count > 0 ? sqrt(sum / count) : 0;
}

// Function to simulate prime number generation and statistical analysis
void prime_statistics(int sample_size) {
    int primes[MAX_NUM];
    int count = 0;
    
    generate_primes(MAX_NUM, primes, &count);
    
    printf("Generated Prime Numbers Up to %d:\n", MAX_NUM);
    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
        if ((i + 1) % 10 == 0) printf("\n"); // Newline every 10 numbers
    }
    
    // Choosing a random sample of prime numbers
    int sample[SAMPLE_SIZE];
    for (int i = 0; i < sample_size; i++) {
        sample[i] = primes[rand() % count]; // Random selection
    }
    
    // Calculate mean and standard deviation for the sample
    double mean = calculate_mean(sample, sample_size);
    double std_dev = calculate_std_dev(sample, sample_size, mean);
    
    printf("\nStatistical Analysis of Random Prime Sample Size %d:\n", sample_size);
    printf("Mean: %.2f\n", mean);
    printf("Standard Deviation: %.2f\n", std_dev);
}

// Main driver function
int main() {
    // Seed for random number generation
    srand(time(NULL));

    printf("Welcome to the Prime Number Generator and Statistics Program!\n");
    prime_statistics(SAMPLE_SIZE);

    return 0;
}