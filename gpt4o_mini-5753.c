//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LEN 256
#define KEY_LEN 16

void generate_key(char *key, int len) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < len; i++) {
        int index = rand() % (sizeof(charset) - 1);
        key[i] = charset[index];
    }
    key[len] = '\0';
}

void encrypt(const char *message, char *encrypted_message, const char *key) {
    for (int i = 0; message[i] != '\0'; i++) {
        // XOR encryption
        encrypted_message[i] = message[i] ^ key[i % KEY_LEN];
    }
    encrypted_message[strlen(message)] = '\0';
}

void decrypt(const char *encrypted_message, char *decrypted_message, const char *key) {
    for (int i = 0; encrypted_message[i] != '\0'; i++) {
        // XOR decryption
        decrypted_message[i] = encrypted_message[i] ^ key[i % KEY_LEN];
    }
    decrypted_message[strlen(encrypted_message)] = '\0';
}

void romantic_encryption_routine() {
    char message[MAX_LEN];
    char encrypted_message[MAX_LEN];
    char decrypted_message[MAX_LEN];
    char key[KEY_LEN + 1];

    printf("Enter your heartfelt message, my love:\n");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = 0;  // Remove trailing newline

    srand(time(NULL));
    generate_key(key, KEY_LEN);
    
    printf("Your secret key is: %s\n", key);
    encrypt(message, encrypted_message, key);
    printf("Your encrypted message, like a sealed love letter, is:\n%s\n", encrypted_message);
    
    decrypt(encrypted_message, decrypted_message, key);
    printf("To reveal your message, like the dawn over the sea:\n%s\n", decrypted_message);
}

int main() {
    printf("Welcome to the romantic encryption program!\n");
    romantic_encryption_routine();
    return 0;
}