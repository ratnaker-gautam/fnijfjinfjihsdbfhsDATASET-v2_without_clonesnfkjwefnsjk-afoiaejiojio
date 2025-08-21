//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 64
#define MAX_MESSAGE_SIZE 1000
#define MAX_IV_SIZE 16

void generate_key(char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

void generate_iv(char *iv, int iv_size) {
    for (int i = 0; i < iv_size; i++) {
        iv[i] = rand() % 256;
    }
}

void encrypt(char *message, int message_size, char *key, char *iv) {
    char buffer[MAX_MESSAGE_SIZE];
    strcpy(buffer, message);
    for (int i = 0; i < message_size; i++) {
        buffer[i] ^= key[i % strlen(key)];
    }
    int j = 0;
    for (int i = 0; i < message_size; i++) {
        buffer[i] ^= iv[j++ % strlen(iv)];
    }
    strcpy(message, buffer);
}

void decrypt(char *message, int message_size, char *key, char *iv) {
    char buffer[MAX_MESSAGE_SIZE];
    strcpy(buffer, message);
    for (int i = 0; i < message_size; i++) {
        buffer[i] ^= iv[i % strlen(iv)];
    }
    int j = 0;
    for (int i = 0; i < message_size; i++) {
        buffer[i] ^= key[j++ % strlen(key)];
    }
    strcpy(message, buffer);
}

int main() {
    srand(time(NULL));
    char key[MAX_KEY_SIZE];
    char iv[MAX_IV_SIZE];
    char message[MAX_MESSAGE_SIZE];
    int message_size = 0;
    int key_size = MAX_KEY_SIZE;
    int iv_size = MAX_IV_SIZE;

    generate_key(key, key_size);
    generate_iv(iv, iv_size);

    printf("Enter a message to encrypt: ");
    scanf("%s", message);
    message_size = strlen(message);

    encrypt(message, message_size, key, iv);
    printf("Encrypted message: %s\n", message);

    decrypt(message, message_size, key, iv);
    printf("Decrypted message: %s\n", message);

    return 0;
}