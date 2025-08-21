//Falcon-180B DATASET v1.0 Category: Encryption ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100 // Maximum size of the encryption key
#define MAX_MESSAGE_SIZE 1000 // Maximum size of the message to be encrypted

// Encryption key
char key[MAX_KEY_SIZE];

// Function to initialize the encryption key
void init_key(char* key_str) {
    int i;
    for(i=0; i<strlen(key_str); i++) {
        key[i] = key_str[i];
    }
}

// Function to encrypt the message using the key
void encrypt_message(char* message) {
    int i, j;
    for(i=0, j=0; i<strlen(message); i++) {
        if(isalpha(message[i])) {
            if(isupper(message[i])) {
                message[i] = key[(int)message[i]-65] + 65;
            }
            else {
                message[i] = key[(int)message[i]-97] + 97;
            }
        }
    }
}

// Function to decrypt the message using the key
void decrypt_message(char* message) {
    int i, j;
    for(i=0, j=0; i<strlen(message); i++) {
        if(isalpha(message[i])) {
            if(isupper(message[i])) {
                message[i] = (char)((int)message[i]-key[(int)message[i]-65]-65);
            }
            else {
                message[i] = (char)((int)message[i]-key[(int)message[i]-97]-97);
            }
        }
    }
}

// Function to read the message from the user
void read_message(char* message) {
    printf("Enter the message to be encrypted: ");
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove the newline character
}

// Function to display the encrypted message
void display_encrypted_message(char* message) {
    printf("Encrypted message: %s\n", message);
}

// Function to display the decrypted message
void display_decrypted_message(char* message) {
    printf("Decrypted message: %s\n", message);
}

// Main function
int main() {
    char message[MAX_MESSAGE_SIZE];
    printf("Enter the encryption key: ");
    fgets(key, MAX_KEY_SIZE, stdin);
    key[strcspn(key, "\n")] = '\0'; // Remove the newline character
    init_key(key);
    read_message(message);
    encrypt_message(message);
    display_encrypted_message(message);
    decrypt_message(message);
    display_decrypted_message(message);
    return 0;
}