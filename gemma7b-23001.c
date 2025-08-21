//Gemma-7B DATASET v1.0 Category: Prime Number Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Set the number of primes to generate
    int numPrimes = 1000;

    // Allocate memory for the primes
    int *primes = (int *)malloc(numPrimes * sizeof(int));

    // Generate the primes
    generatePrimes(primes, numPrimes);

    // Print the primes
    printPrimes(primes, numPrimes);

    // Free the memory
    free(primes);

    return 0;
}

void generatePrimes(int *primes, int numPrimes)
{
    int i, j, prime = 0, count = 0;

    for (i = 0; i < numPrimes; i++)
    {
        prime = rand() % 1000 + 2;

        for (j = 0; j < count; j++)
        {
            if (prime == primes[j])
            {
                break;
            }
        }

        if (j == count)
        {
            primes[count++] = prime;
        }
    }
}

void printPrimes(int *primes, int numPrimes)
{
    int i;

    printf("Prime numbers generated: \n");

    for (i = 0; i < numPrimes; i++)
    {
        printf("%d ", primes[i]);
    }

    printf("\n");
}