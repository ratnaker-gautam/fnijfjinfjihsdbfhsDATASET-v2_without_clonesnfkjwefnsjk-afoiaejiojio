//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 64
#define MAX_MESSAGE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char message[MAX_MESSAGE_SIZE];
} EncryptionContext;

void encrypt_message(EncryptionContext* ctx) {
    int i, j;
    char c;

    // Encryption algorithm:
    // 1. Initialize key and message arrays.
    // 2. Loop through each character in the message.
    // 3. If the character is a letter, shift it by the corresponding key character.
    // 4. If the character is not a letter, keep it as it is.
    // 5. Store the encrypted message in the message array.

    // Step 1: Initialize key and message arrays.
    for (i = 0; i < MAX_KEY_SIZE; i++) {
        ctx->key[i] = 'A' + rand() % 26;
    }
    for (i = 0; i < MAX_MESSAGE_SIZE; i++) {
        ctx->message[i] = 'A' + rand() % 26;
    }

    // Step 2: Loop through each character in the message.
    for (i = 0; i < MAX_MESSAGE_SIZE; i++) {
        c = ctx->message[i];

        // Step 3: If the character is a letter, shift it by the corresponding key character.
        if (isalpha(c)) {
            if (islower(c)) {
                j = ctx->key[i % MAX_KEY_SIZE] - 'a';
            } else {
                j = ctx->key[i % MAX_KEY_SIZE] - 'A';
            }
            c = c - 'A' + j;
        }

        // Step 4: If the character is not a letter, keep it as it is.
        if (!isalpha(c)) {
            c = c;
        }

        // Step 5: Store the encrypted character in the message array.
        ctx->message[i] = c;
    }
}

void decrypt_message(EncryptionContext* ctx) {
    int i, j;
    char c;

    // Decryption algorithm:
    // 1. Loop through each character in the encrypted message.
    // 2. If the character is a letter, shift it by the corresponding key character.
    // 3. If the character is not a letter, keep it as it is.
    // 4. Store the decrypted message in the message array.

    // Step 1: Loop through each character in the encrypted message.
    for (i = 0; i < MAX_MESSAGE_SIZE; i++) {
        c = ctx->message[i];

        // Step 2: If the character is a letter, shift it by the corresponding key character.
        if (isalpha(c)) {
            if (islower(c)) {
                j = ctx->key[i % MAX_KEY_SIZE] - 'a';
            } else {
                j = ctx->key[i % MAX_KEY_SIZE] - 'A';
            }
            c = c + j;
        }

        // Step 3: If the character is not a letter, keep it as it is.
        if (!isalpha(c)) {
            c = c;
        }

        // Step 4: Store the decrypted character in the message array.
        ctx->message[i] = c;
    }
}

int main() {
    EncryptionContext ctx;

    // Step 1: Initialize key and message arrays.
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        ctx.key[i] = 'A' + rand() % 26;
    }
    for (int i = 0; i < MAX_MESSAGE_SIZE; i++) {
        ctx.message[i] = 'A' + rand() % 26;
    }

    // Step 2: Encrypt the message.
    encrypt_message(&ctx);

    // Step 3: Decrypt the message.
    decrypt_message(&ctx);

    // Step 4: Print the original and decrypted messages.
    printf("Original message: %s\n", ctx.message);
    printf("Decrypted message: %s\n", ctx.message);

    return 0;
}