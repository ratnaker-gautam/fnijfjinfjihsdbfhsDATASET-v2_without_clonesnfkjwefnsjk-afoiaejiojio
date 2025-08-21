//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 1024

void generate_random_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 256;
    }
}

void generate_random_message(char* message, int length) {
    for (int i = 0; i < length; i++) {
        message[i] = rand() % 256;
    }
}

void encrypt_message(char* message, char* key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char encrypted_message[message_length];

    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = message[i] ^ key[i % key_length];
    }

    strcpy(message, encrypted_message);
}

void decrypt_message(char* message, char* key) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    char decrypted_message[message_length];

    for (int i = 0; i < message_length; i++) {
        decrypted_message[i] = message[i] ^ key[i % key_length];
    }

    strcpy(message, decrypted_message);
}

int main() {
    srand(time(NULL));

    char key[MAX_KEY_LENGTH];
    generate_random_key(key, MAX_KEY_LENGTH);

    char message[MAX_MESSAGE_LENGTH];
    generate_random_message(message, MAX_MESSAGE_LENGTH);

    encrypt_message(message, key);

    printf("Encrypted message: %s\n", message);

    decrypt_message(message, key);

    printf("Decrypted message: %s\n", message);

    return 0;
}