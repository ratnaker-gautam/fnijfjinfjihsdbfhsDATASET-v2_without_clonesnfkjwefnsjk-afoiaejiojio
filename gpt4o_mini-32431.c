//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 64
#define MAX_WORDS 100

typedef struct {
    char secret[MAX_STR_LEN];
    int len;
} Cipher;

void init_cipher(Cipher *c, const char *key) {
    strncpy(c->secret, key, MAX_STR_LEN);
    c->len = strlen(c->secret);
}

char encrypt_char(char c, int k) {
    return (char)((c + k) % 256);
}

char decrypt_char(char c, int k) {
    return (char)((c - k + 256) % 256);
}

void encrypt(const char *input, const Cipher *c, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = encrypt_char(input[i], c->secret[i % c->len]);
    }
    output[strlen(input)] = '\0';
}

void decrypt(const char *input, const Cipher *c, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = decrypt_char(input[i], c->secret[i % c->len]);
    }
    output[strlen(input)] = '\0';
}

int main() {
    char text[MAX_STR_LEN];
    char enc[MAX_STR_LEN];
    char dec[MAX_STR_LEN];
    Cipher cipher;
    time_t t;

    printf("Enter text to encrypt (max 63 chars): ");
    fgets(text, MAX_STR_LEN, stdin);
    text[strcspn(text, "\n")] = 0; // Removing newline

    const char *key = "supersecretkey";
    init_cipher(&cipher, key);

    // Encrypt
    encrypt(text, &cipher, enc);
    printf("Encrypted: %s\n", enc);

    // Decrypt
    decrypt(enc, &cipher, dec);
    printf("Decrypted: %s\n", dec);

    // Performance Measurement
    clock_t start, end;
    const int loops = 1000000;
    char perf_test[MAX_STR_LEN] = "Performance Test";

    start = clock();
    for (int i = 0; i < loops; i++) {
        encrypt(perf_test, &cipher, enc);
    }
    end = clock();
    printf("Encryption time for %d iterations: %f seconds\n", loops, (double)(end - start) / CLOCKS_PER_SEC);

    start = clock();
    for (int i = 0; i < loops; i++) {
        decrypt(enc, &cipher, dec);
    }
    end = clock();
    printf("Decryption time for %d iterations: %f seconds\n", loops, (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}