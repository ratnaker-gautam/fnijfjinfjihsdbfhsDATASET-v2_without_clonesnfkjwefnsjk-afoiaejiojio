//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 128
#define MAX_INPUT_LENGTH 1024

void encrypt(char *input, char *key) {
    int i, j, k;
    int input_length = strlen(input);
    int key_length = strlen(key);
    char encrypted_input[MAX_INPUT_LENGTH];
    memset(encrypted_input, 0, sizeof(encrypted_input));

    for (i = 0, j = 0; i < input_length; i++) {
        if (isalpha(input[i])) {
            if (isupper(input[i])) {
                encrypted_input[j] = ((input[i] - 65 + key_length) % 26) + 65;
            } else {
                encrypted_input[j] = ((input[i] - 97 + key_length) % 26) + 97;
            }
            j++;
        }
    }

    printf("Encrypted input: %s\n", encrypted_input);
}

void decrypt(char *input, char *key) {
    int i, j, k;
    int input_length = strlen(input);
    int key_length = strlen(key);
    char decrypted_input[MAX_INPUT_LENGTH];
    memset(decrypted_input, 0, sizeof(decrypted_input));

    for (i = 0, j = 0; i < input_length; i++) {
        if (isalpha(input[i])) {
            if (isupper(input[i])) {
                decrypted_input[j] = ((input[i] - 65 - key_length + 26) % 26) + 65;
            } else {
                decrypted_input[j] = ((input[i] - 97 - key_length + 26) % 26) + 97;
            }
            j++;
        }
    }

    printf("Decrypted input: %s\n", decrypted_input);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char key[MAX_KEY_LENGTH];

    printf("Enter input string: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    printf("Enter key string: ");
    fgets(key, MAX_KEY_LENGTH, stdin);

    encrypt(input, key);
    decrypt(input, key);

    return 0;
}