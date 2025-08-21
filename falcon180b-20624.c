//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 1024
#define MAX_MESSAGE_SIZE 1024

int generate_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    return 0;
}

int encrypt_message(char* message, int message_size, char* key, int key_size, char* encrypted_message) {
    for (int i = 0; i < message_size; i++) {
        encrypted_message[i] = message[i] ^ key[i % key_size];
    }
    return 0;
}

int decrypt_message(char* encrypted_message, int encrypted_message_size, char* key, int key_size, char* decrypted_message) {
    for (int i = 0; i < encrypted_message_size; i++) {
        decrypted_message[i] = encrypted_message[i] ^ key[i % key_size];
    }
    return 0;
}

int main() {
    srand(time(NULL));

    char key[MAX_KEY_SIZE];
    generate_key(key, MAX_KEY_SIZE);

    char message[MAX_MESSAGE_SIZE];
    printf("Enter message to encrypt: ");
    scanf("%s", message);

    char encrypted_message[MAX_MESSAGE_SIZE];
    encrypt_message(message, strlen(message), key, MAX_KEY_SIZE, encrypted_message);

    char decrypted_message[MAX_MESSAGE_SIZE];
    decrypt_message(encrypted_message, strlen(encrypted_message), key, MAX_KEY_SIZE, decrypted_message);

    printf("Original message: %s\n", message);
    printf("Encrypted message: %s\n", encrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}