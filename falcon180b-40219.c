//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 1024
#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 1024

void generate_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[key_size] = '\0';
}

void encrypt(char* input, char* key, char* output) {
    int input_size = strlen(input);
    int key_size = strlen(key);
    int output_size = input_size + 1;
    char* output_ptr = output;
    for (int i = 0; i < input_size; i++) {
        if (isalpha(input[i])) {
            if (isupper(input[i])) {
                output_ptr[i] = 'A' + ((input[i] - 'A' + key[i % key_size] - 'A') % 26);
            } else {
                output_ptr[i] = 'a' + ((input[i] - 'a' + key[i % key_size] - 'a') % 26);
            }
        } else {
            output_ptr[i] = input[i];
        }
    }
    output_ptr[input_size] = '\0';
}

void decrypt(char* input, char* key, char* output) {
    int input_size = strlen(input);
    int key_size = strlen(key);
    int output_size = input_size + 1;
    char* output_ptr = output;
    for (int i = 0; i < input_size; i++) {
        if (isalpha(input[i])) {
            if (isupper(input[i])) {
                output_ptr[i] = 'A' + ((input[i] - 'A' - key[i % key_size] + 26) % 26);
            } else {
                output_ptr[i] = 'a' + ((input[i] - 'a' - key[i % key_size] + 26) % 26);
            }
        } else {
            output_ptr[i] = input[i];
        }
    }
    output_ptr[input_size] = '\0';
}

int main() {
    char input[MAX_INPUT_SIZE];
    char key[MAX_KEY_SIZE];
    char output[MAX_OUTPUT_SIZE];

    // Generate key
    generate_key(key, MAX_KEY_SIZE);

    // Encrypt input
    printf("Enter input to encrypt: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    encrypt(input, key, output);
    printf("Encrypted message: %s\n", output);

    // Decrypt output
    decrypt(output, key, input);
    printf("Decrypted message: %s\n", input);

    return 0;
}