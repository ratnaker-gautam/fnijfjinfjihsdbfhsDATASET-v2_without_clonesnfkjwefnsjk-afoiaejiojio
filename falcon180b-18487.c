//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PRIME_NUM 101
#define MAX_NUM 100
#define RANGE (PRIME_NUM - 1)

/* Function to check if a number is prime */
int isPrime(int num) {
    int i;
    for (i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

/* Function to generate random prime numbers */
int generatePrime(int *num) {
    int i;
    for (i = 0; i < MAX_NUM; i++) {
        if (isPrime(i)) {
            *num = i;
            return 1;
        }
    }
    return 0;
}

/* Function to generate public and private keys */
void generateKeys(int prime1, int prime2) {
    int e, d;
    printf("Enter a number between 1 and %d: ", RANGE);
    scanf("%d", &e);
    while (e < 1 || e == prime1 || e == prime2) {
        printf("Invalid value for e. Please enter another number: ");
        scanf("%d", &e);
    }
    d = (prime1 - 1) * (prime2 - 1) % RANGE;
    printf("Public key: (%d, %d)\n", prime1, e);
    printf("Private key: (%d, %d)\n", prime2, d);
}

/* Function to encrypt a message */
int encrypt(int message, int prime1, int e) {
    return (int)pow(message, e) % prime1;
}

/* Function to decrypt a message */
int decrypt(int cipher, int prime2, int d) {
    return (int)pow(cipher, d) % prime2;
}

int main() {
    int prime1, prime2, e, d, message, cipher;
    srand(time(NULL));
    if (!generatePrime(&prime1)) {
        printf("Error: Unable to generate prime number.\n");
        return 1;
    }
    if (!generatePrime(&prime2)) {
        printf("Error: Unable to generate prime number.\n");
        return 1;
    }
    generateKeys(prime1, prime2);
    printf("Enter a message to encrypt: ");
    scanf("%d", &message);
    cipher = encrypt(message, prime1, e);
    printf("Encrypted message: %d\n", cipher);
    printf("Enter the encrypted message to decrypt: ");
    scanf("%d", &cipher);
    message = decrypt(cipher, prime2, d);
    printf("Decrypted message: %d\n", message);
    return 0;
}