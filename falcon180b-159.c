//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024
#define PRIME 31

// Function to generate a random prime number
int generate_prime() {
    int num = rand() % MAX_SIZE;
    while (!is_prime(num)) {
        num = rand() % MAX_SIZE;
    }
    return num;
}

// Function to check if a number is prime
int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to generate public and private keys
void generate_keys(int *public_key, int *private_key) {
    *public_key = generate_prime();
    *private_key = generate_prime();
}

// Function to encrypt a message using the public key
void encrypt(char *message, int public_key, char *encrypted_message) {
    int message_length = strlen(message);
    int encrypted_length = message_length + 1;
    encrypted_message[encrypted_length - 1] = '\0';
    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i] ^ ((public_key * i) % MAX_SIZE);
    }
}

// Function to decrypt an encrypted message using the private key
void decrypt(char *encrypted_message, int private_key, char *decrypted_message) {
    int encrypted_length = strlen(encrypted_message);
    int decrypted_length = encrypted_length;
    decrypted_message[decrypted_length] = '\0';
    for (int i = 0; i < encrypted_length; i++) {
        decrypted_message[i] = encrypted_message[i] ^ ((private_key * i) % MAX_SIZE);
    }
}

int main() {
    int public_key, private_key;
    generate_keys(&public_key, &private_key);

    char message[] = "Hello, world!";
    char encrypted_message[MAX_SIZE];
    encrypt(message, public_key, encrypted_message);

    char decrypted_message[MAX_SIZE];
    decrypt(encrypted_message, private_key, decrypted_message);

    printf("Original message: %s\n", message);
    printf("Encrypted message: %s\n", encrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}