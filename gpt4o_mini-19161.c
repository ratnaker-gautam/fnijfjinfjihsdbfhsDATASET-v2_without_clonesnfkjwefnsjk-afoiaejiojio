//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LEN 16 // AES key length in bytes
#define BLOCK_SIZE 16 // AES block size in bytes

void xor_blocks(unsigned char *block1, unsigned char *block2, unsigned char *result) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        result[i] = block1[i] ^ block2[i];
    }
}

void generate_random_key(unsigned char *key) {
    srand(time(NULL));
    for (int i = 0; i < KEY_LEN; i++) {
        key[i] = rand() % 256; // Random byte between 0 and 255
    }
}

void print_block(unsigned char *block) {
    for (int i = 0; i < BLOCK_SIZE; i++) {
        printf("%02x ", block[i]);
    }
    printf("\n");
}

void encrypt_block(unsigned char *plaintext, unsigned char *key, unsigned char *ciphertext) {
    // Simple XOR encryption for demonstration purposes
    xor_blocks(plaintext, key, ciphertext);
}

void decrypt_block(unsigned char *ciphertext, unsigned char *key, unsigned char *decrypted) {
    // Simple XOR decryption
    xor_blocks(ciphertext, key, decrypted);
}

void handle_input(char *input, unsigned char *plaintext, size_t *input_len) {
    *input_len = strlen(input);
    memset(plaintext, 0, BLOCK_SIZE);
    strncpy((char *)plaintext, input, BLOCK_SIZE);
}

int main() {
    unsigned char key[KEY_LEN];
    unsigned char plaintext[BLOCK_SIZE];
    unsigned char ciphertext[BLOCK_SIZE];
    unsigned char decrypted[BLOCK_SIZE];
    size_t input_len;

    // Generate a random encryption key
    generate_random_key(key);
    printf("Random Key: ");
    print_block(key);

    // Take input from the user
    char user_input[BLOCK_SIZE + 1];
    printf("Enter text to encrypt (max %d characters): ", BLOCK_SIZE);
    fgets(user_input, sizeof(user_input), stdin);
    user_input[strcspn(user_input, "\n")] = 0; // Remove newline character
    handle_input(user_input, plaintext, &input_len);

    printf("Plaintext Block: ");
    print_block(plaintext);

    // Encrypt the plaintext
    encrypt_block(plaintext, key, ciphertext);
    printf("Ciphertext Block: ");
    print_block(ciphertext);

    // Decrypt the ciphertext
    decrypt_block(ciphertext, key, decrypted);
    printf("Decrypted Block: ");
    print_block(decrypted);

    // Verify that decrypted text matches original plaintext
    if (memcmp(plaintext, decrypted, BLOCK_SIZE) == 0) {
        printf("Decryption successful! Original plaintext matches decrypted text.\n");
    } else {
        printf("Decryption failed! Original plaintext does not match decrypted text.\n");
    }

    return 0;
}