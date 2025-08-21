//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_SIZE 32
#define MAX_TEXT_SIZE 2048

typedef struct {
    char key[MAX_KEY_SIZE];
    char text[MAX_TEXT_SIZE];
} message;

void generate_key(char* key) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE - 1] = '\0';
}

void encrypt(message* message) {
    char key[MAX_KEY_SIZE];
    generate_key(key);

    for (int i = 0; i < strlen(message->text); i++) {
        message->text[i] = message->text[i] + key[i % MAX_KEY_SIZE];
    }
}

void decrypt(message* message) {
    char key[MAX_KEY_SIZE];
    generate_key(key);

    for (int i = 0; i < strlen(message->text); i++) {
        message->text[i] = message->text[i] - key[i % MAX_KEY_SIZE];
    }
}

int main() {
    message message;

    printf("Enter message to encrypt: ");
    fgets(message.text, MAX_TEXT_SIZE, stdin);

    printf("Enter encryption key: ");
    fgets(message.key, MAX_KEY_SIZE, stdin);

    encrypt(&message);

    printf("Encrypted message: %s\n", message.text);

    decrypt(&message);

    printf("Decrypted message: %s\n", message.text);

    return 0;
}