//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LEN 1000
#define PRIME 31
#define BASE 'A'
#define BASE_NUM 1

typedef struct {
    char *key;
    int len;
} PublicKey;

void generateKey(PublicKey *key) {
    char *charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    key->len = rand() % MAX_LEN + 1;
    key->key = malloc(key->len * sizeof(char));
    for (int i = 0; i < key->len; i++) {
        key->key[i] = charset[rand() % strlen(charset)];
    }
}

void encrypt(char *message, PublicKey *key, char *encrypted) {
    int len = strlen(message);
    for (int i = 0; i < len; i++) {
        encrypted[i] = message[i] + BASE_NUM;
        encrypted[i] = encrypted[i] % PRIME;
        encrypted[i] = 'A' + encrypted[i];
    }
    encrypted[len] = '\0';
}

void decrypt(char *encrypted, PublicKey *key, char *decrypted) {
    int len = strlen(encrypted);
    for (int i = 0; i < len; i++) {
        decrypted[i] = encrypted[i] - BASE_NUM;
        decrypted[i] = decrypted[i] % PRIME;
        decrypted[i] = decrypted[i] - 'A';
    }
    decrypted[len] = '\0';
}

int main() {
    PublicKey senderKey, receiverKey;
    char *message, *encrypted, *decrypted;
    generateKey(&senderKey);
    generateKey(&receiverKey);
    printf("Enter message to encrypt: ");
    scanf("%s", message);
    strcpy(encrypted, message);
    encrypt(message, &senderKey, encrypted);
    printf("Encrypted message: %s\n", encrypted);
    decrypt(encrypted, &receiverKey, decrypted);
    printf("Decrypted message: %s\n", decrypted);
    return 0;
}