//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 100
#define MAX_MESSAGE_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    char message[MAX_MESSAGE_SIZE];
    int message_size;
} Cipher;

void generate_key(char* key, int size) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-=";
    int charset_size = strlen(charset);
    for (int i = 0; i < size; i++) {
        key[i] = charset[rand() % charset_size];
    }
    key[size] = '\0';
}

void encrypt(Cipher* cipher) {
    char* key = cipher->key;
    char* message = cipher->message;
    int key_size = cipher->key_size;
    int message_size = cipher->message_size;

    for (int i = 0; i < message_size; i++) {
        char c = tolower(message[i]);
        int k = (int)key[i % key_size] - 97;
        message[i] = (k + c - 97) % 26 + 97;
    }
}

void decrypt(Cipher* cipher) {
    char* key = cipher->key;
    char* message = cipher->message;
    int key_size = cipher->key_size;
    int message_size = cipher->message_size;

    for (int i = 0; i < message_size; i++) {
        char c = tolower(message[i]);
        int k = (int)key[i % key_size] - 97;
        message[i] = (26 + c - k) % 26 + 97;
    }
}

int main() {
    Cipher cipher;
    char message[] = "The quick brown fox jumps over the lazy dog";
    int message_size = strlen(message);

    generate_key(cipher.key, MAX_KEY_SIZE);
    strcpy(cipher.message, message);
    cipher.key_size = strlen(cipher.key);
    cipher.message_size = message_size;

    printf("Message: %s\n", message);
    printf("Key: %s\n", cipher.key);

    encrypt(&cipher);
    printf("Encrypted message: %s\n", cipher.message);

    decrypt(&cipher);
    printf("Decrypted message: %s\n", cipher.message);

    return 0;
}