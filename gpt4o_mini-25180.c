//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

// Function to generate a random key
void generate_random_key(unsigned char *key, int length) {
    if (!RAND_bytes(key, length)) {
        fprintf(stderr, "Key generation failed\n");
        exit(1);
    }
}

// Function to print hex
void print_hex(const unsigned char *data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

// Function to encrypt plain text
void aes_encrypt(const unsigned char *plain_text, unsigned char *cipher_text, unsigned char *key) {
    AES_KEY encrypt_key;
    AES_set_encrypt_key(key, 128, &encrypt_key);
    AES_encrypt(plain_text, cipher_text, &encrypt_key);
}

// Function to decrypt cipher text
void aes_decrypt(const unsigned char *cipher_text, unsigned char *plain_text, unsigned char *key) {
    AES_KEY decrypt_key;
    AES_set_decrypt_key(key, 128, &decrypt_key);
    AES_decrypt(cipher_text, plain_text, &decrypt_key);
}

int main() {
    // Define the key and plain text
    unsigned char key[16]; // AES-128 key size
    unsigned char plain_text[16] = "HelloWorldAES!!"; // Input plain text
    unsigned char cipher_text[16]; // Cipher text output
    unsigned char decrypted_text[16]; // Decrypted output

    // Generate a random AES key
    generate_random_key(key, sizeof(key));

    // Print the generated key
    printf("Generated AES Key: ");
    print_hex(key, sizeof(key));

    // Encrypt the plain text
    aes_encrypt(plain_text, cipher_text, key);
    printf("Cipher Text: ");
    print_hex(cipher_text, sizeof(cipher_text));

    // Decrypt the cipher text
    aes_decrypt(cipher_text, decrypted_text, key);
    printf("Decrypted Text: %s\n", decrypted_text);

    return 0;
}