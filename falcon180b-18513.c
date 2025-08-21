//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define KEY_SIZE 16

void generate_key(char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void shift_key(char *key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = ((key[i] - 'a' + 1) % 26) + 'a';
    }
}

void encrypt(char *message, char *key) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = ((message[i] - 'a' + 1) * (key[i % KEY_SIZE] - 'a' + 1)) % 26 + 'a';
        }
    }
}

void decrypt(char *message, char *key) {
    for (int i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = ((message[i] - 'a' + 1) / (key[i % KEY_SIZE] - 'a' + 1)) % 26 + 'a';
        }
    }
}

int main() {
    char message[SIZE];
    char key[KEY_SIZE];

    printf("Enter a message to encrypt: ");
    fgets(message, SIZE, stdin);

    generate_key(key);
    shift_key(key);

    encrypt(message, key);

    printf("Encrypted message: %s\n", message);

    decrypt(message, key);

    printf("Decrypted message: %s\n", message);

    return 0;
}