//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define ROUNDS 1000

void generate_key(char* key) {
    time_t t;
    time(&t);
    srand(t);
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(char* input, char* key, char* output) {
    int input_len = strlen(input);
    int output_len = input_len + KEY_SIZE;
    output[output_len - 1] = '\0';

    for (int i = 0; i < input_len; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1] = {0};
        strncpy(block, input + i, BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            output[i + j + BLOCK_SIZE] = block[j] ^ key[j % KEY_SIZE];
        }
    }
}

void decrypt(char* input, char* key, char* output) {
    int input_len = strlen(input);
    int output_len = input_len - KEY_SIZE;
    output[output_len] = '\0';

    for (int i = 0; i < input_len; i += BLOCK_SIZE) {
        char block[BLOCK_SIZE + 1] = {0};
        strncpy(block, input + i, BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            output[i + j] = block[j] ^ key[j % KEY_SIZE];
        }
    }
}

int main() {
    char input[1000];
    char key[KEY_SIZE + 1];
    char output[1000];

    printf("Enter the message: ");
    fgets(input, sizeof(input), stdin);

    generate_key(key);

    encrypt(input, key, output);

    printf("Encrypted message: %s\n", output);

    decrypt(output, key, input);

    printf("Decrypted message: %s\n", input);

    return 0;
}