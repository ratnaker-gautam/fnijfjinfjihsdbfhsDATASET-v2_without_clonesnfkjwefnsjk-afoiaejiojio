//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_PRIMES 1000

int is_prime(int n)
{
    if (n <= 1)
        return 0;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0)
            return 0;
    return 1;
}

void generate_primes(int numbers[], int primes[], int count)
{
    int i, j;
    for (i = 2; count < MAX_PRIMES; i++) {
        if (is_prime(i)) {
            for (j = 0; j < MAX_NUMBERS && numbers[j]!= i; j++)
                ;
            if (j == MAX_NUMBERS)
                break;
            numbers[j] = i;
            primes[count++] = i;
        }
    }
}

int main()
{
    int numbers[MAX_NUMBERS];
    int primes[MAX_PRIMES];
    int count = 0;
    int i, j, k;
    srand(time(NULL));

    for (i = 0; i < MAX_NUMBERS; i++)
        numbers[i] = rand() % 1000000;

    generate_primes(numbers, primes, count);

    printf("Found %d prime numbers:\n", count);
    for (i = 0; i < count; i++)
        printf("%d ", primes[i]);
    printf("\n");

    return 0;
}