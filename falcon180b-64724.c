//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Define the length of the key
#define KEY_LENGTH 16

// Function prototypes
void generate_key(char *key);
void encrypt(char *message, char *key, char *encrypted_message);
void decrypt(char *encrypted_message, char *key, char *decrypted_message);

int main() {
    char message[100];
    char key[KEY_LENGTH];
    char encrypted_message[200];
    char decrypted_message[200];

    // Generate a key
    generate_key(key);

    // Get a message from the user
    printf("Enter a message to encrypt: ");
    scanf("%s", message);

    // Encrypt the message
    encrypt(message, key, encrypted_message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    decrypt(encrypted_message, key, decrypted_message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}

// Function to generate a key
void generate_key(char *key) {
    int i;
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    time_t t;
    srand(time(&t));

    for (i = 0; i < KEY_LENGTH; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

// Function to encrypt a message
void encrypt(char *message, char *key, char *encrypted_message) {
    int i, j;
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int message_length = strlen(message);
    int key_index = 0;

    for (i = 0; i < message_length; i++) {
        char c = message[i];
        if (isalpha(c)) {
            c = toupper(c);
            for (j = 0; j < strlen(charset); j++) {
                if (charset[j] == c) {
                    encrypted_message[i] = charset[(j + key_index) % strlen(charset)];
                    break;
                }
            }
        } else {
            encrypted_message[i] = c;
        }
        key_index = (key_index + 1) % KEY_LENGTH;
    }
}

// Function to decrypt a message
void decrypt(char *encrypted_message, char *key, char *decrypted_message) {
    int i, j;
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    int message_length = strlen(encrypted_message);
    int key_index = 0;

    for (i = 0; i < message_length; i++) {
        char c = encrypted_message[i];
        if (isalpha(c)) {
            c = toupper(c);
            for (j = 0; j < strlen(charset); j++) {
                if (charset[j] == c) {
                    decrypted_message[i] = charset[(j - key_index + 26) % strlen(charset)];
                    break;
                }
            }
        } else {
            decrypted_message[i] = c;
        }
        key_index = (key_index + 1) % KEY_LENGTH;
    }
}