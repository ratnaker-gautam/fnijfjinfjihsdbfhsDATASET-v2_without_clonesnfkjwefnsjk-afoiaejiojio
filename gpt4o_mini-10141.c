//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 256
#define MORSE_CODE_LENGTH 36

// Morse code representation for the alphanumeric characters
const char* morseCode[MORSE_CODE_LENGTH] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.",
    "--.", "....", "..", ".---", "-.-", ".-..",
    "--", "-.", "---", ".--.", "--.-", ".-.",
    "...", "-", "..-", "...-", ".--", "-..-",
    "-.--", "--..",   // A-Z
    "-----", ".----", "..---", "...--", "....-",
    ".....", "-....", "--...", "---..", "----." // 0-9
};

// Convert an alphanumeric character to index for the Morse code array
int charToMorseIndex(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    } else if (c >= '0' && c <= '9') {
        return 26 + (c - '0'); // 26 indices for A-Z and 10 for 0-9
    }
    return -1; // Not a valid character for Morse code
}

// Function to convert text message to Morse code
void textToMorse(const char* message) {
    char upperMessage[MAX_MESSAGE_LENGTH];

    // Convert message to uppercase and check for validity
    for(int i = 0; message[i] != '\0' && i < MAX_MESSAGE_LENGTH - 1; i++) {
        if (isalnum(message[i]) || message[i] == ' ') {
            upperMessage[i] = toupper(message[i]);
        } else {
            printf("Invalid character detected in message: '%c'. Only alphanumeric characters and spaces are allowed.\n", message[i]);
            exit(EXIT_FAILURE);
        }
    }
    upperMessage[strlen(message)] = '\0'; // Null-terminate the string

    printf("\nSending Morse code message...\n");

    // Iterate through each character of the message
    for(int i = 0; upperMessage[i] != '\0'; i++) {
        if (upperMessage[i] == ' ') {
            printf(" / "); // Separate words with a space
        } else {
            int morseIndex = charToMorseIndex(upperMessage[i]);
            if (morseIndex != -1) {
                printf("%s ", morseCode[morseIndex]); // Print Morse code for the character
            }
        }
    }
    printf("\nTransmission complete.\n");
}

// Main function - the survivors use this program to communicate vital information
int main() {
    char inputMessage[MAX_MESSAGE_LENGTH];

    printf("=== Welcome to the Morse Communication Terminal ===\n");
    printf("In this barren world, messages are often short but crucial.\n");
    printf("Enter your message (max %d characters, use alphanumeric only):\n", MAX_MESSAGE_LENGTH - 1);
    
    fgets(inputMessage, sizeof(inputMessage), stdin);
    
    // Remove the newline character from fgets if present
    inputMessage[strcspn(inputMessage, "\n")] = 0;

    // Initiate the conversion to Morse code
    textToMorse(inputMessage);
    
    return 0;
}