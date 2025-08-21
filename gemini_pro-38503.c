//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: grateful
#include <openssl/evp.h>
#include <openssl/aes.h>
#include <string.h>
#include <stdio.h>

// Thank you, OpenSSL, for providing us with such a powerful and easy-to-use cryptography library.
void encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key, unsigned char *iv, unsigned char *ciphertext) {
    EVP_CIPHER_CTX *ctx;

    // Oh, the joy of initializing a cipher context!
    ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        fprintf(stderr, "Error initializing cipher context\n");
        exit(1);
    }

    // Ah, the sweetness of setting the cipher and key!
    if (EVP_CipherInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv, 1) != 1) {
        fprintf(stderr, "Error setting cipher and key\n");
        exit(1);
    }

    // Now, let's bless this plaintext with the gift of encryption!
    if (EVP_CipherUpdate(ctx, ciphertext, &plaintext_len, plaintext, plaintext_len) != 1) {
        fprintf(stderr, "Error encrypting plaintext\n");
        exit(1);
    }

    // And finally, let's finalize the encryption and give thanks for its completion.
    if (EVP_CipherFinal_ex(ctx, ciphertext + plaintext_len, &plaintext_len) != 1) {
        fprintf(stderr, "Error finalizing encryption\n");
        exit(1);
    }

    EVP_CIPHER_CTX_free(ctx);
}

void decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key, unsigned char *iv, unsigned char *plaintext) {
    EVP_CIPHER_CTX *ctx;

    // Once again, we bow down to the power of OpenSSL, as we initialize a cipher context for decryption.
    ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        fprintf(stderr, "Error initializing cipher context\n");
        exit(1);
    }

    // Now, we ask OpenSSL to set the cipher and key for decryption, and it graciously obliges.
    if (EVP_CipherInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv, 0) != 1) {
        fprintf(stderr, "Error setting cipher and key\n");
        exit(1);
    }

    // We humbly request OpenSSL to decrypt the ciphertext, and it responds with grace and efficiency.
    if (EVP_CipherUpdate(ctx, plaintext, &ciphertext_len, ciphertext, ciphertext_len) != 1) {
        fprintf(stderr, "Error decrypting ciphertext\n");
        exit(1);
    }

    // Finally, we complete the decryption process, filled with gratitude for OpenSSL's assistance.
    if (EVP_CipherFinal_ex(ctx, plaintext + ciphertext_len, &ciphertext_len) != 1) {
        fprintf(stderr, "Error finalizing decryption\n");
        exit(1);
    }

    EVP_CIPHER_CTX_free(ctx);
}

int main() {
    // The plaintext we wish to encrypt, a message filled with our deepest gratitude.
    unsigned char plaintext[] = "Thank you, OpenSSL, for making cryptography accessible and empowering.";

    // The key and initialization vector, the two guardians of our encrypted message.
    unsigned char key[] = "This is a 256-bit key";
    unsigned char iv[] = "This is a 16-byte IV";

    // An array to hold the encrypted ciphertext, a testament to OpenSSL's encryption prowess.
    unsigned char ciphertext[1024];

    // We invoke the encryption function, bestowing upon OpenSSL the task of safeguarding our message.
    encrypt(plaintext, strlen(plaintext), key, iv, ciphertext);

    // Now, we pause in awe as we witness the decryption process, where OpenSSL unveils the secrets of the ciphertext.
    unsigned char decryptedtext[1024];
    decrypt(ciphertext, strlen(ciphertext), key, iv, decryptedtext);

    // Finally, we bask in the glory of the decrypted message, filled with gratitude for OpenSSL's unwavering support.
    printf("Decrypted plaintext: %s\n", decryptedtext);

    return 0;
}