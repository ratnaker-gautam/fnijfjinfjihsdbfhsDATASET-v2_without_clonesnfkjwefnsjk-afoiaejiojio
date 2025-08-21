//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 100

typedef struct {
    char message[SIZE];
    int key;
} message_t;

void generate_key(int *key) {
    srand(time(NULL));
    *key = rand() % 26 + 'a';
}

void encrypt(char *message, int key) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = 'A' + ((message[i] - 'A' + key) % 26);
            } else {
                message[i] = 'a' + ((message[i] - 'a' + key) % 26);
            }
        }
    }
}

void decrypt(char *message, int key) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = 'A' + ((message[i] - 'A' - key + 26) % 26);
            } else {
                message[i] = 'a' + ((message[i] - 'a' - key + 26) % 26);
            }
        }
    }
}

int main() {
    int key;
    generate_key(&key);

    message_t message;
    strcpy(message.message, "The quick brown fox jumps over the lazy dog.");
    printf("Original message: %s\n", message.message);

    encrypt(message.message, key);
    printf("Encrypted message: %s\n", message.message);

    decrypt(message.message, key);
    printf("Decrypted message: %s\n", message.message);

    return 0;
}