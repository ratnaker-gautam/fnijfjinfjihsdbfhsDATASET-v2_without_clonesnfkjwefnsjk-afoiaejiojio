//Code Llama-13B DATASET v1.0 Category: Encryption ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>

#define MAX_PLAINTEXT_LEN 1024
#define MAX_KEY_LEN 32

int encrypt(char *plaintext, char *key, char *ciphertext) {
    int i, j, k;
    char tmp;
    for (i = 0, j = 0, k = 0; i < strlen(plaintext); i++, j++, k++) {
        if (j == strlen(key)) {
            j = 0;
        }
        if (k == strlen(plaintext)) {
            k = 0;
        }
        tmp = plaintext[i] + key[j] - 'A' * 2;
        ciphertext[i] = tmp;
    }
    return 0;
}

int decrypt(char *ciphertext, char *key, char *plaintext) {
    int i, j, k;
    char tmp;
    for (i = 0, j = 0, k = 0; i < strlen(ciphertext); i++, j++, k++) {
        if (j == strlen(key)) {
            j = 0;
        }
        if (k == strlen(ciphertext)) {
            k = 0;
        }
        tmp = ciphertext[i] - key[j] + 'A' * 2;
        plaintext[i] = tmp;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    char plaintext[MAX_PLAINTEXT_LEN];
    char key[MAX_KEY_LEN];
    char ciphertext[MAX_PLAINTEXT_LEN];
    char decrypted_text[MAX_PLAINTEXT_LEN];

    // Get plaintext from user input
    printf("Enter plaintext: ");
    fgets(plaintext, MAX_PLAINTEXT_LEN, stdin);

    // Get key from user input
    printf("Enter key: ");
    fgets(key, MAX_KEY_LEN, stdin);

    // Encrypt plaintext with key
    encrypt(plaintext, key, ciphertext);

    // Decrypt ciphertext with key
    decrypt(ciphertext, key, decrypted_text);

    // Print ciphertext
    printf("Ciphertext: %s\n", ciphertext);

    // Print decrypted text
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}