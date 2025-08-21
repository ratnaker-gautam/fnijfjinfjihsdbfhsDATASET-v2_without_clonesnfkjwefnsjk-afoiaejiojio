//Falcon-180B DATASET v1.0 Category: Encryption ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SIZE 1000
#define KEY_SIZE 16

void generate_key(char key[], int size);
void encrypt(char message[], char key[], char encrypted[], int size);
void decrypt(char encrypted[], char key[], char message[], int size);

int main() {
    char message[MAX_SIZE];
    char key[KEY_SIZE];
    char encrypted[MAX_SIZE];
    int size;

    printf("Enter the message to be encrypted: ");
    fgets(message, MAX_SIZE, stdin);
    size = strlen(message);

    generate_key(key, KEY_SIZE);

    printf("Encrypting message...\n");
    encrypt(message, key, encrypted, size);
    printf("Encrypted message: %s\n", encrypted);

    printf("Decrypting message...\n");
    decrypt(encrypted, key, message, size);
    printf("Decrypted message: %s\n", message);

    return 0;
}

void generate_key(char key[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[size - 1] = '\0';
}

void encrypt(char message[], char key[], char encrypted[], int size) {
    int i, j, k;
    for (i = 0, j = 0; i < size; i++) {
        if (isalpha(message[i])) {
            encrypted[j] = (message[i] + key[i % KEY_SIZE]) % 26 + 'a';
            j++;
        } else {
            encrypted[j] = message[i];
            j++;
        }
    }
    encrypted[j] = '\0';
}

void decrypt(char encrypted[], char key[], char message[], int size) {
    int i, j, k;
    for (i = 0, j = 0; i < size; i++) {
        if (isalpha(encrypted[i])) {
            message[j] = (encrypted[i] - key[i % KEY_SIZE] + 26) % 26 + 'a';
            j++;
        } else {
            message[j] = encrypted[i];
            j++;
        }
    }
    message[j] = '\0';
}