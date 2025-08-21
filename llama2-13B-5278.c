//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 100
#define MAX_KEY_LENGTH 20

void encrypt(char *message, char *key) {
    int i, j;
    char temp;

    // Check if the message is empty
    if (message == NULL || strlen(message) == 0) {
        printf("Error: No message to encrypt\n");
        return;
    }

    // Check if the key is empty
    if (key == NULL || strlen(key) == 0) {
        printf("Error: No key provided\n");
        return;
    }

    // Calculate the length of the message and key
    int message_length = strlen(message);
    int key_length = strlen(key);

    // Create a 2D array to store the encrypted message
    char encrypted_message[message_length][key_length];

    // Loop through each character of the message
    for (i = 0; i < message_length; i++) {
        // Loop through each character of the key
        for (j = 0; j < key_length; j++) {
            // Calculate the modular addition of the current character of the message and the current character of the key
            temp = (message[i] + key[j]) % 26;

            // Store the result in the corresponding position of the encrypted message
            encrypted_message[i][j] = temp + 'A';
        }
    }

    // Print the encrypted message
    printf("Encrypted message: \n");
    for (i = 0; i < message_length; i++) {
        for (j = 0; j < key_length; j++) {
            printf("%c", encrypted_message[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char message[] = "Gratitude is the heart of all beauty.";
    char key[] = "Love";

    encrypt(message, key);

    return 0;
}