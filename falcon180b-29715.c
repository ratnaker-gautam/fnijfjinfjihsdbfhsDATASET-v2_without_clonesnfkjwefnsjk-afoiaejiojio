//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_SIZE 16
#define MAX_MESSAGE_SIZE 1000
#define BLOCK_SIZE 8

typedef struct {
    char key[MAX_KEY_SIZE];
    char message[MAX_MESSAGE_SIZE];
} Cipher;

void generate_random_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        char c = rand() % 26 + 'a';
        key[i] = toupper(c);
    }
}

void generate_random_message(char* message) {
    srand(time(NULL));
    for (int i = 0; i < MAX_MESSAGE_SIZE; i++) {
        char c = rand() % 26 + 'a';
        message[i] = toupper(c);
    }
}

void encrypt(Cipher* cipher) {
    int i, j, key_index = 0;
    for (i = 0; i < strlen(cipher->message); i++) {
        cipher->message[i] = cipher->message[i] + cipher->key[key_index];
        key_index = (key_index + 1) % MAX_KEY_SIZE;
    }
}

void decrypt(Cipher* cipher) {
    int i, j, key_index = 0;
    for (i = 0; i < strlen(cipher->message); i++) {
        cipher->message[i] = cipher->message[i] - cipher->key[key_index];
        key_index = (key_index + 1) % MAX_KEY_SIZE;
    }
}

int main() {
    Cipher cipher;
    generate_random_key(cipher.key);
    generate_random_message(cipher.message);

    printf("Message: %s\n", cipher.message);
    encrypt(&cipher);
    printf("Encrypted message: %s\n", cipher.message);
    decrypt(&cipher);
    printf("Decrypted message: %s\n", cipher.message);

    return 0;
}