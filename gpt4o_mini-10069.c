//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MORSE_CODE_LENGTH 36 // 26 letters + 10 digits
#define MAX_INPUT_LENGTH 100

// Structure that holds the Morse code mappings
typedef struct {
    char character;
    const char *morse;
} MorseMapping;

// Mapping of characters to their respective Morse code
MorseMapping morseMap[MORSE_CODE_LENGTH] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
    {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
    {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."}, 
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."}
};

// Function prototypes
void toMorseCode(const char *input);
const char* getMorseCode(char c);

// The main function to run the program
int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the Text to Morse Code Converter.\n");
    printf("You can type up any text you wish and it will be converted into Morse code.\n");
    printf("Note: Only letters and digits are valid. Type 'exit' to quit.\n");

    while (1) {
        printf("Please enter your text: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Clean the input to remove any new line character
        input[strcspn(input, "\n")] = 0;

        if (strcasecmp(input, "exit") == 0) {
            printf("Thank you for using the Morse Code Converter. Goodbye!\n");
            break;
        }

        // Convert the input text to Morse code
        toMorseCode(input);
    }
    
    return 0;
}

// Function to convert the given input to Morse code
void toMorseCode(const char *input) {
    printf("Morse Code: ");
    for (size_t i = 0; i < strlen(input); i++) {
        char c = toupper(input[i]);
        const char *morse = getMorseCode(c);
        if (morse) {
            printf("%s ", morse);
        } else {
            printf("  "); // For unsupported characters, we add space
        }
    }
    printf("\n");
}

// Function to get Morse code for a given character
const char* getMorseCode(char c) {
    for (int i = 0; i < MORSE_CODE_LENGTH; i++) {
        if (morseMap[i].character == c) {
            return morseMap[i].morse;
        }
    }
    return NULL; // Return NULL for unsupported characters (like punctuation)
}