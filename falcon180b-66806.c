//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 32
#define MAX_MSG_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    int rounds;
} encryption_params;

void generate_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        char c = rand() % 26 + 'a';
        key[i] = c;
    }
    key[key_size] = '\0';
}

void encrypt(char* message, encryption_params* params) {
    int message_size = strlen(message);
    int key_size = params->key_size;
    int rounds = params->rounds;

    char key[MAX_KEY_SIZE];
    generate_key(key, key_size);

    char* encrypted_message = malloc(message_size + 1);
    encrypted_message[0] = '\0';

    for (int i = 0; i < message_size; i++) {
        char c = message[i];
        char k = key[i % key_size];
        encrypted_message[i] = c ^ k;
    }

    int j = 0;
    for (int i = 0; i < message_size; i++) {
        char c = encrypted_message[i];
        for (int k = 0; k < rounds; k++) {
            char key_index = (j + i) % key_size;
            char k = key[key_index];
            c ^= k;
            j++;
        }
        encrypted_message[i] = c;
    }

    encrypted_message[message_size] = '\0';

    printf("Encrypted message: %s\n", encrypted_message);
}

void decrypt(char* encrypted_message, encryption_params* params) {
    int message_size = strlen(encrypted_message);
    int key_size = params->key_size;
    int rounds = params->rounds;

    char key[MAX_KEY_SIZE];
    generate_key(key, key_size);

    char* decrypted_message = malloc(message_size + 1);
    decrypted_message[0] = '\0';

    for (int i = 0; i < message_size; i++) {
        char c = encrypted_message[i];
        char k = key[i % key_size];
        decrypted_message[i] = c ^ k;
    }

    int j = 0;
    for (int i = 0; i < message_size; i++) {
        char c = decrypted_message[i];
        for (int k = 0; k < rounds; k++) {
            char key_index = (j + i) % key_size;
            char k = key[key_index];
            c ^= k;
            j++;
        }
        decrypted_message[i] = c;
    }

    decrypted_message[message_size] = '\0';

    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    encryption_params params;
    params.key_size = 16;
    params.rounds = 3;

    char message[] = "This is a secret message!";
    encrypt(message, &params);

    return 0;
}