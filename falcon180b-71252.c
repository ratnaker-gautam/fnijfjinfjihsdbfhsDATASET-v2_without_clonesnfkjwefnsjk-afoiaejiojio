//Falcon-180B DATASET v1.0 Category: Encryption ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_LENGTH 8
#define ROUNDS 100

void generate_key(char key[KEY_LENGTH]) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    int seed = mktime(tm) % 1000000;
    srand(seed);

    for (int i = 0; i < KEY_LENGTH; i++) {
        char c = rand() % 26 + 'A';
        key[i] = c;
    }
}

void encrypt(char key[KEY_LENGTH], char plaintext[BLOCK_LENGTH], char ciphertext[BLOCK_LENGTH]) {
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        ciphertext[i] = plaintext[i] ^ key[i % KEY_LENGTH];
    }
}

void decrypt(char key[KEY_LENGTH], char ciphertext[BLOCK_LENGTH], char plaintext[BLOCK_LENGTH]) {
    for (int i = 0; i < BLOCK_LENGTH; i++) {
        plaintext[i] = ciphertext[i] ^ key[i % KEY_LENGTH];
    }
}

int main() {
    char key[KEY_LENGTH];
    generate_key(key);

    char plaintext[BLOCK_LENGTH] = "This is a secret message!";
    char ciphertext[BLOCK_LENGTH];

    encrypt(key, plaintext, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[BLOCK_LENGTH];
    decrypt(key, ciphertext, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}