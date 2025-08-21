//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Morse Code representation for each letter and digit
const char *morseCode[] = {
    "A", ".-",     "B", "-...",   "C", "-.-.",
    "D", "-..",   "E", ".",      "F", "..-.",
    "G", "--.",   "H", "....",   "I", "..",
    "J", ".---",  "K", "-.-",    "L", ".-..",
    "M", "--",    "N", "-.",     "O", "---",
    "P", ".--.",  "Q", "--.-",   "R", ".-.",
    "S", "...",   "T", "-",      "U", "..-",
    "V", "...-",  "W", ".--",    "X", "-..-",
    "Y", "-.--",  "Z", "--..", 
    "0", "-----", "1", ".----",  "2", "..---",
    "3", "...--", "4", "....-",  "5", ".....",
    "6", "-....", "7", "--...",  "8", "---..",
    "9", "----." 
};

// Function to get the Morse code for a character
const char* charToMorse(char c) {
    c = toupper(c);
    for (int i = 0; i < sizeof(morseCode) / sizeof(morseCode[0]); i += 2) {
        if (morseCode[i][0] == c) {
            return morseCode[i + 1];
        }
    }
    return NULL;
}

// Function to convert a string to Morse code
void textToMorse(const char* input) {
    char output[MAX_INPUT_LENGTH * 6] = ""; // Each character can be as long as 5 for morse + space
    int index = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            const char* morse = charToMorse(input[i]);
            if (morse) {
                index += sprintf(output + index, "%s ", morse);
            }
        } else if (isspace(input[i])) {
            index += sprintf(output + index, "/ "); // Use '/' for spaces between words
        }
    }

    printf("Morse Code: %s\n", output);
}

// Main program to interact with the user
int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter text to convert (max %d characters):\n", MAX_INPUT_LENGTH);
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0; // Remove the newline character
        textToMorse(input);
    } else {
        printf("Input error. Please try again.\n");
    }

    return 0;
}