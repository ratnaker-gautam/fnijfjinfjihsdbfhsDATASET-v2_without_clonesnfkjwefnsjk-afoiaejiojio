//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_LEN 16
#define MAX_PLAINTEXT_LEN 1024
#define MAX_CIPHERTEXT_LEN (MAX_PLAINTEXT_LEN + 1)

typedef struct {
    char key[MAX_KEY_LEN];
    char plaintext[MAX_PLAINTEXT_LEN];
    char ciphertext[MAX_CIPHERTEXT_LEN];
} crypt_t;

void generate_key(char* key) {
    for (int i = 0; i < MAX_KEY_LEN - 1; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[MAX_KEY_LEN - 1] = '\0';
}

void encrypt(crypt_t* crypt) {
    int i = 0;
    while (crypt->plaintext[i]!= '\0') {
        if (isalpha(crypt->plaintext[i])) {
            crypt->ciphertext[i] = crypt->plaintext[i] + ((int)crypt->key[i % MAX_KEY_LEN] - 65);
        } else {
            crypt->ciphertext[i] = crypt->plaintext[i];
        }
        i++;
    }
    crypt->ciphertext[i] = '\0';
}

void decrypt(crypt_t* crypt) {
    int i = 0;
    while (crypt->ciphertext[i]!= '\0') {
        if (isalpha(crypt->ciphertext[i])) {
            crypt->plaintext[i] = crypt->ciphertext[i] - ((int)crypt->key[i % MAX_KEY_LEN] - 65);
        } else {
            crypt->plaintext[i] = crypt->ciphertext[i];
        }
        i++;
    }
    crypt->plaintext[i] = '\0';
}

int main() {
    crypt_t crypt;
    char plaintext[MAX_PLAINTEXT_LEN];
    char ciphertext[MAX_CIPHERTEXT_LEN];

    printf("Enter plaintext: ");
    fgets(plaintext, MAX_PLAINTEXT_LEN, stdin);

    generate_key(crypt.key);
    strcpy(crypt.plaintext, plaintext);
    encrypt(&crypt);
    printf("Ciphertext: %s\n", crypt.ciphertext);

    strcpy(crypt.plaintext, crypt.ciphertext);
    decrypt(&crypt);
    printf("Plaintext: %s\n", crypt.plaintext);

    return 0;
}