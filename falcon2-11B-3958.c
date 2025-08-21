//Falcon2-11B DATASET v1.0 Category: Cryptography Implementation ; Style: satisfied
#include <stdio.h>
#include <string.h>

// Function to encrypt the message
void encrypt(char* message, char* key) {
    // Length of the message and the key
    int len = strlen(message);
    int key_len = strlen(key);

    // Temporary variables for storing the encrypted message and key
    char temp[len + key_len + 1];
    char temp_key[key_len + 1];

    // Encryption loop
    for (int i = 0; i < len; i++) {
        // Convert the characters to ASCII values
        int message_ascii = (int) message[i];
        int key_ascii = (int) key[i % key_len];

        // Perform the XOR operation
        temp[i] = (message_ascii ^ key_ascii);
    }

    // Copy the encrypted message to the output
    strcpy(temp, message);

    // Encryption of the key
    for (int i = 0; i < key_len; i++) {
        int key_ascii = (int) key[i];
        int encrypted_ascii = (int) temp[i];

        // Perform the XOR operation
        temp_key[i] = (key_ascii ^ encrypted_ascii);
    }

    // Copy the encrypted key to the output
    strcpy(temp + len, temp_key);

    // Print the encrypted message
    printf("Encrypted message: %s\n", temp);
}

int main() {
    char message[100] = "Hello, World!";
    char key[100] = "secret";

    encrypt(message, key);

    return 0;
}