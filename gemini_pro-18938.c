//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PRIME 1000000

int primes[MAX_PRIME];
int num_primes = 0;

void sieve()
{
    int i, j;

    for (i = 2; i < MAX_PRIME; i++)
    {
        if (primes[i] == 0)
        {
            primes[i] = 1;
            for (j = i * i; j < MAX_PRIME; j += i)
            {
                primes[j] = 2;
            }
        }
    }

    for (i = 2; i < MAX_PRIME; i++)
    {
        if (primes[i] == 1)
        {
            num_primes++;
        }
    }
}

int gcd(int a, int b)
{
    if (b == 0)
    {
        return a;
    }
    else
    {
        return gcd(b, a % b);
    }
}

int modpow(int base, int exponent, int modulus)
{
    if (exponent == 0)
    {
        return 1;
    }
    else if (exponent == 1)
    {
        return base;
    }
    else if (exponent % 2 == 0)
    {
        int half_power = modpow(base, exponent / 2, modulus);
        return (half_power * half_power) % modulus;
    }
    else
    {
        return (base * modpow(base, exponent - 1, modulus)) % modulus;
    }
}

int generate_prime_number()
{
    int prime;

    do
    {
        prime = rand() % MAX_PRIME;
    } while (primes[prime] != 1);

    return prime;
}

int generate_public_key(int p, int q)
{
    int n = p * q;
    int phi_n = (p - 1) * (q - 1);
    int e;

    do
    {
        e = rand() % phi_n;
    } while (gcd(e, phi_n) != 1);

    printf("Public Key (n, e): (%d, %d)\n", n, e);

    return e;
}

int generate_private_key(int e, int phi_n)
{
    int d;

    d = modpow(e, -1, phi_n);

    printf("Private Key (d): %d\n", d);

    return d;
}

int encrypt(int message, int e, int n)
{
    return modpow(message, e, n);
}

int decrypt(int ciphertext, int d, int n)
{
    return modpow(ciphertext, d, n);
}

int main()
{
    int p, q, e, d, message, ciphertext;
    char buffer[1024];

    sieve();

    printf("Enter two prime numbers (p and q): ");
    scanf("%d %d", &p, &q);

    e = generate_public_key(p, q);
    d = generate_private_key(e, (p - 1) * (q - 1));

    printf("Enter the message to encrypt: ");
    scanf("%s", buffer);

    for (int i = 0; i < strlen(buffer); i++)
    {
        message = buffer[i];
        ciphertext = encrypt(message, e, p * q);
        printf("%c", ciphertext);
    }

    printf("\n");

    printf("Enter the ciphertext to decrypt: ");
    scanf("%s", buffer);

    for (int i = 0; i < strlen(buffer); i++)
    {
        ciphertext = buffer[i];
        message = decrypt(ciphertext, d, p * q);
        printf("%c", message);
    }

    printf("\n");

    return 0;
}