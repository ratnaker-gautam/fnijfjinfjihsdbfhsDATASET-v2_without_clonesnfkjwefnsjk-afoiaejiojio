//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024
#define MAX_CIPHER_TEXT_LENGTH (MAX_MESSAGE_LENGTH + 1)

typedef struct {
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char cipher_text[MAX_CIPHER_TEXT_LENGTH];
} message_t;

void generate_random_key(char *key) {
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++) {
        key[i] = (char) (rand() % 26 + 'a');
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

void generate_random_message(char *message) {
    int i;
    for (i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        message[i] = (char) (rand() % 26 + 'a');
    }
    message[MAX_MESSAGE_LENGTH - 1] = '\0';
}

void generate_random_cipher_text(char *cipher_text, char *key, char *message) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                cipher_text[j++] = (char) ((message[i] - 'A' - key[i % MAX_KEY_LENGTH] + 26) % 26 + 'A');
            } else {
                cipher_text[j++] = (char) ((message[i] - 'a' - key[i % MAX_KEY_LENGTH] + 26) % 26 + 'a');
            }
        } else {
            cipher_text[j++] = message[i];
        }
    }
    cipher_text[j] = '\0';
}

int main() {
    message_t message;
    generate_random_key(message.key);
    generate_random_message(message.message);
    generate_random_cipher_text(message.cipher_text, message.key, message.message);

    printf("Original message: %s\n", message.message);
    printf("Key: %s\n", message.key);
    printf("Cipher text: %s\n", message.cipher_text);

    return 0;
}