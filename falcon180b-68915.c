//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_KEY_LENGTH 16
#define MAX_PLAINTEXT_LENGTH 1000
#define MAX_CIPHERTEXT_LENGTH (MAX_PLAINTEXT_LENGTH + 1)

typedef struct {
    char key[MAX_KEY_LENGTH + 1];
    char plaintext[MAX_PLAINTEXT_LENGTH + 1];
    char ciphertext[MAX_CIPHERTEXT_LENGTH + 1];
} Cipher;

void generate_key(Cipher *cipher) {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        char rand_char = rand() % 26 + 'a';
        cipher->key[i] = rand_char;
    }
    cipher->key[MAX_KEY_LENGTH] = '\0';
}

void encrypt(Cipher *cipher) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(cipher->plaintext); i++) {
        if (isalpha(cipher->plaintext[i])) {
            cipher->ciphertext[j] = cipher->key[i % MAX_KEY_LENGTH];
            j++;
        }
    }
    cipher->ciphertext[j] = '\0';
}

void decrypt(Cipher *cipher) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(cipher->ciphertext); i++) {
        if (isalpha(cipher->ciphertext[i])) {
            int key_index = i % MAX_KEY_LENGTH;
            for (k = 0; k < 26; k++) {
                if (cipher->key[key_index] == k + 'a') {
                    cipher->plaintext[j] = k + 'a';
                    break;
                }
            }
            j++;
        }
    }
    cipher->plaintext[j] = '\0';
}

int main() {
    Cipher cipher;
    generate_key(&cipher);
    printf("Key: %s\n", cipher.key);

    char plaintext[MAX_PLAINTEXT_LENGTH + 1] = "The quick brown fox jumps over the lazy dog.";
    strcpy(cipher.plaintext, plaintext);

    encrypt(&cipher);
    printf("Ciphertext: %s\n", cipher.ciphertext);

    decrypt(&cipher);
    printf("Plaintext: %s\n", cipher.plaintext);

    return 0;
}