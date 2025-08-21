//Falcon-180B DATASET v1.0 Category: Encryption ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_BLOCK_SIZE 16
#define NUM_ROUNDS 16

struct block {
    unsigned char data[MAX_BLOCK_SIZE];
    int size;
};

struct key {
    unsigned char data[MAX_KEY_SIZE];
    int size;
};

void generate_key(struct key *key) {
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key->data[i] = rand() % 256;
    }
    key->size = MAX_KEY_SIZE;
}

void encrypt(struct block *plaintext, struct key *key) {
    for (int i = 0; i < NUM_ROUNDS; i++) {
        for (int j = 0; j < MAX_BLOCK_SIZE; j++) {
            plaintext->data[j] ^= key->data[(i * j) % key->size];
        }
    }
}

void decrypt(struct block *ciphertext, struct key *key) {
    encrypt(ciphertext, key);
}

int main() {
    struct key key;
    generate_key(&key);

    struct block plaintext;
    plaintext.size = 0;
    printf("Enter plaintext (up to %d bytes):\n", MAX_BLOCK_SIZE - 1);
    while (fgets(plaintext.data + plaintext.size, 1, stdin)!= NULL) {
        if (plaintext.size >= MAX_BLOCK_SIZE - 1) {
            printf("Plaintext too long.\n");
            exit(1);
        }
        plaintext.size++;
    }

    struct block ciphertext;
    ciphertext.size = plaintext.size;
    encrypt(&plaintext, &key);
    memcpy(ciphertext.data, plaintext.data, ciphertext.size);

    printf("Ciphertext: ");
    for (int i = 0; i < ciphertext.size; i++) {
        printf("%02X", ciphertext.data[i]);
    }
    printf("\n");

    struct block decrypted;
    decrypt(&ciphertext, &key);
    memcpy(decrypted.data, ciphertext.data, ciphertext.size);

    printf("Decrypted: ");
    for (int i = 0; i < decrypted.size; i++) {
        printf("%c", decrypted.data[i]);
    }
    printf("\n");

    return 0;
}