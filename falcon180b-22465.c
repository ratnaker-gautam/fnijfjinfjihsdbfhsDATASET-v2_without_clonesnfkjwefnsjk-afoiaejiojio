//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

// Function to generate a random key
void generate_key(int key[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

// Function to encrypt a message using the key
void encrypt(char message[], int key[], int size, char encrypted_message[]) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            encrypted_message[i] = (message[i] + key[i % size]) % 26 + 'A';
        } else {
            encrypted_message[i] = message[i];
        }
    }
}

// Function to decrypt an encrypted message using the key
void decrypt(char encrypted_message[], int key[], int size, char decrypted_message[]) {
    for (int i = 0; i < strlen(encrypted_message); i++) {
        if (isalpha(encrypted_message[i])) {
            decrypted_message[i] = (encrypted_message[i] - key[i % size] + 26) % 26 + 'A';
        } else {
            decrypted_message[i] = encrypted_message[i];
        }
    }
}

int main() {
    int key[MAX_SIZE];
    generate_key(key, 10); // Generate a random key with 10 characters
    printf("Key: ");
    for (int i = 0; i < 10; i++) {
        printf("%c", key[i]);
    }
    printf("\n");

    char message[] = "Hello, world!";
    char encrypted_message[MAX_SIZE];
    encrypt(message, key, 10, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    char decrypted_message[MAX_SIZE];
    decrypt(encrypted_message, key, 10, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}