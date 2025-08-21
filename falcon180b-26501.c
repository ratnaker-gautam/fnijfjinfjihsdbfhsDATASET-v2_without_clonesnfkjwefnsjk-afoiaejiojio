//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

// Function to generate a random key
void generate_key(char* key, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[length] = '\0';
}

// Function to encrypt the message using the key
void encrypt(char* message, char* key, char* encrypted_message) {
    for (int i = 0; i < strlen(message); i++) {
        encrypted_message[i] = message[i] + key[i % strlen(key)];
    }
    encrypted_message[strlen(message)] = '\0';
}

// Function to decrypt the message using the key
void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    for (int i = 0; i < strlen(encrypted_message); i++) {
        decrypted_message[i] = encrypted_message[i] - key[i % strlen(key)];
    }
    decrypted_message[strlen(encrypted_message)] = '\0';
}

// Function to test the encryption and decryption
void test(char* message, char* key) {
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];
    encrypt(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);
    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);
}

int main() {
    char message[MAX_MESSAGE_LENGTH] = "Hello, World!";
    char key[MAX_KEY_LENGTH] = "";
    generate_key(key, rand() % MAX_KEY_LENGTH + 1);
    printf("Key: %s\n", key);
    test(message, key);
    return 0;
}