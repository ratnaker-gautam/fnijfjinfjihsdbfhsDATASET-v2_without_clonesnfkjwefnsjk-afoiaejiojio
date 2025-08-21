//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 1024

// Create a struct for Morse Code mapping
typedef struct {
    char character;
    char *morse;
} MorseCode;

// The Morse Code table
MorseCode morseTable[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."}, {'F', "..-."}, {'G', "--."}, {'H', "...."},
    {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."},
    {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."},
    {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."},
    {' ', "/"}
};

// Function to retrieve the Morse code for a given character
char* getMorse(char c) {
    for (int i = 0; i < sizeof(morseTable)/sizeof(MorseCode); i++) {
        if (morseTable[i].character == c) {
            return morseTable[i].morse;
        }
    }
    return NULL; // Character not found in Morse table
}

// Function to convert input text into Morse code
void textToMorse(const char *input) {
    printf("Translated Morse Code:\n");
    
    // Iterate through each character of the input text
    for (size_t i = 0; i < strlen(input); i++) {
        char c = toupper(input[i]);
        char *morse = getMorse(c);
        if (morse) {
            printf("%s ", morse);
        } else {
            printf("? "); // Unknown character
        }
    }
    
    printf("\n");
}

// Main function
int main() {
    char input[MAX_INPUT];

    printf("Greetings, dear detective. This is a Morse Code converter, just as you requested.\n");
    printf("Please provide the text you wish to convert into Morse Code:\n");

    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        // Convert the text to Morse code
        textToMorse(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return 1; // Return an error code
    }

    printf("I trust this will aid you in your investigation, dear Sherlock.\n");
    return 0; // Successful execution
}