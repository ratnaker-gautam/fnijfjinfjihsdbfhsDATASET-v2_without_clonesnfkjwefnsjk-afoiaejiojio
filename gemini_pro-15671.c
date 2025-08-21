//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: paranoid
// Paranoia Prime Number Generator (PPPNG)

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PRIME_COUNT 1000000 // Paranoia: one million primes should be enough

// Prototypes, because paranoia demands it
int is_prime(int n);
void generate_primes(int *primes, int *count);
void print_primes(const int *primes, int count);

int main(int argc, const char **argv)
{
    // paranoia is always watching
    if (argc != 1 || argv[1] == NULL)
    {
        fprintf(stderr, "Usage: pppng\n");
        return EXIT_FAILURE;
    }

    // allocate space for the primes, generously
    int *primes = malloc(sizeof(int) * MAX_PRIME_COUNT);
    if (primes == NULL)
    {
        fprintf(stderr, "Error: malloc failed\n");
        return EXIT_FAILURE;
    }

    // paranoia is patient
    int count = 0;
    generate_primes(primes, &count);

    // paranoia is proud
    printf("Found %d prime numbers:\n", count);
    print_primes(primes, count);

    // paranoia is paranoid
    free(primes);

    return EXIT_SUCCESS;
}

int is_prime(int n)
{
    // paranoia is vigilant
    if (n <= 1)
        return 0;

    // paranoia is suspicious
    for (int i = 2; i <= sqrt(n); i++)
    {
        if (n % i == 0)
            return 0;
    }

    // paranoia is smug
    return 1;
}

void generate_primes(int *primes, int *count)
{
    // paranoia is efficient
    int i = 2;

    // paranoia is meticulous
    while (*count < MAX_PRIME_COUNT)
    {
        // paranoia is vigilant
        if (is_prime(i))
        {
            primes[(*count)++] = i;
        }

        // paranoia is relentless
        i++;
    }
}

void print_primes(const int *primes, int count)
{
    // paranoia is cautious
    int i;

    // paranoia is elegant
    for (i = 0; i < count; i++)
    {
        if (i % 10 == 0)
            printf("\n");

        printf("%10d", primes[i]);
    }

    // paranoia is meticulous
    printf("\n");
}