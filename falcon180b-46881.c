//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 1000
#define PRIME_NUMBER 101

int generate_prime(int *prime, int size) {
    int i;
    srand(time(NULL));
    *prime = rand() % (size - 1) + 2;
    for (i = 2; i < *prime; i++) {
        if ((*prime % i) == 0) {
            return 0;
        }
    }
    return 1;
}

int generate_keys(int prime, int *public_key, int *private_key) {
    int i;
    for (i = 2; i < prime; i++) {
        if ((prime % i) == 0) {
            break;
        }
    }
    if (i == prime) {
        printf("Error: prime number is not suitable for key generation.\n");
        return 0;
    }
    *public_key = i;
    *private_key = (prime - 1) / i;
    return 1;
}

int encrypt(int plaintext, int public_key, int *ciphertext) {
    *ciphertext = (int)pow(plaintext, public_key) % PRIME_NUMBER;
    return 1;
}

int decrypt(int ciphertext, int private_key, int *plaintext) {
    *plaintext = (int)pow(ciphertext, private_key) % PRIME_NUMBER;
    return 1;
}

int main() {
    int prime, public_key, private_key, plaintext, ciphertext;
    if (!generate_prime(&prime, MAX_KEY_SIZE)) {
        return 0;
    }
    if (!generate_keys(prime, &public_key, &private_key)) {
        return 0;
    }
    printf("Enter plaintext: ");
    scanf("%d", &plaintext);
    encrypt(plaintext, public_key, &ciphertext);
    printf("Ciphertext: %d\n", ciphertext);
    decrypt(ciphertext, private_key, &plaintext);
    printf("Plaintext: %d\n", plaintext);
    return 0;
}