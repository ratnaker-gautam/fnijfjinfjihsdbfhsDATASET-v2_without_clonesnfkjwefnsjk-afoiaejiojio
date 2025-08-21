//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_INPUT_LENGTH 1000
#define MAX_OUTPUT_LENGTH (MAX_INPUT_LENGTH + 1)

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int is_encrypt;
} encryption_t;

void generate_key(encryption_t *encryption) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int charset_length = strlen(charset);
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        encryption->key[i] = charset[rand() % charset_length];
    }
    encryption->key_length = MAX_KEY_LENGTH;
}

void encrypt(char *input, encryption_t *encryption) {
    for (int i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            input[i] = toupper(input[i]) + 'A' - 'A';
        } else {
            input[i] = input[i] + 'A' - 'A';
        }
    }
    for (int i = 0; i < encryption->key_length; i++) {
        input[i] ^= encryption->key[i];
    }
}

void decrypt(char *input, encryption_t *encryption) {
    for (int i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            input[i] = 'A' + (input[i] - 'A') - 65;
        } else {
            input[i] = 'A' + (input[i] - 'A') - 65;
        }
    }
    for (int i = 0; i < encryption->key_length; i++) {
        input[i] ^= encryption->key[i];
    }
}

int main() {
    encryption_t encryption;
    generate_key(&encryption);

    char input[MAX_INPUT_LENGTH];
    printf("Enter the message to encrypt: ");
    scanf("%s", input);

    encryption.is_encrypt = 1;
    encrypt(input, &encryption);
    printf("Encrypted message: %s\n", input);

    encryption.is_encrypt = 0;
    decrypt(input, &encryption);
    printf("Decrypted message: %s\n", input);

    return 0;
}