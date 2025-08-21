//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 100

void generate_random_string(char* str, int length) {
    for (int i = 0; i < length; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[length] = '\0';
}

void encrypt_string(char* str, int key) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        str[i] = str[i] ^ key;
    }
}

void decrypt_string(char* str, int key) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        str[i] = str[i] ^ key;
    }
}

int main() {
    char input_string[MAX_LENGTH];
    char encrypted_string[MAX_LENGTH];
    char decrypted_string[MAX_LENGTH];
    int key;

    // Generate a random string
    generate_random_string(input_string, rand() % MAX_LENGTH + 1);
    printf("Input string: %s\n", input_string);

    // Encrypt the string using XOR with a random key
    key = rand() % 256;
    printf("Encrypting string with key: %d\n", key);
    encrypt_string(input_string, key);
    printf("Encrypted string: %s\n", input_string);

    // Decrypt the string using XOR with the same key
    decrypt_string(input_string, key);
    printf("Decrypted string: %s\n", input_string);

    return 0;
}