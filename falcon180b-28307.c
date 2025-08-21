//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 256
#define MAX_PLAIN_TEXT_SIZE 1000
#define MAX_CIPHER_TEXT_SIZE (MAX_PLAIN_TEXT_SIZE + 1)

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char plain_text[MAX_PLAIN_TEXT_SIZE];
    char cipher_text[MAX_CIPHER_TEXT_SIZE];
} EncryptionContext;

void generate_random_key(char *key, int key_size) {
    srand(time(NULL));
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

void encrypt(EncryptionContext *context) {
    int key_size = strlen(context->key);
    int plain_text_size = strlen(context->plain_text);
    int cipher_text_size = 0;

    for (int i = 0; i < plain_text_size; i++) {
        char plain_char = context->plain_text[i];
        char key_char = context->key[i % key_size];
        char cipher_char = (plain_char + key_char - 'a') % 26 + 'a';
        context->cipher_text[i] = cipher_char;
        cipher_text_size++;
    }

    context->cipher_text[cipher_text_size] = '\0';
}

int main() {
    EncryptionContext context;

    printf("Enter a message to encrypt: ");
    fgets(context.plain_text, MAX_PLAIN_TEXT_SIZE, stdin);

    printf("Enter a key (must be at least %d characters): ", MAX_KEY_SIZE);
    fgets(context.key, MAX_KEY_SIZE, stdin);

    context.key_size = strlen(context.key);

    if (context.key_size < MAX_KEY_SIZE) {
        printf("Error: key must be at least %d characters\n", MAX_KEY_SIZE);
        exit(1);
    }

    generate_random_key(context.key, context.key_size);

    printf("Encrypted message: %s\n", context.cipher_text);

    return 0;
}