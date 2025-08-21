//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256
#define KEY_SIZE 256

void generate_key(char *key) {
    // A simple key generation using random numbers (for demonstration purposes)
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 256;
    }
}

void xor_encrypt_decrypt(char *input, char *output, char *key, int input_len) {
    for (int i = 0; i < input_len; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE];
    }
}

void print_hex(const char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x ", (unsigned char)data[i]);
    }
    printf("\n");
}

int main() {
    char key[KEY_SIZE];
    char plaintext[MAX_LEN];
    char ciphertext[MAX_LEN];
    char decrypted[MAX_LEN];

    // Initialize the random number generator
    srand((unsigned int) time(NULL));

    // Generate a random key
    generate_key(key);

    // Get plaintext from the user
    printf("Enter plaintext (max %d chars): ", MAX_LEN-1);
    fgets(plaintext, MAX_LEN, stdin);
    plaintext[strcspn(plaintext, "\n")] = 0; // Remove newline
    
    int input_len = strlen(plaintext);
    printf("Plaintext: %s\n", plaintext);
    printf("Plaintext in hex: ");
    print_hex(plaintext, input_len);

    // Encrypt the plaintext using XOR
    xor_encrypt_decrypt(plaintext, ciphertext, key, input_len);

    printf("Ciphertext in hex: ");
    print_hex(ciphertext, input_len);

    // Decrypt the ciphertext using the same key
    xor_encrypt_decrypt(ciphertext, decrypted, key, input_len);

    printf("Decrypted text: %s\n", decrypted);
    return 0;
}