//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 50
#define MAX_MESSAGE_SIZE 500

void generate_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        char c = rand() % 26 + 'a';
        key[i] = c;
    }
    key[key_size] = '\0';
}

void encrypt(char* message, char* key, char* encrypted_message) {
    for (int i = 0; i < strlen(message); i++) {
        char c = message[i];
        if (isalpha(c)) {
            c = (c + key[i % strlen(key)]) % 26 + 'a';
        }
        encrypted_message[i] = c;
    }
    encrypted_message[strlen(message)] = '\0';
}

void decrypt(char* encrypted_message, char* key, char* message) {
    for (int i = 0; i < strlen(encrypted_message); i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            char k = key[i % strlen(key)];
            c = ((c - k - 1) % 26 + 26) % 26 + 'a';
        }
        message[i] = c;
    }
    message[strlen(encrypted_message)] = '\0';
}

int main() {
    srand(time(NULL));
    char key[MAX_KEY_SIZE];
    generate_key(key, rand() % MAX_KEY_SIZE + 1);
    printf("Key: %s\n", key);
    char message[MAX_MESSAGE_SIZE];
    printf("Enter message to encrypt: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    char encrypted_message[MAX_MESSAGE_SIZE];
    encrypt(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);
    char decrypted_message[MAX_MESSAGE_SIZE];
    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);
    return 0;
}