//Falcon-180B DATASET v1.0 Category: Encryption ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} EncryptionContext;

void generate_key(EncryptionContext *context) {
    char key[MAX_KEY_LENGTH];
    int key_length = rand() % MAX_KEY_LENGTH + 1;
    for (int i = 0; i < key_length; i++) {
        int random_char = rand() % 26 + 'a';
        key[i] = tolower(random_char);
    }
    strcpy(context->key, key);
}

void encrypt(EncryptionContext *context) {
    int key_length = strlen(context->key);
    for (int i = 0; i < strlen(context->message); i++) {
        int char_code = context->message[i];
        if (isalpha(char_code)) {
            int shift_amount = rand() % key_length;
            int new_char_code = ((char_code - 'a' + shift_amount) % 26) + 'a';
            context->message[i] = new_char_code;
        }
    }
}

void decrypt(EncryptionContext *context) {
    int key_length = strlen(context->key);
    for (int i = 0; i < strlen(context->message); i++) {
        int char_code = context->message[i];
        if (isalpha(char_code)) {
            int shift_amount = rand() % key_length;
            int new_char_code = ((char_code - 'a' - shift_amount + 26) % 26) + 'a';
            context->message[i] = new_char_code;
        }
    }
}

int main() {
    EncryptionContext context;
    generate_key(&context);
    printf("Key: %s\n", context.key);
    printf("Message: ");
    fgets(context.message, MAX_MESSAGE_LENGTH, stdin);
    encrypt(&context);
    printf("Encrypted message: %s\n", context.message);
    decrypt(&context);
    printf("Decrypted message: %s\n", context.message);
    return 0;
}