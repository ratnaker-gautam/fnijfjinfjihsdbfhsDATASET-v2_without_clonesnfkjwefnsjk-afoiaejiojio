//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NUMBERS 1000000
#define TRUE 1
#define FALSE 0

int isPrime(int num);

int main()
{
    int i, j, count = 0;
    int primes[MAX_NUMBERS];

    for (i = 2; count < MAX_NUMBERS; i++)
    {
        if (isPrime(i))
        {
            primes[count++] = i;
        }
    }

    printf("Prime numbers between 2 and %d:\n", MAX_NUMBERS);
    for (i = 0; i < count; i++)
    {
        printf("%d ", primes[i]);
    }

    return 0;
}

int isPrime(int num)
{
    int i;

    if (num <= 1)
    {
        return FALSE;
    }

    for (i = 2; i <= sqrt(num); i++)
    {
        if (num % i == 0)
        {
            return FALSE;
        }
    }

    return TRUE;
}