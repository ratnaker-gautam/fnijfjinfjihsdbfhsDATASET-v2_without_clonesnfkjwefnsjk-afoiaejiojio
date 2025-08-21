//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 16
#define ALPHABET_SIZE 26
#define LETTERS "abcdefghijklmnopqrstuvwxyz"

void generate_key(char *key) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        key[i] = LETTERS[rand() % ALPHABET_SIZE];
    }
}

void encrypt(char *plaintext, char *key, char *ciphertext) {
    for (int i = 0; i < strlen(plaintext); i++) {
        if (isalpha(plaintext[i])) {
            int index = tolower(plaintext[i]) - 'a';
            int key_index = tolower(key[i % SIZE]) - 'a';
            ciphertext[i] = LETTERS[(index + key_index) % ALPHABET_SIZE];
        } else {
            ciphertext[i] = plaintext[i];
        }
    }
}

void decrypt(char *ciphertext, char *key, char *plaintext) {
    for (int i = 0; i < strlen(ciphertext); i++) {
        if (isalpha(ciphertext[i])) {
            int index = tolower(ciphertext[i]) - 'a';
            int key_index = tolower(key[i % SIZE]) - 'a';
            plaintext[i] = LETTERS[(index - key_index + ALPHABET_SIZE) % ALPHABET_SIZE];
        } else {
            plaintext[i] = ciphertext[i];
        }
    }
}

int main() {
    char plaintext[1000], key[SIZE], ciphertext[1000];
    printf("Enter plaintext: ");
    fgets(plaintext, 1000, stdin);
    generate_key(key);
    printf("Key: %s\n", key);
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);
    decrypt(ciphertext, key, plaintext);
    printf("Decrypted text: %s\n", plaintext);
    return 0;
}