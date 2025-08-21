//Falcon-180B DATASET v1.0 Category: Encryption ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_INPUT_LENGTH 1024

void encrypt(char* input, char* key) {
    int key_length = strlen(key);
    int input_length = strlen(input);
    char encrypted[input_length + 1];
    int i, j;

    for (i = 0, j = 0; i < input_length; i++) {
        encrypted[i] = input[i];
        if (isalpha(encrypted[i])) {
            encrypted[i] = toupper(encrypted[i]);
            encrypted[i] = ((encrypted[i] - 65 + key_length) % 26) + 65;
        }
    }
    encrypted[input_length] = '\0';

    printf("Encrypted text: %s\n", encrypted);
}

void decrypt(char* input, char* key) {
    int key_length = strlen(key);
    int input_length = strlen(input);
    char decrypted[input_length + 1];
    int i, j;

    for (i = 0, j = 0; i < input_length; i++) {
        decrypted[i] = input[i];
        if (isalpha(decrypted[i])) {
            decrypted[i] = toupper(decrypted[i]);
            decrypted[i] = ((decrypted[i] - 65 - key_length + 26) % 26) + 65;
        }
    }
    decrypted[input_length] = '\0';

    printf("Decrypted text: %s\n", decrypted);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter the text to encrypt: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_LENGTH, stdin);
    key[strcspn(key, "\n")] = '\0';

    encrypt(input, key);
    decrypt(input, key);

    return 0;
}