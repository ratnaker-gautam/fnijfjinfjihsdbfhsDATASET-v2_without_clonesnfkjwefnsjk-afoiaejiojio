//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void encrypt(const char *input, char *output, char key);
void decrypt(const char *input, char *output, char key);
void get_input(char *buffer, size_t size);
void display_result(const char *msg, const char *result);

int main() {
    char message[256];
    char encrypted_message[256];
    char decrypted_message[256];
    char key;

    printf("Welcome to Simple XOR Encryption Program\n");

    printf("Enter the key (a single character): ");
    key = getchar();
    getchar();  // Consume newline character left in buffer

    printf("Enter the message to encrypt: ");
    get_input(message, sizeof(message));

    // Encrypt the message
    encrypt(message, encrypted_message, key);
    display_result("Encrypted Message: ", encrypted_message);

    // Decrypt the message
    decrypt(encrypted_message, decrypted_message, key);
    display_result("Decrypted Message: ", decrypted_message);

    return 0;
}

void encrypt(const char *input, char *output, char key) {
    size_t length = strlen(input);
    for (size_t i = 0; i < length; i++) {
        output[i] = input[i] ^ key;
    }
    output[length] = '\0'; // Null terminate the encrypted string
}

void decrypt(const char *input, char *output, char key) {
    size_t length = strlen(input);
    for (size_t i = 0; i < length; i++) {
        output[i] = input[i] ^ key;
    }
    output[length] = '\0'; // Null terminate the decrypted string
}

void get_input(char *buffer, size_t size) {
    fgets(buffer, size, stdin);
    size_t length = strlen(buffer);
    
    // Remove newline character if it exists
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    }
}

void display_result(const char *msg, const char *result) {
    printf("%s%s\n", msg, result);
}