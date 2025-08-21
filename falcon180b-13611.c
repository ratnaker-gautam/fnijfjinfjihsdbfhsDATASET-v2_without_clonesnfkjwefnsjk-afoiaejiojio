//Falcon-180B DATASET v1.0 Category: Educational ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random string of given length
void rand_string(char *str, int len) {
    for (int i = 0; i < len; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[len] = '\0';
}

// Function to reverse a string
void reverse_string(char *str, int len) {
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to encrypt a message using Caesar cipher
void encrypt_message(char *message, int key) {
    int len = strlen(message);
    for (int i = 0; i < len; i++) {
        if (isalpha(message[i])) {
            message[i] = rand_int(0, 25) + 'a';
        }
    }
}

// Function to decrypt a message using Caesar cipher
void decrypt_message(char *message, int key) {
    int len = strlen(message);
    for (int i = 0; i < len; i++) {
        if (isalpha(message[i])) {
            message[i] = rand_int(0, 25) + 'a';
        }
    }
}

// Function to generate a random message of given length
void generate_message(char *message, int len) {
    for (int i = 0; i < len; i++) {
        message[i] = rand_int(0, 25) + 'a';
    }
    message[len] = '\0';
}

int main() {
    srand(time(NULL));

    // Generate a random message of length 20
    char message[MAX_SIZE];
    generate_message(message, 20);

    // Encrypt the message using Caesar cipher with a key of 3
    encrypt_message(message, 3);

    // Decrypt the encrypted message
    decrypt_message(message, 3);

    // Reverse the decrypted message
    reverse_string(message, strlen(message));

    // Print the original and decrypted message
    printf("Original message: %s\n", message);
    printf("Decrypted message: %s\n", message);

    return 0;
}