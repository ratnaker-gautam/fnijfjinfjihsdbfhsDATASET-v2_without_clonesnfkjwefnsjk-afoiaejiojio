//Falcon-180B DATASET v1.0 Category: Encryption ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 64
#define MAX_MESSAGE_SIZE 1024

struct {
    char key[MAX_KEY_SIZE];
    char message[MAX_MESSAGE_SIZE];
    char encrypted_message[MAX_MESSAGE_SIZE];
} data;

void generate_random_key(char* key) {
    srand(time(NULL));

    for (int i = 0; i < strlen(key); i++) {
        key[i] = rand() % 26 + 'a';
    }

    key[strlen(key)] = '\0';
}

void encrypt_message(char* message, char* key) {
    int message_length = strlen(message);
    int key_index = 0;

    for (int i = 0; i < message_length; i++) {
        if (isalpha(message[i])) {
            message[i] = message[i] + (key[key_index] - 'a');
            key_index++;
            if (key_index >= strlen(key)) {
                key_index = 0;
            }
        }
    }
}

void decrypt_message(char* encrypted_message, char* key) {
    int encrypted_message_length = strlen(encrypted_message);
    int key_index = 0;

    for (int i = 0; i < encrypted_message_length; i++) {
        if (isalpha(encrypted_message[i])) {
            encrypted_message[i] = encrypted_message[i] - (key[key_index] - 'a') + 'a';
            key_index++;
            if (key_index >= strlen(key)) {
                key_index = 0;
            }
        }
    }
}

int main() {
    printf("Welcome to the futuristic encryption program!\n");

    printf("Enter your message: ");
    fgets(data.message, MAX_MESSAGE_SIZE, stdin);

    printf("Enter your key: ");
    fgets(data.key, MAX_KEY_SIZE, stdin);

    generate_random_key(data.key);

    encrypt_message(data.message, data.key);

    printf("Encrypted message: %s\n", data.encrypted_message);

    decrypt_message(data.encrypted_message, data.key);

    printf("Decrypted message: %s\n", data.encrypted_message);

    return 0;
}