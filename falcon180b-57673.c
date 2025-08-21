//Falcon-180B DATASET v1.0 Category: Encryption ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_KEY_SIZE 64
#define MAX_MESSAGE_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    int rounds;
} encryption_params;

void generate_random_key(char* key, int key_size) {
    int i;
    for (i = 0; i < key_size; i++) {
        key[i] = (char) rand() % 26 + 'a';
    }
}

int main() {
    encryption_params params;
    char message[MAX_MESSAGE_SIZE];
    char encrypted_message[MAX_MESSAGE_SIZE];
    char key[MAX_KEY_SIZE];
    int key_size, rounds;
    int message_size;

    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    message_size = strlen(message);

    printf("Enter key size (1-64): ");
    scanf("%d", &key_size);

    generate_random_key(key, key_size);

    printf("Enter number of rounds (1-100): ");
    scanf("%d", &rounds);

    params.key_size = key_size;
    params.rounds = rounds;
    strcpy(params.key, key);

    printf("Encrypting message...\n");
    encrypt(message, encrypted_message, message_size, &params);

    printf("Encrypted message: %s\n", encrypted_message);

    return 0;
}

void encrypt(char* message, char* encrypted_message, int message_size, encryption_params* params) {
    int i, j, k;
    char key[MAX_KEY_SIZE];
    strcpy(key, params->key);

    for (i = 0; i < message_size; i++) {
        if (isalpha(message[i])) {
            message[i] = toupper(message[i]);
        }
    }

    for (i = 0; i < params->key_size; i++) {
        key[i] = toupper(key[i]);
    }

    for (i = 0; i < message_size; i++) {
        for (j = 0; j < params->rounds; j++) {
            encrypted_message[i] = message[i] ^ key[j % params->key_size];
        }
    }
}