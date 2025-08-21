//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define KEY_SIZE 32
#define IV_SIZE 16

static const char base64_table[] = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

typedef struct {
    uint8_t key[KEY_SIZE];
    uint8_t iv[IV_SIZE];
} EncryptionContext;

void generate_key(EncryptionContext *ctx) {
    for (int i = 0; i < KEY_SIZE; i++) {
        ctx->key[i] = rand() % 256;
    }
}

void generate_iv(EncryptionContext *ctx) {
    for (int i = 0; i < IV_SIZE; i++) {
        ctx->iv[i] = rand() % 256;
    }
}

void print_hex(const char *label, uint8_t *data, size_t length) {
    printf("%s: ", label);
    for (size_t i = 0; i < length; i++) {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

void xor_bytes(uint8_t *a, uint8_t *b, uint8_t *result, size_t length) {
    for (size_t i = 0; i < length; i++) {
        result[i] = a[i] ^ b[i];
    }
}

void encrypt(const char *plaintext, uint8_t *ciphertext, EncryptionContext *ctx) {
    size_t length = strlen(plaintext);
    uint8_t buffer[BUFFER_SIZE];
    uint8_t temp_iv[IV_SIZE];

    memcpy(temp_iv, ctx->iv, IV_SIZE);
    for (size_t i = 0; i < length; i++) {
        buffer[i] = plaintext[i] ^ ctx->key[i % KEY_SIZE] ^ temp_iv[i % IV_SIZE];
        temp_iv[i % IV_SIZE] = buffer[i];  // Update IV
    }
    memcpy(ciphertext, buffer, length);
    ciphertext[length] = '\0';  // Null-terminate the ciphertext
}

void decrypt(const uint8_t *ciphertext, char *plaintext, EncryptionContext *ctx) {
    size_t length = strlen((const char *)ciphertext);
    uint8_t buffer[BUFFER_SIZE];
    uint8_t temp_iv[IV_SIZE];

    memcpy(temp_iv, ctx->iv, IV_SIZE);
    for (size_t i = 0; i < length; i++) {
        buffer[i] = ciphertext[i] ^ ctx->key[i % KEY_SIZE] ^ temp_iv[i % IV_SIZE];
        temp_iv[i % IV_SIZE] = ciphertext[i];  // Update IV
    }
    memcpy(plaintext, buffer, length);
    plaintext[length] = '\0';  // Null-terminate the plaintext
}

void base64_encode(const uint8_t *input, size_t length, char *output) {
    int i, j;
    for (i = 0, j = 0; i < length;) {
        uint32_t octet_a = i < length ? input[i++] : 0;
        uint32_t octet_b = i < length ? input[i++] : 0;
        uint32_t octet_c = i < length ? input[i++] : 0;

        uint32_t triple = (octet_a << 0x10) + (octet_b << 0x08) + octet_c;

        output[j++] = base64_table[(triple >> 3 * 6) & 0x3F];
        output[j++] = base64_table[(triple >> 2 * 6) & 0x3F];
        output[j++] = base64_table[(triple >> 1 * 6) & 0x3F];
        output[j++] = base64_table[(triple >> 0 * 6) & 0x3F];
    }

    for (int k = 0; k < length % 3; k++) {
        output[j - 1 - k] = '=';
    }
    output[j] = '\0';
}

int main() {
    srand(time(NULL));

    EncryptionContext ctx;
    generate_key(&ctx);
    generate_iv(&ctx);

    print_hex("Key", ctx.key, KEY_SIZE);
    print_hex("IV", ctx.iv, IV_SIZE);

    const char *plaintext = "Hello, this is a futuristic encryption example.";
    uint8_t ciphertext[BUFFER_SIZE];
    char base64_ciphertext[BUFFER_SIZE * 4 / 3];  // Base64 size estimation

    printf("Original Plaintext: %s\n", plaintext);

    encrypt(plaintext, ciphertext, &ctx);
    printf("Encrypted Ciphertext: ");
    print_hex("Ciphertext", ciphertext, strlen(plaintext));

    // Base64 Encoding
    base64_encode(ciphertext, strlen(plaintext), base64_ciphertext);
    printf("Base64 Ciphertext: %s\n", base64_ciphertext);

    char decrypted_text[BUFFER_SIZE];
    decrypt(ciphertext, decrypted_text, &ctx);
    printf("Decrypted Plaintext: %s\n", decrypted_text);

    return 0;
}