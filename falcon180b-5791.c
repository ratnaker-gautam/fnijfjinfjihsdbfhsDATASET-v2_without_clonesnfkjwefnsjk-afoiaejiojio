//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

int main() {

    // Define the message to be encrypted
    char message[] = "This is a secret message. ";

    // Define the key to be used for encryption
    char key[] = "mysecretkey";

    // Define the length of the message and key
    int message_length = strlen(message);
    int key_length = strlen(key);

    // Initialize the encrypted message
    char encrypted_message[message_length];

    // Define the encryption function
    void encrypt(char message[], char key[], char encrypted_message[]) {
        // Loop through each character in the message
        for (int i = 0; i < message_length; i++) {
            // Convert the character to uppercase
            message[i] = toupper(message[i]);

            // Convert the key to uppercase
            key[i % key_length] = toupper(key[i % key_length]);

            // Calculate the sum of the ASCII values of the message and key characters
            int sum = message[i] + key[i % key_length] - 65;

            // Convert the sum back to a character and store it in the encrypted message
            encrypted_message[i] = sum % 26 + 65;
        }
    }

    // Call the encryption function
    encrypt(message, key, encrypted_message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Define the decryption function
    void decrypt(char encrypted_message[], char key[], char decrypted_message[]) {
        // Loop through each character in the encrypted message
        for (int i = 0; i < message_length; i++) {
            // Convert the encrypted character to uppercase
            encrypted_message[i] = toupper(encrypted_message[i]);

            // Convert the key to uppercase
            key[i % key_length] = toupper(key[i % key_length]);

            // Calculate the difference between the ASCII values of the encrypted character and key characters
            int difference = encrypted_message[i] - key[i % key_length] - 65;

            // Convert the difference back to a character and store it in the decrypted message
            decrypted_message[i] = difference % 26 + 65;
        }
    }

    // Call the decryption function
    char decrypted_message[message_length];
    decrypt(encrypted_message, key, decrypted_message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}