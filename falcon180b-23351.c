//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 1024
#define MAX_MESSAGE_SIZE 1024
#define MAX_CIPHER_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    char message[MAX_MESSAGE_SIZE];
    char cipher[MAX_CIPHER_SIZE];
} crypt_t;

void generate_key(crypt_t *crypt) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int key_size = strlen(charset) - 1;
    int i;

    for (i = 0; i < key_size; i++) {
        crypt->key[i] = charset[rand() % key_size];
    }
    crypt->key[key_size] = '\0';
}

void encrypt(crypt_t *crypt) {
    int i, j;

    for (i = 0, j = 0; i < strlen(crypt->message); i++) {
        if (isalpha(crypt->message[i])) {
            crypt->cipher[j] = crypt->key[(int)crypt->message[i] - 65];
            j++;
        } else {
            crypt->cipher[j] = crypt->message[i];
            j++;
        }
    }
    crypt->cipher[j] = '\0';
}

void decrypt(crypt_t *crypt) {
    int i, j;

    for (i = 0, j = 0; i < strlen(crypt->cipher); i++) {
        if (isalpha(crypt->cipher[i])) {
            crypt->message[j] = (char)(crypt->key[(int)crypt->cipher[i] - 65] + 65);
            j++;
        } else {
            crypt->message[j] = crypt->cipher[i];
            j++;
        }
    }
    crypt->message[j] = '\0';
}

int main() {
    crypt_t crypt;

    generate_key(&crypt);
    printf("Key: %s\n", crypt.key);

    printf("Enter message to encrypt: ");
    scanf("%s", crypt.message);
    encrypt(&crypt);
    printf("Encrypted message: %s\n", crypt.cipher);

    printf("Enter encrypted message to decrypt: ");
    scanf("%s", crypt.cipher);
    decrypt(&crypt);
    printf("Decrypted message: %s\n", crypt.message);

    return 0;
}