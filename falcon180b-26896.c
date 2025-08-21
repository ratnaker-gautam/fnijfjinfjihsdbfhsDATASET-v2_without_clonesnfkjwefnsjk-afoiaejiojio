//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 8
#define ROUNDS 10

void generate_key(unsigned char key[KEY_SIZE]) {
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(unsigned char plaintext[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char ciphertext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[i] ^ key[i];
    }
}

void decrypt(unsigned char ciphertext[BLOCK_SIZE], unsigned char key[KEY_SIZE], unsigned char plaintext[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        plaintext[i] = ciphertext[i] ^ key[i];
    }
}

void print_state(unsigned char state[BLOCK_SIZE]) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02X ", state[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    unsigned char key[KEY_SIZE];
    generate_key(key);

    unsigned char plaintext[BLOCK_SIZE] = { 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48 };
    unsigned char ciphertext[BLOCK_SIZE];

    printf("Plaintext: ");
    print_state(plaintext);

    encrypt(plaintext, key, ciphertext);

    printf("Ciphertext: ");
    print_state(ciphertext);

    decrypt(ciphertext, key, plaintext);

    printf("Decrypted text: ");
    print_state(plaintext);

    return 0;
}