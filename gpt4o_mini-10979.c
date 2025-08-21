//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MORSE_CODE_LENGTH 36
#define MAX_INPUT_LENGTH 256

// Define Morse code representation for alphanumeric characters
const char* morseCode[MORSE_CODE_LENGTH][2] = {
    {"A", ".-"}, {"B", "-..."}, {"C", "-.-."}, {"D", "-.."}, {"E", "."},
    {"F", "..-."}, {"G", "--."}, {"H", "...."}, {"I", ".."}, {"J", ".---"},
    {"K", "-.-"}, {"L", ".-.."}, {"M", "--"}, {"N", "-."}, {"O", "---"},
    {"P", ".--."}, {"Q", "--.-"}, {"R", ".-."}, {"S", "..."}, {"T", "-"},
    {"U", "..-"}, {"V", "...-"}, {"W", ".--"}, {"X", "-..-"}, {"Y", "-.--"},
    {"Z", "--.."}, {"0", "-----"}, {"1", ".----"}, {"2", "..---"}, {"3", "...--"},
    {"4", "....-"}, {"5", "....."}, {"6", "-...."}, {"7", "--..."}, {"8", "---.."},
    {"9", "----."}, {" ", "/"} // Space is represented by '/'
};

void textToMorse(const char* input, char* output) {
    output[0] = '\0'; // Initialize the output string
    for (size_t i = 0; i < strlen(input); i++) {
        char upperChar = toupper(input[i]);
        for (size_t j = 0; j < MORSE_CODE_LENGTH; j++) {
            if (upperChar == morseCode[j][0][0]) {
                strcat(output, morseCode[j][1]);
                strcat(output, " "); // Separate Morse letters with space
                break;
            }
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char morseOutput[MAX_INPUT_LENGTH * 2]; // Prepare to store Morse output

    printf("Welcome to the Morse Code Converter!\n");
    printf("Please enter your text (max %d characters): ", MAX_INPUT_LENGTH - 1);
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove the newline character from input, if present
        input[strcspn(input, "\n")] = '\0';
        
        textToMorse(input, morseOutput);
        
        printf("The Morse Code representation is:\n%s\n", morseOutput);
    } else {
        fprintf(stderr, "Error reading input. Please try again.\n");
    }

    return 0;
}