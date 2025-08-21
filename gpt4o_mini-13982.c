//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Morse code representation for each letter and digit
const char *morseCode[] = {
    ".-",    "-...",  "-.-.",  "-..",   ".",     "..-.",  "--.",   "....",
    "..",    ".---",  "-.-",   ".-..",  "--",    "-.",    "---",   ".--.",
    "--.-",  ".-.",   "...",   "-",     "..-",   "...-",  ".--",   "-..-",
    "-.--",  "--..",  "-----",  ".----", "..---", "...--", "....-", "---..",
    "----."
};

// Corresponding characters for Morse code
char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

// Function to convert a string to Morse code
void textToMorse(char *input) {
    printf("Morse Code:\n");
    for (int i = 0; input[i] != '\0'; i++) {
        char current_char = toupper(input[i]);
        // Check for spaces
        if (current_char == ' ') {
            printf("  "); // Two spaces for a space in Morse code
            continue;
        }
        char *morse = NULL;
        // Find the Morse code representation for the character
        for (int j = 0; j < sizeof(characters) - 1; j++) {
            if (current_char == characters[j]) {
                morse = (char *)morseCode[j];
                break;
            }
        }
        // Output Morse code if found
        if (morse != NULL) {
            printf("%s ", morse);
        } else {
            printf("? "); // Unknown character representation
        }
    }
    printf("\n");
}

// Function to get user input
void getInput(char *buffer, int size) {
    printf("Enter text to convert to Morse code (max %d characters): ", size - 1);
    fgets(buffer, size, stdin);
    // Remove newline character
    buffer[strcspn(buffer, "\n")] = 0;
}

// Main program
int main() {
    char input[MAX_LENGTH];

    while (1) {
        getInput(input, sizeof(input));
        if (strcmp(input, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        }
        textToMorse(input);
        printf("Type 'exit' to quit or input another text.\n");
    }
    
    return 0;
}