//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Let's declare some fun constants to keep things spicy!
#define MAX_MSG_LENGTH 256
#define SHIFT 3

// A little function to shift our characters.
char encryptChar(char c, int shift) {
    // Check if it's a letter
    if (c >= 'A' && c <= 'Z') {
        return ((c - 'A' + shift) % 26) + 'A'; // Uppercase letters only
    } else if (c >= 'a' && c <= 'z') {
        return ((c - 'a' + shift) % 26) + 'a'; // Lowercase letters only
    }
    return c; // Non letters just stay the same, like your ex's excuses!
}

// Encrypts the whole message
void encryptMessage(char* message) {
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = encryptChar(message[i], SHIFT);
    }
}

// Decrypting the message like a true detective
void decryptMessage(char* message) {
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = encryptChar(message[i], 26 - SHIFT); // Shift back
    }
}

// Our main function doing all the fun stuff
int main() {
    char message[MAX_MSG_LENGTH];
    
    printf("Welcome to the Totally Not Suspicious Caesar Cipher!\n");
    printf("Please enter your secret message (max %d chars): ", MAX_MSG_LENGTH - 1);
    
    // Funnily naive input prompt
    if (fgets(message, sizeof(message), stdin) == NULL) {
        printf("Oops! Something went wrong. Did you spill coffee on the keyboard?\n");
        return 1; // Exit if input failed
    }

    // Remove the newline character that fgets may add.
    message[strcspn(message, "\n")] = 0;

    // Display the original message
    printf("You entered: \"%s\"\n", message);

    // Let's Encrypt it!
    encryptMessage(message);
    printf("Encrypted message: \"%s\"  (Don't tell anyone! Or your cat may turn against you)\n", message);

    // Now, let's decrypt it back
    decryptMessage(message);
    printf("Decrypted message: \"%s\"  (Feeling like a spy yet?)\n", message);

    printf("Just remember: with great power comes great responsibility... and possibly terrible puns.\n");
    printf("Thank you for using our cryptography tool! May your secrets be secretive!\n");

    return 0; // Happy ending
}