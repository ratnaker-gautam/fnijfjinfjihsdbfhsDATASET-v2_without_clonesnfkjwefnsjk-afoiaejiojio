//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>

// Function to print the bytes in hexadecimal format
void print_hex(const char *desc, unsigned char *buf, int len) {
    printf("%s: ", desc);
    for (int i = 0; i < len; i++) {
        printf("%02x", buf[i]);
    }
    printf("\n");
}

// Function to encrypt the text
void encrypt_text(unsigned char *key, unsigned char *text, unsigned char *ciphertext) {
    AES_KEY encryptKey;
    AES_set_encrypt_key(key, 128, &encryptKey);
    AES_encrypt(text, ciphertext, &encryptKey);
}

// Function to decrypt the text
void decrypt_text(unsigned char *key, unsigned char *ciphertext, unsigned char *decryptedtext) {
    AES_KEY decryptKey;
    AES_set_decrypt_key(key, 128, &decryptKey);
    AES_decrypt(ciphertext, decryptedtext, &decryptKey);
}

int main() {
    // Cheerful message
    printf("🎉 Welcome to the Cheerful AES Encryption Program! 🌟\n\n");

    // Key and text initialization
    unsigned char key[16] = "ThisIsASecretK"; // 128-bit key
    unsigned char text[16] = "Hello, World!!!"; // Plain text to encrypt
    unsigned char ciphertext[16]; // Array for encrypted text
    unsigned char decryptedtext[16]; // Array for decrypted text

    // Ensuring the text is of proper block size for AES
    unsigned char padded_text[16];
    memcpy(padded_text, text, sizeof(text));

    // Encrypting the text!
    printf("🔒 Encrypting...\n");
    encrypt_text(key, padded_text, ciphertext);
    
    // Print encrypted text
    print_hex("Ciphertext", ciphertext, sizeof(ciphertext));
    
    // Decrypting it back for verification!
    printf("🔑 Decrypting...\n");
    decrypt_text(key, ciphertext, decryptedtext);
    
    // Print decrypted text
    print_hex("Decrypted text", decryptedtext, sizeof(decryptedtext));

    // Display the decrypted text as a string
    printf("The Original Text: %s\n", decryptedtext);

    // Fun conclusion
    printf("\n✨ Encryption and Decryption Completed Successfully! 🎉\n");
    return 0;
}