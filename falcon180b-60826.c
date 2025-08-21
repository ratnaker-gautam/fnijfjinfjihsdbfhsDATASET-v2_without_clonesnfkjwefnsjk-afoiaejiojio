//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16

void generate_key(char* key) {
    srand(time(0));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'A';
    }
}

void encrypt(char* message, char* key, char* ciphertext) {
    for (int i = 0; message[i]!= '\0'; i++) {
        if (message[i] >= 'A' && message[i] <= 'Z') {
            ciphertext[i] = message[i] + (key[i % KEY_SIZE] - 'A');
        } else {
            ciphertext[i] = message[i];
        }
    }
}

void decrypt(char* ciphertext, char* key, char* message) {
    for (int i = 0; ciphertext[i]!= '\0'; i++) {
        if (ciphertext[i] >= 'A' && ciphertext[i] <= 'Z') {
            message[i] = ciphertext[i] - (key[i % KEY_SIZE] - 'A');
        } else {
            message[i] = ciphertext[i];
        }
    }
}

int main() {
    char message[100];
    char key[KEY_SIZE];
    char ciphertext[100];

    printf("Enter a message: ");
    fgets(message, 100, stdin);

    generate_key(key);

    encrypt(message, key, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, message);

    printf("Decrypted message: %s\n", message);

    return 0;
}