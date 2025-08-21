//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_MORSE_SIZE 1024

// Morse code mapping for the English alphabet and numbers
const char* morseCode[36] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", 
    ".....", "-....", "--...", "---..", "----." // 0-9
};

// Function to convert a single character to Morse code
void charToMorse(char ch, char* output) {
    if (isalpha(ch)) {
        // Convert character to uppercase to match with the Morse code array
        ch = toupper(ch);
        output = (char*)morseCode[ch - 'A'];
    } else if (isdigit(ch)) {
        output = (char*)morseCode[ch - '0' + 26]; // Offset for numbers
    } else if (ch == ' ') {
        strcpy(output, " "); // Space for separation in Morse Code
        return;
    } else {
        strcpy(output, ""); // Unsupported character
        return;
    }
    strcpy(output, output);
}

// Function to convert input text to Morse code
void textToMorse(const char* input, char* morseOutput) {
    char morseChar[8]; // Buffer to hold each Morse code character
    morseOutput[0] = '\0'; // Initialize Morse output string

    for (int i = 0; input[i] != '\0'; i++) {
        charToMorse(input[i], morseChar);
        if (strlen(morseChar) > 0) {
            strcat(morseOutput, morseChar);
            strcat(morseOutput, " "); // Add space after each Morse character
        }
    }
}

// Main function with futuristic console display
int main() {
    printf("~~~ Welcome to the Quantum Morse Converter ~~~\n");
    printf("Enter your message (Type 'exit' to quit):\n");

    char input[MAX_INPUT_SIZE];
    char morseOutput[MAX_MORSE_SIZE];

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcasecmp(input, "exit") == 0) {
            printf("~~~ Exiting Quantum Morse Converter ~~~\n");
            break;
        }

        // Convert text to Morse code
        textToMorse(input, morseOutput);
        
        // Display the Morse code
        printf("Morse Code: %s\n", morseOutput);
    }

    return 0;
}