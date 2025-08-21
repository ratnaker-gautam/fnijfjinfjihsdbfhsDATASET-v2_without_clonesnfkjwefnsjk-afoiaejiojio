//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM_BITS 1024
#define ROUND_UP(n, d) (((n) + (d) - 1) / (d) * (d))

/* Generate two large prime numbers */
int generate_prime(unsigned long long *num, int num_bits) {
    unsigned long long n = rand() % (2 * num_bits) + 1;
    unsigned long long d = 2;
    int is_prime = 1;
    while (d * d <= n) {
        if (n % d == 0) {
            is_prime = 0;
            break;
        }
        d++;
    }
    if (is_prime) {
        *num = n;
        return 1;
    }
    return 0;
}

int main() {
    int num_bits = MAX_NUM_BITS;
    unsigned long long p, q, n, phi, d;
    unsigned long long e, d_inv;
    int is_prime;

    /* Generate two large prime numbers */
    is_prime = generate_prime(&p, num_bits);
    is_prime = generate_prime(&q, num_bits);

    /* Calculate the product of the two primes */
    n = p * q;

    /* Calculate Euler's totient function */
    phi = (p - 1) * (q - 1);

    /* Choose a random number e such that 1 < e < phi and e is relatively prime to phi */
    e = rand() % phi + 1;

    /* Calculate the inverse of e modulo phi */
    d_inv = pow(e, -1);

    /* Calculate the private key */
    d = (d_inv * (p - 1) + 1) % phi;

    /* Calculate the public key */
    unsigned long long N = p * q;
    unsigned long long F = (p - 1) * (q - 1);
    unsigned long long E = d % F;

    /* Print the public key */
    printf("Public Key:\n");
    printf("N = %llu\n", N);
    printf("E = %llu\n", E);

    /* Print the private key */
    printf("Private Key:\n");
    printf("d = %llu\n", d);

    return 0;
}