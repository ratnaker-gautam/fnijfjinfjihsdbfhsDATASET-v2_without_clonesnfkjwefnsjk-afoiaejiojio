//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define SIZE 1024

int generate_key(int key[SIZE]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
    return 0;
}

void encrypt(char message[SIZE], int key[SIZE]) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' + key[i % SIZE]) % 26 + 'A';
        }
    }
}

void decrypt(char message[SIZE], int key[SIZE]) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            message[i] = (message[i] - 'A' - key[i % SIZE] + 26) % 26 + 'A';
        }
    }
}

int main() {
    char message[SIZE];
    int key[SIZE];
    int choice;

    printf("Enter the message to encrypt: ");
    fgets(message, SIZE, stdin);

    printf("Enter the key (26 uppercase letters): ");
    fgets(message, SIZE, stdin);

    generate_key(key);

    printf("Encrypted message: %s\n", message);
    encrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}