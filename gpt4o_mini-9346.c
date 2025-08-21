//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

void encrypt(const char *plaintext, char *ciphertext, const char *key) {
    for (int i = 0; plaintext[i] && i < MAX_LEN; i++) {
        char ch = plaintext[i];
        if (ch >= 'a' && ch <= 'z') {
            ciphertext[i] = key[ch - 'a'];
        } else if (ch >= 'A' && ch <= 'Z') {
            ciphertext[i] = key[ch - 'A'] - ('a' - 'A');
        } else {
            ciphertext[i] = ch;
        }
    }
    ciphertext[strlen(plaintext)] = '\0';
}

void decrypt(const char *ciphertext, char *plaintext, const char *key) {
    for (int i = 0; ciphertext[i] && i < MAX_LEN; i++) {
        char ch = ciphertext[i];
        if (ch >= 'a' && ch <= 'z') {
            char *pos = strchr(key, ch);
            plaintext[i] = (pos != NULL) ? (pos - key + 'a') : ch;
        } else if (ch >= 'A' && ch <= 'Z') {
            char *pos = strchr(key, ch + ('a' - 'A'));
            plaintext[i] = (pos != NULL) ? (pos - key + 'A') : ch;
        } else {
            plaintext[i] = ch;
        }
    }
    plaintext[strlen(ciphertext)] = '\0';
}

int main() {
    char *key = "qwertyuiopasdfghjklzxcvbnm"; // Simple substitution key
    char plaintext[MAX_LEN], ciphertext[MAX_LEN], decrypted_text[MAX_LEN];

    printf("Enter text to encrypt (max %d characters): ", MAX_LEN - 1);
    if (fgets(plaintext, sizeof(plaintext), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }
    plaintext[strcspn(plaintext, "\n")] = 0; // Remove newline char

    encrypt(plaintext, ciphertext, key);
    printf("Encrypted text: %s\n", ciphertext);

    decrypt(ciphertext, decrypted_text, key);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}