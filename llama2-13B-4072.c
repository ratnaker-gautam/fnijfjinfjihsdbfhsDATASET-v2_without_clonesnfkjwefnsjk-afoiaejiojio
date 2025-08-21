//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 10
#define MESSAGE_SIZE 25

void encrypt(char *message, char *key);
void decrypt(char *ciphertext, char *key);

int main() {
    char message[MESSAGE_SIZE];
    char key[KEY_SIZE];
    char ciphertext[MESSAGE_SIZE];

    // Generate a random key
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = (char)rand() % 26 + 'a';
    }

    // Generate a random message
    for (int i = 0; i < MESSAGE_SIZE; i++) {
        message[i] = (char)rand() % 26 + 'a';
    }

    // Encrypt the message
    encrypt(message, key);

    // Print the ciphertext
    printf("Encrypted message: %s\n", ciphertext);

    // Decrypt the ciphertext
    decrypt(ciphertext, key);

    // Print the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}

void encrypt(char *message, char *key) {
    int i, j;
    char temp;

    for (i = 0; i < MESSAGE_SIZE; i++) {
        temp = message[i];
        for (j = 0; j < KEY_SIZE; j++) {
            temp = (temp + key[j]) % 26;
        }
        message[i] = temp;
    }
}

void decrypt(char *ciphertext, char *key) {
    int i, j;
    char temp;

    for (i = 0; i < MESSAGE_SIZE; i++) {
        temp = ciphertext[i];
        for (j = 0; j < KEY_SIZE; j++) {
            temp = (temp - key[j]) % 26;
        }
        ciphertext[i] = temp;
    }
}