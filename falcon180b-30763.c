//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 64

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        char c = rand() % 26 + 'a';
        key[i] = c;
    }
}

void encrypt(char* key, char* input, char* output) {
    for (int i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (isalpha(c)) {
            c = (c - 'a' + (key[(int)c % KEY_SIZE] - 'a')) % 26 + 'a';
        }
        output[i] = c;
    }
}

void decrypt(char* key, char* input, char* output) {
    for (int i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (isalpha(c)) {
            c = (c - 'a' + 25 - (key[(int)c % KEY_SIZE] - 'a')) % 26 + 'a';
        }
        output[i] = c;
    }
}

int main() {
    char key[KEY_SIZE];
    generate_key(key);

    char input[BLOCK_SIZE];
    printf("Enter message to encrypt: ");
    fgets(input, BLOCK_SIZE, stdin);

    char output[BLOCK_SIZE];
    encrypt(key, input, output);

    printf("Encrypted message: %s\n", output);

    char decrypted_output[BLOCK_SIZE];
    decrypt(key, output, decrypted_output);

    printf("Decrypted message: %s\n", decrypted_output);

    return 0;
}