//Falcon2-11B DATASET v1.0 Category: Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

void encrypt(char* plaintext, char* key, char* ciphertext) {
    int len = strlen(plaintext);
    int i;
    for (i = 0; i < len; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % MAX_LEN];
    }
    ciphertext[i] = '\0';
}

void decrypt(char* ciphertext, char* key, char* plaintext) {
    int len = strlen(ciphertext);
    int i;
    for (i = 0; i < len; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % MAX_LEN];
    }
    plaintext[i] = '\0';
}

int main() {
    char plaintext[MAX_LEN] = "Hello, World!";
    char key[MAX_LEN] = "supersecret";
    char ciphertext[MAX_LEN] = "";
    char plaintext2[MAX_LEN] = "";
    char key2[MAX_LEN] = "";

    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_LEN; i++) {
        key[i] = rand() % 26 + 'A';
        key2[i] = rand() % 26 + 'A';
    }

    encrypt(plaintext, key, ciphertext);
    printf("Encrypted: %s\n", ciphertext);

    decrypt(ciphertext, key, plaintext2);
    printf("Decrypted: %s\n", plaintext2);

    printf("Second plaintext: %s\n", plaintext);
    printf("Second key: %s\n", key2);

    decrypt(ciphertext, key2, plaintext2);
    printf("Decrypted: %s\n", plaintext2);

    return 0;
}