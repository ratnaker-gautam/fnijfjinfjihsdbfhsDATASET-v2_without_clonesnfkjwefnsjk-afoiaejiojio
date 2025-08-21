//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8
#define IV_LENGTH 16

void generate_key(char key[KEY_LENGTH]) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void generate_iv(char iv[IV_LENGTH]) {
    srand(time(NULL));
    for (int i = 0; i < IV_LENGTH; i++) {
        iv[i] = rand() % 26 + 'a';
    }
}

void encrypt(char* message, char key[KEY_LENGTH], char iv[IV_LENGTH]) {
    for (int i = 0; i < strlen(message); i++) {
        message[i] = message[i] ^ key[i % KEY_LENGTH];
    }
    for (int i = 0; i < strlen(message); i++) {
        int j = i % BLOCK_SIZE;
        if (j == 0) {
            iv[j] = iv[j] ^ message[i];
        } else {
            iv[j] = iv[j] ^ message[i];
            message[i] = iv[j - 1] ^ message[i];
        }
    }
}

void decrypt(char* ciphertext, char key[KEY_LENGTH], char iv[IV_LENGTH]) {
    for (int i = 0; i < strlen(ciphertext); i++) {
        ciphertext[i] = ciphertext[i] ^ key[i % KEY_LENGTH];
    }
    for (int i = 0; i < strlen(ciphertext); i++) {
        int j = i % BLOCK_SIZE;
        if (j == 0) {
            iv[j] = iv[j] ^ ciphertext[i];
        } else {
            iv[j] = iv[j] ^ ciphertext[i];
            ciphertext[i] = iv[j - 1] ^ ciphertext[i];
        }
    }
}

int main() {
    char message[1000];
    char ciphertext[1000];
    char key[KEY_LENGTH];
    char iv[IV_LENGTH];

    printf("Enter message to encrypt: ");
    fgets(message, sizeof(message), stdin);

    generate_key(key);
    generate_iv(iv);

    encrypt(message, key, iv);

    printf("Encrypted message: %s\n", ciphertext);

    decrypt(ciphertext, key, iv);

    printf("Decrypted message: %s\n", ciphertext);

    return 0;
}