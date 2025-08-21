//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256
#define MAX_MORSE 1024

// Post-apocalyptic Morse code structure
typedef struct {
    char character;
    char *morse;
} MorseCode;

// Morse code dictionary, encrypted by the chaos of time
MorseCode morseDictionary[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
    {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
    {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."}, {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, 
    {'3', "...--"}, {'4', "....-"}, {'5', "....."}, {'6', "-...."},
    {'7', "--..."}, {'8', "---.."}, {'9', "----."}, {' ', "/"}
};

#define DICT_SIZE (sizeof(morseDictionary) / sizeof(morseDictionary[0]))

// Function to convert a single character to Morse code
char* charToMorse(char ch) {
    ch = toupper(ch); // converting to uppercase
    for (int i = 0; i < DICT_SIZE; i++) {
        if (morseDictionary[i].character == ch) {
            return morseDictionary[i].morse; // return the morse code
        }
    }
    return ""; // return empty if character is not found
}

// Function to convert a string to Morse code
void textToMorse(const char* input, char* output) {
    char morse[MAX_MORSE] = "";
    for (int i = 0; input[i] != '\0'; i++) {
        char* code = charToMorse(input[i]);
        strcat(morse, code);
        strcat(morse, " "); // add space between letters
    }
    strcpy(output, morse); // copy final morse string to output
}

// The main function - the spark in the remnants of civilization
int main() {
    char input[MAX_INPUT];
    char output[MAX_MORSE];

    // Echoing the call of the lost world
    printf("=== Morse Code Converter ===\n");
    printf("Enter text to be converted into Morse code:\n");

    // Read input from the rugged survivors
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the trailing newline character
        input[strcspn(input, "\n")] = 0;
        
        // Convert text to Morse code
        textToMorse(input, output);
        
        // Display the result amidst the ruins
        printf("Morse Code: %s\n", output);
    } else {
        printf("An error occurred when trying to read your input.\n");
        return 1; // Exit with error status
    }

    // Scanning the horizon for further communication
    printf("Stay vigilant, and keep your messages alive.\n");
    return 0; // Exit success
}