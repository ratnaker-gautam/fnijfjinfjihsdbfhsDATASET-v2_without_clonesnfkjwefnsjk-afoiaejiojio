//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: puzzling
#include <stdio.h>
#include <string.h>

// A mysterious function that performs a butchering dance of twists and turns
void encrypt(char *input, char *output, int key) {
    while (*input) {
        // The secret transformation passed through a cryptic door
        *output = (*input ^ key) + 5; // XOR with key and then dance with adding 5
        input++;
        output++;
    }
    // The dance of null terminators is not to be neglected
    *output = '\0';
}

// To reverse the transformation, we’ll perform an unmasking
void decrypt(char *input, char *output, int key) {
    while (*input) {
        // In this corridor of mirrors, we walk back the steps
        *output = (*input - 5) ^ key; // Subtract 5 then XOR with key
        input++;
        output++;
    }
    // Ending the journey
    *output = '\0';
}

// A whimsical display at the entrance of the crypt, gathering thoughts
void display(const char *title, const char *message) {
    printf("\n--- %s ---\n", title);
    printf("%s\n", message);
    printf("-------------------\n");
}

int main() {
    char text[256]; // A labyrinth where words wander
    char encrypted[256];
    char decrypted[256];
    int key = 42; // The key to the crypt, marked with the sign of the stars

    // The invitation to unravel the secret
    display("Encryption Program", "Welcome! Enter the text to encrypt:");

    // Gathering whispers from the user
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin); // We must capture the echoes carefully
    // Stripping the newline character
    text[strcspn(text, "\n")] = 0;

    // Encrypting the text
    encrypt(text, encrypted, key);
    display("Encrypted Text", encrypted); // Presenting the enigma

    // Decrypting the text to reveal its true form
    decrypt(encrypted, decrypted, key);
    display("Decrypted Text", decrypted); // Riddles unwrapped

    // A parting gift: farewell message
    printf("Thank you for entering this mystery of encryption! Keep the secrets safe!\n");

    return 0; // Returning from the maze of code
}