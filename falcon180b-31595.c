//Falcon-180B DATASET v1.0 Category: Encryption ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define SIZE 100
#define KEY_SIZE 16

typedef struct {
    char plaintext[SIZE];
    char ciphertext[SIZE];
} Message;

void generate_key(char* key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
    key[KEY_SIZE] = '\0';
}

void encrypt(Message* message, char* key) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message->plaintext); i++) {
        if (isalpha(message->plaintext[i])) {
            message->ciphertext[j++] = message->plaintext[i] + (char) (key[i % KEY_SIZE] - 'A');
        } else {
            message->ciphertext[j++] = message->plaintext[i];
        }
    }
    message->ciphertext[j] = '\0';
}

void decrypt(Message* message, char* key) {
    int i, j;
    for (i = 0, j = 0; i < strlen(message->ciphertext); i++) {
        if (isalpha(message->ciphertext[i])) {
            message->plaintext[j++] = message->ciphertext[i] - (char) (key[i % KEY_SIZE] - 'A') + 'A';
        } else {
            message->plaintext[j++] = message->ciphertext[i];
        }
    }
    message->plaintext[j] = '\0';
}

int main() {
    Message message;
    char key[KEY_SIZE + 1];
    generate_key(key);
    printf("Enter plaintext: ");
    scanf("%s", message.plaintext);
    encrypt(&message, key);
    printf("Ciphertext: %s\n", message.ciphertext);
    decrypt(&message, key);
    printf("Plaintext: %s\n", message.plaintext);
    return 0;
}