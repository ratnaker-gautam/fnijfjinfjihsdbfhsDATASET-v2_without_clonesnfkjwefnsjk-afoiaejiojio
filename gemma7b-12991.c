//Gemma-7B DATASET v1.0 Category: Prime Number Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NUMBER 1000000

void prime_generator(int **primes, int *nPrimes)
{
    int i, j, prime = 0, count = 0;
    *nPrimes = 0;

    for (i = 2; i <= MAX_NUMBER; i++)
    {
        for (j = 2; j <= i / 2; j++)
        {
            if (i % j == 0)
            {
                prime = 0;
                break;
            }
        }

        if (prime)
        {
            *primes = realloc(*primes, (*nPrimes + 1) * sizeof(int));
            (*primes)[*nPrimes++] = i;
        }
    }
}

int main()
{
    int nPrimes = 0;
    int *primes = NULL;

    prime_generator(&primes, &nPrimes);

    printf("Prime numbers generated: %d\n", nPrimes);

    for (int i = 0; i < nPrimes; i++)
    {
        printf("%d ", primes[i]);
    }

    printf("\n");

    free(primes);

    return 0;
}