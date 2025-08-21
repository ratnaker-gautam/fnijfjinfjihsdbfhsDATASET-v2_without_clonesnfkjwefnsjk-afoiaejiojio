//Gemma-7B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_PRIME 1000

int prime(int n);
void gen_prime(int n, int primes[]);

int main()
{
    int n = 100;
    int primes[n];

    gen_prime(n, primes);

    for (int i = 0; i < n; i++)
    {
        printf("%d ", primes[i]);
    }

    return 0;
}

int prime(int n)
{
    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            return 0;
        }
    }

    return 1;
}

void gen_prime(int n, int primes[])
{
    int i = 0;

    for (int p = 2; p <= n; p++)
    {
        if (prime(p))
        {
            primes[i++] = p;
        }
    }

    primes[i] = -1;
}