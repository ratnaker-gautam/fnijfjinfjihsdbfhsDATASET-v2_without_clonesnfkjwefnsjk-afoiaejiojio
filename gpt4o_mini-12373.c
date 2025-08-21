//GPT-4o-mini DATASET v1.0 Category: Prime Number Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define MAX_PRIME_LIMIT 10000
#define MAX_NUM_LENGTH 20
#define OUTPUT_FILE "prime_numbers.txt"

void write_primes_to_file(int* primes, int count) {
    FILE* file = fopen(OUTPUT_FILE, "w");
    
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d\n", primes[i]);
    }
    
    fclose(file);
    printf("Prime numbers saved to %s\n", OUTPUT_FILE);
}

bool is_prime(int number) {
    if (number <= 1) return false; // not prime
    if (number <= 3) return true; // 2 and 3 are prime
    
    if (number % 2 == 0 || number % 3 == 0) return false; // eliminate multiples of 2 and 3
    
    for (int i = 5; i * i <= number; i += 6) {
        if (number % i == 0 || number % (i + 2) == 0) return false;
    }
    
    return true;
}

int generate_primes(int max_limit, int* primes) {
    int count = 0;
    
    for (int number = 2; number <= max_limit; number++) {
        if (is_prime(number)) {
            primes[count++] = number;
        }
    }
   
    return count; // return the total number of primes found
}

void print_primes(int* primes, int count) {
    printf("Generated Prime Numbers:\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", primes[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n"); // print 10 primes per line
        }
    }
    if (count % 10 != 0) {
        printf("\n"); // ensure to go to next line after the last element
    }
}

void display_execution_time(clock_t start, clock_t end) {
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Execution Time: %.6f seconds\n", time_spent);
}

int main() {
    clock_t start = clock();
    
    int primes[MAX_PRIME_LIMIT]; // array to hold generated primes
    int prime_count = generate_primes(MAX_PRIME_LIMIT, primes);
    
    print_primes(primes, prime_count);
    
    write_primes_to_file(primes, prime_count);
    
    clock_t end = clock();
    
    display_execution_time(start, end);
    
    return 0;
}