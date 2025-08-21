//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8

void generate_key(char* key) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char* message, char* key) {
    int message_length = strlen(message);
    int key_index = 0;

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            char base = 'a';

            if (isupper(message[i])) {
                base = 'A';
            }

            message[i] = (message[i] - base + key[key_index]) % 26 + base;

            key_index++;

            if (key_index >= KEY_SIZE) {
                key_index = 0;
            }
        }
    }
}

void decrypt(char* message, char* key) {
    int message_length = strlen(message);
    int key_index = 0;

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            char base = 'a';

            if (isupper(message[i])) {
                base = 'A';
            }

            message[i] = (message[i] - key[key_index] + 26) % 26 + base;

            key_index++;

            if (key_index >= KEY_SIZE) {
                key_index = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    char message[1000] = "Hello, world! This is a test message. ";
    char key[KEY_SIZE];

    generate_key(key);
    printf("Key: %s\n", key);

    encrypt(message, key);
    printf("Encrypted message: %s\n", message);

    decrypt(message, key);
    printf("Decrypted message: %s\n", message);

    return 0;
}