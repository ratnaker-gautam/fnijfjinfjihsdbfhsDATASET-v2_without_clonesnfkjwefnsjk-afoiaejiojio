//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 64
#define MIN_KEY_SIZE 8
#define MAX_BLOCK_SIZE 1024

// Function to generate a random key of specified size
char* generate_key(int key_size) {
    char* key = (char*)malloc(key_size + 1);
    if (key == NULL) {
        printf("Error: Could not allocate memory for key.\n");
        exit(1);
    }

    for (int i = 0; i < key_size; i++) {
        key[i] = (char)(rand() % 26 + 'A');
    }
    key[key_size] = '\0';

    return key;
}

// Function to encrypt a message using the provided key
char* encrypt(char* message, char* key) {
    int message_size = strlen(message);
    int key_size = strlen(key);
    char* encrypted_message = (char*)malloc((message_size + 1) * key_size);
    if (encrypted_message == NULL) {
        printf("Error: Could not allocate memory for encrypted message.\n");
        exit(1);
    }

    int j = 0;
    for (int i = 0; i < message_size; i++) {
        char current_char = message[i];
        if (current_char >= 'A' && current_char <= 'Z') {
            current_char = (char)(rand() % 26 + 'A');
        }
        for (int k = 0; k < key_size; k++) {
            encrypted_message[j++] = current_char ^ key[k];
        }
    }
    encrypted_message[j] = '\0';

    return encrypted_message;
}

// Function to decrypt an encrypted message using the provided key
char* decrypt(char* encrypted_message, char* key) {
    int encrypted_message_size = strlen(encrypted_message);
    int key_size = strlen(key);
    char* decrypted_message = (char*)malloc((encrypted_message_size / key_size) + 1);
    if (decrypted_message == NULL) {
        printf("Error: Could not allocate memory for decrypted message.\n");
        exit(1);
    }

    int j = 0;
    for (int i = 0; i < encrypted_message_size; i++) {
        char current_char = encrypted_message[i];
        for (int k = 0; k < key_size; k++) {
            decrypted_message[j++] = current_char ^ key[k];
        }
    }
    decrypted_message[j] = '\0';

    return decrypted_message;
}

// Function to test the encryption and decryption functions
void test_encryption(void) {
    char* key = generate_key(MAX_KEY_SIZE);
    printf("Generated key: %s\n", key);

    char* message = "Hello, world!";
    char* encrypted_message = encrypt(message, key);
    printf("Encrypted message: %s\n", encrypted_message);

    char* decrypted_message = decrypt(encrypted_message, key);
    printf("Decrypted message: %s\n", decrypted_message);

    free(key);
    free(encrypted_message);
    free(decrypted_message);
}

int main(void) {
    srand(time(NULL));
    test_encryption();

    return 0;
}