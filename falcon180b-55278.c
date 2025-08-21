//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000
#define ALPHABET_SIZE 26
#define KEY_SIZE 16

void generate_key(char *key) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = (char) (rand() % 26 + 'a');
    }
}

void generate_message(char *message) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        message[i] = (char) (rand() % 26 + 'a');
    }
    message[MAX_SIZE - 1] = '\0';
}

void encrypt(char *message, char *key) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++, j++) {
        if (j == KEY_SIZE) {
            j = 0;
        }
        message[i] = (char) ((int) message[i] + (int) key[j] - 2 * 'a' + 'a');
    }
}

void decrypt(char *ciphertext, char *key) {
    int i, j;
    for (i = 0, j = 0; ciphertext[i]!= '\0'; i++, j++) {
        if (j == KEY_SIZE) {
            j = 0;
        }
        ciphertext[i] = (char) ((int) ciphertext[i] - (int) key[j] - 2 * 'a' + 'a');
    }
}

int main() {
    srand(time(NULL));
    char message[MAX_SIZE];
    char key[KEY_SIZE];
    generate_message(message);
    printf("Original message: %s\n", message);
    generate_key(key);
    printf("Encryption key: %s\n", key);
    encrypt(message, key);
    printf("Encrypted message: %s\n", message);
    decrypt(message, key);
    printf("Decrypted message: %s\n", message);
    return 0;
}