//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 256
#define KEY_LEN 32

typedef struct {
    char key[KEY_LEN];
    char iv[SIZE];
} aes_ctx;

void generate_key(char* key) {
    srand(time(NULL));
    int i;
    for (i = 0; i < KEY_LEN; i++) {
        char c = rand() % 26 + 'a';
        key[i] = c;
    }
    key[KEY_LEN] = '\0';
}

void generate_iv(char* iv) {
    srand(time(NULL));
    int i;
    for (i = 0; i < SIZE; i++) {
        char c = rand() % 26 + 'a';
        iv[i] = c;
    }
    iv[SIZE] = '\0';
}

void encrypt(char* plaintext, aes_ctx ctx, char* ciphertext) {
    int i;
    for (i = 0; i < strlen(plaintext); i++) {
        char c = plaintext[i];
        if (isalpha(c)) {
            c = (c - 'a' + ctx.key[i % KEY_LEN]) % 26 + 'a';
        }
        ciphertext[i] = c;
    }
    ciphertext[strlen(plaintext)] = '\0';
}

void decrypt(char* ciphertext, aes_ctx ctx, char* plaintext) {
    int i;
    for (i = 0; i < strlen(ciphertext); i++) {
        char c = ciphertext[i];
        if (isalpha(c)) {
            c = (c - ctx.key[i % KEY_LEN] + 26) % 26 + 'a';
        }
        plaintext[i] = c;
    }
    plaintext[strlen(ciphertext)] = '\0';
}

int main() {
    aes_ctx ctx;
    generate_key(ctx.key);
    generate_iv(ctx.iv);

    char plaintext[1000];
    printf("Enter plaintext message: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    char ciphertext[1000];
    encrypt(plaintext, ctx, ciphertext);

    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[1000];
    decrypt(ciphertext, ctx, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}