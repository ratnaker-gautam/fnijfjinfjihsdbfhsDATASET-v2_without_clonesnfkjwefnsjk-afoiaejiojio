//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MSG_LENGTH 256
#define SECRET_KEY 12345

// Function to simulate funny conversations
void funny_conversation() {
    const char *conversations[] = {
        "Why did the computer go to the doctor? Because it had a virus!",
        "Why do programmers prefer dark mode? Because light attracts bugs!",
        "How does a computer get drunk? It takes screenshots!",
        "Why do Java developers wear glasses? Because they don't see sharp!"
    };
    
    int index = rand() % (sizeof(conversations) / sizeof(conversations[0]));
    printf("Here's a joke for you: %s\n", conversations[index]);
}

// Function to encrypt the message
void encrypt_message(const char *message, char *encrypted) {
    printf("Encrypting, hold tight...\n");
    for (int i = 0; message[i] != '\0'; i++) {
        encrypted[i] = message[i] ^ SECRET_KEY; // A simple XOR encryption
    }
    encrypted[strlen(message)] = '\0'; // Null-terminate the string
}

// Function to decrypt the message
void decrypt_message(const char *encrypted, char *decrypted) {
    printf("Decrypting, reverse gears activated...\n");
    for (int i = 0; encrypted[i] != '\0'; i++) {
        decrypted[i] = encrypted[i] ^ SECRET_KEY; // Reversing the XOR encryption
    }
    decrypted[strlen(encrypted)] = '\0'; // Null-terminate the string
}

// Function to get input from user
void get_input(char *buffer, size_t size) {
    printf("Enter a message to encrypt (Max %d characters): ", MAX_MSG_LENGTH - 1);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove trailing newline character
}

int main() {
    srand(time(0)); // Seed the random number generator
    funny_conversation(); // Start with a laugh

    char message[MAX_MSG_LENGTH];
    char encrypted[MAX_MSG_LENGTH];
    char decrypted[MAX_MSG_LENGTH];

    get_input(message, MAX_MSG_LENGTH);

    // Print original message
    printf("Original message: %s\n", message);

    // Encryption step
    encrypt_message(message, encrypted);
    printf("Encrypted message: %s\n", encrypted);

    // Decryption step
    decrypt_message(encrypted, decrypted);
    printf("Decrypted message: %s\n", decrypted);

    // Acing the riddles: Did the message make it back?
    if (strcmp(message, decrypted) == 0) {
        printf("Success! The message came back safely like a boomerang!\n");
    } else {
        printf("Failure! The message got lost in space like a sock in the dryer!\n");
    }

    printf("Let’s call it a day! Remember, coding is like humor: if you have to explain it, it’s not that good.\n");
    return 0;
}