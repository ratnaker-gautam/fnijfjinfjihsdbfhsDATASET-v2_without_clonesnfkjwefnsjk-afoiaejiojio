//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PRIMES 10

int is_prime(int num) {
    int i;
    for (i = 2; i < num; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int generate_primes(int primes[], int num_primes) {
    int i, j;
    for (i = 0; i < num_primes; i++) {
        primes[i] = rand() % 1000;
    }
    for (i = 0; i < num_primes; i++) {
        for (j = i + 1; j < num_primes; j++) {
            while (!is_prime(primes[j])) {
                primes[j] = rand() % 1000;
            }
        }
    }
    return 1;
}

int main() {
    int i, j;
    int num_primes = NUM_PRIMES;
    int primes[NUM_PRIMES];
    int public_key[NUM_PRIMES];
    int private_key[NUM_PRIMES];

    // Generate prime numbers
    generate_primes(primes, num_primes);

    // Calculate public key
    for (i = 0; i < num_primes; i++) {
        public_key[i] = primes[i];
    }

    // Calculate private key
    for (i = 0; i < num_primes; i++) {
        private_key[i] = primes[i] - 1;
    }

    // Encryption
    int message = 12345;
    int encrypted_message = 1;
    for (i = 0; i < num_primes; i++) {
        encrypted_message *= public_key[i] % message;
    }

    // Decryption
    int decrypted_message = 1;
    for (i = num_primes - 1; i >= 0; i--) {
        decrypted_message *= private_key[i] % encrypted_message;
    }

    printf("Message: %d\n", message);
    printf("Encrypted Message: %d\n", encrypted_message);
    printf("Decrypted Message: %d\n", decrypted_message);

    return 0;
}