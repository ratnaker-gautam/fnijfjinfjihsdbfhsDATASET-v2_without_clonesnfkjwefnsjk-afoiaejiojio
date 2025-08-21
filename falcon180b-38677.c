//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: curious
#include <stdio.h>
#include <math.h>
#define MAX 1000000

/* Function to check whether a number is prime or not */
int isPrime(int n)
{
    int i;
    if (n <= 1)
        return 0;
    for (i = 2; i <= sqrt(n); i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

/* Function to generate prime numbers */
void generatePrimes()
{
    int i, j, count = 0;
    int primes[MAX]; /* Array to store prime numbers */

    /* Initialize all entries as prime */
    for (i = 2; i < MAX; i++)
        primes[i] = 1;

    /* Start with the first prime number 2 */
    primes[0] = 0;
    primes[1] = 0;

    /* Sieve of Eratosthenes algorithm */
    for (i = 2; i <= sqrt(MAX); i++) {
        if (primes[i] == 1) {
            for (j = i * i; j < MAX; j += i)
                primes[j] = 0;
        }
    }

    /* Print the prime numbers */
    for (i = 2; i < MAX; i++) {
        if (primes[i] == 1) {
            printf("%d ", i);
            count++;
        }
        if (count == 10) {
            printf("\n");
            count = 0;
        }
    }

    printf("\nTotal prime numbers generated: %d\n", count);
}

int main()
{
    generatePrimes();
    return 0;
}