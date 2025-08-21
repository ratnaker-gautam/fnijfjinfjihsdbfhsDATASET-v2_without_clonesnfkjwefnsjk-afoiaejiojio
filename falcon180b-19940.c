//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 1024

// Function to generate a random key of length key_size
void generate_key(char *key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[key_size] = '\0';
}

// Function to encrypt a message using the Caesar cipher
void caesar_encrypt(char *message, int message_size, char *key, int key_size) {
    for (int i = 0; i < message_size; i++) {
        if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = (message[i] - 'A' + key[i % key_size] - 'A') % 26 + 'A';
        } else if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = (message[i] - 'a' + key[i % key_size] - 'A') % 26 + 'a';
        }
    }
}

// Function to decrypt a message using the Caesar cipher
void caesar_decrypt(char *message, int message_size, char *key, int key_size) {
    for (int i = 0; i < message_size; i++) {
        if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = (message[i] - 'A' - key[i % key_size] + 26) % 26 + 'A';
        } else if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = (message[i] - 'a' - key[i % key_size] + 26) % 26 + 'a';
        }
    }
}

// Function to generate a random message of length message_size
void generate_message(char *message, int message_size) {
    for (int i = 0; i < message_size; i++) {
        message[i] = rand() % 26 + 'A';
    }
    message[message_size] = '\0';
}

// Function to print a message
void print_message(char *message, int message_size) {
    for (int i = 0; i < message_size; i++) {
        printf("%c", message[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    // Generate key and message
    char key[MAX_KEY_SIZE];
    char message[MAX_KEY_SIZE];
    generate_key(key, rand() % MAX_KEY_SIZE + 1);
    generate_message(message, rand() % MAX_KEY_SIZE + 1);

    // Encrypt message
    caesar_encrypt(message, strlen(message), key, strlen(key));

    // Print encrypted message
    printf("Encrypted message: ");
    print_message(message, strlen(message));

    // Decrypt message
    caesar_decrypt(message, strlen(message), key, strlen(key));

    // Print decrypted message
    printf("Decrypted message: ");
    print_message(message, strlen(message));

    return 0;
}