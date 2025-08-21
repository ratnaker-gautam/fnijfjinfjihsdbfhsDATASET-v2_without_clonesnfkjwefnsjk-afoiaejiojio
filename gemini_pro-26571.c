//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: protected
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main() {

    // Define the boolean data type
    typedef int bool;
    #define true 1
    #define false 0

    // Function to check if a number is prime
    bool isPrime(int num) {
        if (num <= 1) {
            return false;
        }

        for (int i = 2; i <= sqrt(num); i++) {
            if (num % i == 0) {
                return false;
            }
        }

        return true;
    }

    // Function to generate prime numbers
    void generatePrimes(int n) {
        // Initialize the array to store prime numbers
        int *primes = malloc(n * sizeof(int));

        // Initialize the count of prime numbers
        int count = 0;

        // Iterate over all numbers from 2 to n
        for (int i = 2; i <= n; i++) {
            // Check if the number is prime
            if (isPrime(i)) {
                // Store the prime number in the array
                primes[count++] = i;
            }
        }

        // Print the prime numbers
        for (int i = 0; i < count; i++) {
            printf("%d ", primes[i]);
        }
        printf("\n");

        // Free the memory allocated for the array
        free(primes);
    }

    // Get the input from the user
    int n;
    printf("Enter the number of prime numbers to generate: ");
    scanf("%d", &n);

    // Generate prime numbers
    generatePrimes(n);

    return 0;
}