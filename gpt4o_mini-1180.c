//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// For error checking and input
#define MAX_PRIMES 100

typedef struct Knight {
    int prime;
    int exponent;
    long long n;
} Knight;

int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

void generate_prime_knights(Knight *knights, int *count) {
    for (int i = 2, idx = 0; idx < MAX_PRIMES; i++) {
        if (is_prime(i)) {
            knights[idx].prime = i;
            knights[idx].exponent = 0; // exponent is initially zero
            idx++;
        }
    }
    *count = count_prime_knights(knights);
}

int count_prime_knights(Knight *knights) {
    int count = 0;
    for (int i = 0; i < MAX_PRIMES; i++) {
        if (knights[i].prime == 0) break; 
        count++; 
    }
    return count;
}

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

long long mod_inverse(long long e, long long phi) {
    for (long long d = 1; d < phi; d++) {
        if ((e * d) % phi == 1) {
            return d;
        }
    }
    return -1; // not found
}

void generate_knights_key(Knight *knights, int count, long long *e, long long *d, long long *n) {
    if (count < 2) {
        printf("Need at least 2 knights.\n");
        return;
    }

    long long p = knights[0].prime;
    long long q = knights[1].prime;
    *n = p * q;
    long long phi = (p - 1) * (q - 1);
    
    // Choose e
    *e = 3; // Commonly used public exponent
    while (gcd(*e, phi) != 1) {
        (*e)++;
    }

    // Calculate d
    *d = mod_inverse(*e, phi);
}

long long encrypt(long long msg, long long e, long long n) {
    long long res = 1;
    for (long long i = 0; i < e; i++) {
        res = (res * msg) % n;
    }
    return res;
}

long long decrypt(long long cipher, long long d, long long n) {
    long long res = 1;
    for (long long i = 0; i < d; i++) {
        res = (res * cipher) % n;
    }
    return res;
}

int main() {
    Knight knights[MAX_PRIMES];
    int knight_count = 0;

    printf("Gathering magical prime knights...\n");
    generate_prime_knights(knights, &knight_count);

    long long e, d, n;
    generate_knights_key(knights, knight_count, &e, &d, &n);

    printf("Chosen knights for the quest:\n");
    printf("Knight 1: %d\n", knights[0].prime);
    printf("Knight 2: %d\n", knights[1].prime);
    printf("Public Key (e, n): (%lld, %lld)\n", e, n);
    printf("Private Key (d): %lld\n", d);

    long long message;
    printf("Enter message (as integer): ");
    scanf("%lld", &message);

    long long cipher = encrypt(message, e, n);
    printf("Encrypted message (cipher): %lld\n", cipher);

    long long decrypted_msg = decrypt(cipher, d, n);
    printf("Decrypted message: %lld\n", decrypted_msg);

    return 0;
}