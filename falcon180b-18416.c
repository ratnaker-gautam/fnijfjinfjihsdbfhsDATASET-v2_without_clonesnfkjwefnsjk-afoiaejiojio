//Falcon-180B DATASET v1.0 Category: Encryption ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 256
#define ALPHABET_SIZE 26

// Function to encrypt the message using the Caesar cipher
void encrypt(char* message, char* key, char* result) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int result_length = message_length + 1;
    char* result_ptr = result;
    char* message_ptr = message;

    // Convert the key to uppercase
    for (int i = 0; i < key_length; i++) {
        key[i] = toupper(key[i]);
    }

    // Encrypt the message
    while (*message_ptr) {
        if (isalpha(*message_ptr)) {
            int letter_index = toupper(*message_ptr) - 'A';
            if (isalpha(key[letter_index % key_length])) {
                *result_ptr++ = key[letter_index % key_length];
            } else {
                *result_ptr++ = toupper(*message_ptr);
            }
        } else {
            *result_ptr++ = *message_ptr;
        }
        message_ptr++;
    }

    *result_ptr = '\0';
}

// Function to decrypt the message using the Caesar cipher
void decrypt(char* message, char* key, char* result) {
    int message_length = strlen(message);
    int key_length = strlen(key);
    int result_length = message_length + 1;
    char* result_ptr = result;
    char* message_ptr = message;

    // Convert the key to uppercase
    for (int i = 0; i < key_length; i++) {
        key[i] = toupper(key[i]);
    }

    // Decrypt the message
    while (*message_ptr) {
        if (isalpha(*message_ptr)) {
            int letter_index = toupper(*message_ptr) - 'A';
            if (isalpha(key[letter_index % key_length])) {
                int key_index = toupper(key[letter_index % key_length]) - 'A';
                int letter_index_decrypted = (key_index - 1 + ALPHABET_SIZE) % ALPHABET_SIZE;
                *result_ptr++ = 'A' + letter_index_decrypted;
            } else {
                *result_ptr++ = toupper(*message_ptr);
            }
        } else {
            *result_ptr++ = *message_ptr;
        }
        message_ptr++;
    }

    *result_ptr = '\0';
}

int main() {
    char message[MAX_MESSAGE_LENGTH] = "Hello, world!";
    char key[MAX_KEY_LENGTH] = "SECRET";
    char encrypted_message[MAX_MESSAGE_LENGTH] = {0};
    char decrypted_message[MAX_MESSAGE_LENGTH] = {0};

    // Encrypt the message
    encrypt(message, key, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    decrypt(encrypted_message, key, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}