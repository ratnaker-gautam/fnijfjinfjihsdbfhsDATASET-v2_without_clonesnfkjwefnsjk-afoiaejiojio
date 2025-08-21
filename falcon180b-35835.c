//Falcon-180B DATASET v1.0 Category: Encryption ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 16

typedef struct {
    unsigned char key[KEY_LENGTH];
    unsigned char iv[BLOCK_SIZE];
    unsigned char mode;
} encryption_t;

void generate_key(unsigned char *key) {
    for (int i = 0; i < KEY_LENGTH; i++) {
        key[i] = rand() % 256;
    }
}

void generate_iv(unsigned char *iv) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        iv[i] = rand() % 256;
    }
}

void print_hex(unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x ", data[i]);
    }
    printf("\n");
}

int main() {
    encryption_t enc;
    unsigned char plaintext[1024];
    unsigned char ciphertext[1024];
    int plaintext_length, ciphertext_length;

    generate_key(enc.key);
    generate_iv(enc.iv);

    enc.mode = 0; // ECB mode

    printf("Plaintext:\n");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext_length = strlen(plaintext);

    printf("Key:\n");
    print_hex(enc.key, KEY_LENGTH);

    printf("IV:\n");
    print_hex(enc.iv, BLOCK_SIZE);

    printf("Encryption mode: %d\n", enc.mode);

    if (enc.mode == 0) {
        for (int i = 0; i < plaintext_length; i += BLOCK_SIZE) {
            int block_size = (plaintext_length - i) > BLOCK_SIZE? BLOCK_SIZE : (plaintext_length - i);
            memcpy(ciphertext + i, plaintext + i, block_size);

            for (int j = 0; j < BLOCK_SIZE; j++) {
                ciphertext[i + j] ^= enc.key[j];
            }
        }
    } else {
        printf("Error: Unsupported encryption mode\n");
        return 1;
    }

    ciphertext_length = strlen(ciphertext);

    printf("Ciphertext:\n");
    print_hex(ciphertext, ciphertext_length);

    return 0;
}