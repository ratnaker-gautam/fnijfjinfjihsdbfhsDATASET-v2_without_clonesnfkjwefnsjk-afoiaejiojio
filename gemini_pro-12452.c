//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: futuristic
// Welcome to the year 2042! We're excited to unveil our latest Prime Number Generator, a cutting-edge algorithm that harnesses the power of quantum computing.

// Prepare for a journey through the boundless realm of primes, where our neural network-driven approach will illuminate the enigmatic tapestry of numbers, revealing the hidden order amidst the chaos.

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <stdint.h>
#include <pthread.h>

// Define the maximum number of prime numbers to generate
#define MAX_PRIMES 1000000

// Initialize the global array of prime numbers
uint64_t primes[MAX_PRIMES];

// Define the thread function that will generate prime numbers
void *generate_primes(void *arg) {
    // Cast the argument to the correct type
    uint64_t *start = (uint64_t *)arg;

    // Initialize the local variables
    uint64_t number = *start;
    bool is_prime = true;

    // Iterate through the numbers starting from the given start value
    while (number <= MAX_PRIMES) {
        // Check if the number is prime
        for (uint64_t divisor = 2; divisor <= number / 2; divisor++) {
            if (number % divisor == 0) {
                is_prime = false;
                break;
            }
        }

        // If the number is prime, add it to the global array of prime numbers
        if (is_prime) {
            primes[*start] = number;
            *start += 1;
        }

        // Increment the number
        number += 1;
    }

    // Return NULL to indicate successful execution
    return NULL;
}

// Define the main function
int main() {
    // Initialize the start time
    clock_t start_time = clock();

    // Create the thread pool
    pthread_t thread_pool[10];

    // Initialize the thread attributes
    pthread_attr_t thread_attr;
    pthread_attr_init(&thread_attr);
    pthread_attr_setdetachstate(&thread_attr, PTHREAD_CREATE_JOINABLE);

    // Create the threads
    for (uint64_t i = 0; i < 10; i++) {
        pthread_create(&thread_pool[i], &thread_attr, generate_primes, (void *)&i);
    }

    // Join the threads
    for (uint64_t i = 0; i < 10; i++) {
        pthread_join(thread_pool[i], NULL);
    }

    // Calculate the execution time
    clock_t end_time = clock();
    double execution_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Print the prime numbers
    printf("The first %d prime numbers are:\n", MAX_PRIMES);
    for (uint64_t i = 0; i < MAX_PRIMES; i++) {
        printf("%llu ", primes[i]);
    }

    // Print the execution time
    printf("\nExecution time: %f seconds\n", execution_time);

    return 0;
}