//Gemma-7B DATASET v1.0 Category: Prime Number Generator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000

void prime_generator(int n)
{
    int i, j, primes[n];

    for (i = 0; i < n; i++)
    {
        primes[i] = 1;
    }

    for (i = 2; i * i <= n; i++)
    {
        for (j = i; j <= n; j++)
        {
            if (primes[j] && primes[i] && j % i == 0)
            {
                primes[j] = 0;
            }
        }
    }

    int count = 0;
    for (i = 0; i < n; i++)
    {
        if (primes[i] == 1)
        {
            count++;
        }
    }

    printf("Total number of primes: %d\n", count);

    for (i = 0; i < n; i++)
    {
        if (primes[i] == 1)
        {
            printf("%d ", primes[i]);
        }
    }

    printf("\n");
}

int main()
{
    prime_generator(MAX);

    return 0;
}