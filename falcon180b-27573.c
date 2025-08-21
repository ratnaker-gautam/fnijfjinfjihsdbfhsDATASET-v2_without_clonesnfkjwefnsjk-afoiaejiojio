//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 256
#define MAX_MESSAGE_SIZE 1024

void generate_key(char *key, int key_size) {
    srand(time(NULL));
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char *message, int message_size, char *key, int key_size) {
    for (int i = 0; i < message_size; i++) {
        message[i] ^= key[i % key_size];
    }
}

void decrypt(char *message, int message_size, char *key, int key_size) {
    for (int i = 0; i < message_size; i++) {
        message[i] ^= key[i % key_size];
    }
}

int main() {
    char message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];

    printf("Enter a message to encrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    message[strcspn(message, "\n")] = '\0'; // remove newline character

    int message_size = strlen(message);
    int key_size = rand() % MAX_KEY_SIZE + 1;

    generate_key(key, key_size);

    printf("Encrypting message...\n");
    encrypt(message, message_size, key, key_size);

    printf("Encrypted message: %s\n", message);

    printf("Decrypting message...\n");
    decrypt(message, message_size, key, key_size);

    printf("Decrypted message: %s\n", message);

    return 0;
}