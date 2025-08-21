//Falcon-180B DATASET v1.0 Category: Encryption ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 64
#define MAX_INPUT_SIZE 1024

typedef struct {
    int key[MAX_KEY_SIZE];
    int key_size;
} Key;

void generate_key(Key *key) {
    int i;
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        key->key[i] = rand() % 256;
    }
    key->key_size = rand() % (MAX_KEY_SIZE - 1) + 1;
}

void encrypt(Key *key, char *input, char *output) {
    int i, j;
    for (i = 0, j = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            output[j++] = (input[i] + key->key[i % key->key_size]) % 256;
        } else {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';
}

void decrypt(Key *key, char *input, char *output) {
    int i, j;
    for (i = 0, j = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            output[j++] = ((input[i] - key->key[i % key->key_size] + 256) % 256);
        } else {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';
}

int main() {
    Key key;
    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE];

    printf("Enter a message to encrypt: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    generate_key(&key);

    encrypt(&key, input, output);

    printf("Encrypted message: %s\n", output);

    decrypt(&key, output, input);

    printf("Decrypted message: %s\n", input);

    return 0;
}