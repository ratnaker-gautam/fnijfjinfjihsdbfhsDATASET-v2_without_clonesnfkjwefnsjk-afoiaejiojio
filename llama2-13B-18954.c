//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Define a struct to hold the encryption parameters
struct params {
    char key[KEY_SIZE];
    char message[MESSAGE_SIZE];
};

// Function to generate a random key
void generate_key() {
    struct params params;
    int i;

    // Generate a random key
    for (i = 0; i < KEY_SIZE; i++) {
        params.key[i] = rand() % 26 + 'a';
    }

    // Print the generated key
    printf("Generated key: %s\n", params.key);
}

// Function to encrypt the message
void encrypt(struct params *params) {
    int i, j, k;
    char c, d, e;

    // Loop through each character of the message
    for (i = 0; i < strlen(params->message); i++) {
        c = params->message[i];

        // Shift the character by the corresponding position in the key
        for (j = 0; j < KEY_SIZE; j++) {
            k = (c - 'a') + params->key[j];
            if (k > 'z') {
                k = k - 'z';
            }
            d = k % 26 + 'a';
            e = k / 26 + 'a';
            params->message[i] = d;
            i++;
        }
    }
}

// Function to decrypt the message
void decrypt(struct params *params) {
    int i, j, k;
    char c, d, e;

    // Loop through each character of the message
    for (i = 0; i < strlen(params->message); i++) {
        c = params->message[i];

        // Shift the character by the corresponding position in the key
        for (j = 0; j < KEY_SIZE; j++) {
            k = (c - 'a') + params->key[j];
            if (k > 'z') {
                k = k - 'z';
            }
            d = k % 26 + 'a';
            e = k / 26 + 'a';
            params->message[i] = e;
            i++;
        }
    }
}

int main() {
    struct params params;

    // Prompt the user to enter the message and key
    printf("Enter a message (max 256 characters): ");
    fgets(params.message, MESSAGE_SIZE, stdin);
    printf("Enter a key (max 16 characters): ");
    fgets(params.key, KEY_SIZE, stdin);

    // Generate the encrypted message
    encrypt(&params);

    // Print the encrypted message
    printf("Encrypted message: %s\n", params.message);

    // Prompt the user to enter the key again
    printf("Enter the key again: ");
    fgets(params.key, KEY_SIZE, stdin);

    // Decrypt the message
    decrypt(&params);

    // Print the decrypted message
    printf("Decrypted message: %s\n", params.message);

    return 0;
}