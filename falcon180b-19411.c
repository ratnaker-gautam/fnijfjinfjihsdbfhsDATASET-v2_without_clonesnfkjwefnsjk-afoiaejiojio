//Falcon-180B DATASET v1.0 Category: Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_LENGTH 1024
#define MAX_PLAINTEXT_LENGTH (1024 * 1024 * 10)
#define MAX_CIPHERTEXT_LENGTH (MAX_PLAINTEXT_LENGTH + 16)

typedef struct {
    char key[MAX_KEY_LENGTH];
    char plaintext[MAX_PLAINTEXT_LENGTH];
    char ciphertext[MAX_CIPHERTEXT_LENGTH];
} message_t;

void generate_key(char* key, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt(message_t* message) {
    int plaintext_length = strlen(message->plaintext);
    int ciphertext_length = plaintext_length + 16;

    int key_length = strlen(message->key);
    if (key_length > plaintext_length) {
        key_length = plaintext_length;
    }

    for (int i = 0; i < plaintext_length; i++) {
        message->ciphertext[i] = message->plaintext[i] ^ message->key[i % key_length];
    }

    for (int i = plaintext_length; i < ciphertext_length; i++) {
        message->ciphertext[i] = 'x';
    }
}

void decrypt(message_t* message) {
    int plaintext_length = strlen(message->ciphertext) - 16;

    int key_length = strlen(message->key);
    if (key_length > plaintext_length) {
        key_length = plaintext_length;
    }

    for (int i = 0; i < plaintext_length; i++) {
        message->plaintext[i] = message->ciphertext[i] ^ message->key[i % key_length];
    }
}

int main() {
    message_t message;

    generate_key(message.key, MAX_KEY_LENGTH);

    printf("Enter plaintext: ");
    fgets(message.plaintext, MAX_PLAINTEXT_LENGTH, stdin);

    encrypt(&message);

    printf("Ciphertext: %s\n", message.ciphertext);

    decrypt(&message);

    printf("Decrypted plaintext: %s\n", message.plaintext);

    return 0;
}