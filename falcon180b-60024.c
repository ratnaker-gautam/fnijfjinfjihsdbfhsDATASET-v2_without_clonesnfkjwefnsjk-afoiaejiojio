//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10000
#define PRIME_NUM 101

int is_prime(int num)
{
    if (num <= 1)
        return 0;

    for (int i = 2; i * i <= num; i++)
    {
        if (num % i == 0)
            return 0;
    }

    return 1;
}

int generate_prime(int num)
{
    while (1)
    {
        num++;

        if (is_prime(num))
            return num;
    }
}

void generate_keys()
{
    int p, q;
    int n, phi_n;

    srand(time(NULL));

    do
    {
        p = generate_prime(rand() % MAX_NUM + 1);
        q = generate_prime(rand() % MAX_NUM + 1);
    } while (p == q);

    n = p * q;
    phi_n = (p - 1) * (q - 1);

    printf("Public Key (n, e): (%d, %d)\n", n, PRIME_NUM);
    printf("Private Key (n, d): (%d, %d)\n", n, (int)pow(PRIME_NUM, -1) % phi_n);
}

int main()
{
    generate_keys();

    return 0;
}