//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define KEY_SIZE 16

void generate_key(char key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void generate_message(char message[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        message[i] = rand() % 26 + 'a';
    }
}

void encrypt(char message[SIZE], char key[KEY_SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        message[i] = (message[i] - 'a' + key[i % KEY_SIZE] - 'a') % 26 + 'a';
    }
}

void decrypt(char message[SIZE], char key[KEY_SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        message[i] = (message[i] - 'a' - key[i % KEY_SIZE] + 26) % 26 + 'a';
    }
}

int main() {
    srand(time(NULL));

    char message[SIZE];
    generate_message(message);

    char key[KEY_SIZE];
    generate_key(key);

    printf("Original message: %s\n", message);

    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}