//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char key[32];
    int size;
} Encryption;

void generate_key(Encryption *encryption) {
    int i;
    for (i = 0; i < 32; i++) {
        encryption->key[i] = rand() % 26 + 'a';
    }
    encryption->size = 32;
}

void encrypt(Encryption *encryption, char *input, char *output) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            output[j++] = encryption->key[(encryption->key[i % encryption->size] + input[i]) % 26];
        } else {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';
}

void decrypt(Encryption *encryption, char *input, char *output) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            k = 0;
            while (encryption->key[k]!= input[i]) {
                k++;
            }
            output[j++] = 'a' + (k - encryption->key[i % encryption->size] + 26) % 26;
        } else {
            output[j++] = input[i];
        }
    }
    output[j] = '\0';
}

int main() {
    Encryption encryption;
    char input[1000], output[1000];

    generate_key(&encryption);

    printf("Enter the message to encrypt: ");
    scanf("%s", input);

    encrypt(&encryption, input, output);

    printf("Encrypted message: %s\n", output);

    printf("Enter the encrypted message to decrypt: ");
    scanf("%s", input);

    decrypt(&encryption, input, output);

    printf("Decrypted message: %s\n", output);

    return 0;
}