//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

long gcd(long a, long b) {
    return (b == 0) ? a : gcd(b, a % b);
}

long extended_gcd(long a, long b, long *x, long *y) {
    if (a == 0)
        *x = 0, *y = 1;
    else {
        long x1, y1;
        extended_gcd(b % a, a, &x1, &y1);
        *x = y1 - (b / a) * x1;
        *y = x1;
    }
    return b;
}

long mod_inverse(long a, long m) {
    long x, y;
    long g = extended_gcd(a, m, &x, &y);
    if (g != 1)
        return -1; 
    return (x % m + m) % m; 
}

long power(long base, long exp, long mod) {
    long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

long generate_prime(int size) {
    long num;
    bool prime = false;
    while (!prime) {
        num = rand() % (1 << size) + (1 << (size - 1)); 
        prime = true; 
        for (long i = 2; i <= sqrt(num); i++) {
            if (num % i == 0) {
                prime = false;
                break;
            }
        }
    }
    return num;
}

void generate_key_pair(long *public_key, long *private_key, long *n) {
    long p = generate_prime(10);
    long q = generate_prime(10);
    *n = p * q;
    
    long phi = (p - 1) * (q - 1);
    *public_key = 3;
    while (gcd(*public_key, phi) != 1) {
        (*public_key)++;
    }
    *private_key = mod_inverse(*public_key, phi);
}

long encrypt(long plaintext, long public_key, long n) {
    return power(plaintext, public_key, n);
}

long decrypt(long ciphertext, long private_key, long n) {
    return power(ciphertext, private_key, n);
}

int main() {
    srand(time(NULL));
    
    long public_key, private_key, n;
    generate_key_pair(&public_key, &private_key, &n);
    
    printf("Public Key: %ld\n", public_key);
    printf("Private Key: %ld\n", private_key);
    printf("N: %ld\n", n);
    
    long message;
    printf("Enter a message (should be less than %ld): ", n);
    scanf("%ld", &message);
    if (message >= n) {
        printf("Message should be less than N. Exiting.\n");
        return 1;
    }
    
    long encrypted = encrypt(message, public_key, n);
    printf("Encrypted Message: %ld\n", encrypted);
    
    long decrypted = decrypt(encrypted, private_key, n);
    printf("Decrypted Message: %ld\n", decrypted);
    
    return 0;
}