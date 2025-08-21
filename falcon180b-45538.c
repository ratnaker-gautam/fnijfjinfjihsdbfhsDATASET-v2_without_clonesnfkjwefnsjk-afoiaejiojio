//Falcon-180B DATASET v1.0 Category: Encryption ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_INPUT_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int rounds;
} encryption_params;

void generate_key(char* key, int key_length) {
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char* input, encryption_params* params) {
    char* key = params->key;
    int key_length = params->key_length;
    int rounds = params->rounds;

    char* output = malloc(strlen(input) + 1);
    strcpy(output, input);

    for (int i = 0; i < rounds; i++) {
        for (int j = 0; j < strlen(output); j++) {
            char c = output[j];
            int k = (j + i) % key_length;
            c ^= key[k];
            output[j] = c;
        }
    }

    printf("Encrypted text: %s\n", output);
}

void decrypt(char* input, encryption_params* params) {
    char* key = params->key;
    int key_length = params->key_length;
    int rounds = params->rounds;

    char* output = malloc(strlen(input) + 1);
    strcpy(output, input);

    for (int i = 0; i < rounds; i++) {
        for (int j = 0; j < strlen(output); j++) {
            char c = output[j];
            int k = (j + i) % key_length;
            c ^= key[k];
            output[j] = c;
        }
    }

    printf("Decrypted text: %s\n", output);
}

int main() {
    encryption_params params;
    params.key_length = 10;
    params.rounds = 3;
    generate_key(params.key, params.key_length);

    char* input = "Hello, world! ";
    encrypt(input, &params);
    decrypt(input, &params);

    return 0;
}