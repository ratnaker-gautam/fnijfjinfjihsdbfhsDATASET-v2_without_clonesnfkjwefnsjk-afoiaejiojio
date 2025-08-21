//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define ROUNDS 16

void generate_key(unsigned char *key) {
    time_t now;
    time(&now);
    srand(now);

    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char *key, unsigned char *input, unsigned char *output) {
    for (int i = 0; i < strlen(input); i += BLOCK_SIZE) {
        for (int j = 0; j < ROUNDS; j++) {
            int index = i + j * BLOCK_SIZE;
            if (index >= strlen(input)) {
                break;
            }

            unsigned char plaintext = input[index];
            unsigned char ciphertext = plaintext ^ key[j];

            output[index] = ciphertext;
        }
    }
}

void decrypt(unsigned char *key, unsigned char *input, unsigned char *output) {
    for (int i = 0; i < strlen(input); i += BLOCK_SIZE) {
        for (int j = 0; j < ROUNDS; j++) {
            int index = i + j * BLOCK_SIZE;
            if (index >= strlen(input)) {
                break;
            }

            unsigned char ciphertext = input[index];
            unsigned char plaintext = ciphertext ^ key[j];

            output[index] = plaintext;
        }
    }
}

int main() {
    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char input[1000];
    printf("Enter input: ");
    scanf("%s", input);

    unsigned char output[1000];
    encrypt(key, input, output);

    printf("Encrypted output: %s\n", output);

    unsigned char decrypted_output[1000];
    decrypt(key, output, decrypted_output);

    printf("Decrypted output: %s\n", decrypted_output);

    return 0;
}