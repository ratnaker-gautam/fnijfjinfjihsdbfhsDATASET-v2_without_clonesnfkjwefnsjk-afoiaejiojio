//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 100

// Structure to hold letter and Morse code mapping
typedef struct {
    char letter;
    const char *code;
} MorseCode;

// Morse code mappings for A-Z, 0-9, and special characters
MorseCode morse[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."}, {'F', "..-."}, {'G', "--."}, {'H', "...."},
    {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."},
    {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."},
    {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."},
    {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."},
    {'9', "----."}, {'0', "-----"},
    {' ', "/"}
};

// Function to convert text to Morse code
void textToMorse(char *input) {
    printf("Morse Code: ");
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]);
        int found = 0;
        for (int j = 0; j < sizeof(morse) / sizeof(morse[0]); j++) {
            if (morse[j].letter == ch) {
                printf("%s ", morse[j].code);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("? ");
        }
    }
    printf("\n");
}

// Function to prompt user for input
void getInput(char *input) {
    printf("Enter text to convert to Morse code (or type 'exit' to quit): ");
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
}

// Main function
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("--------------------------------------------------\n");

    while (1) {
        getInput(input);
        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }
        textToMorse(input);
        printf("--------------------------------------------------\n");
    }

    return 0;
}