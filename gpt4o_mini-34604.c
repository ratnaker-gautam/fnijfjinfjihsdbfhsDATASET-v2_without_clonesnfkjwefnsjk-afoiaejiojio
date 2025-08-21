//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Create a structure to hold the Morse code representation for each letter
struct MorseCode {
    char letter;
    const char *code;
};

// Function to convert a character to Morse code
const char* charToMorse(char c) {
    // Array of Morse code representations
    struct MorseCode morseTable[] = {
        {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, 
        {'E', "."}, {'F', "..-."}, {'G', "--."}, {'H', "...."},
        {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."},
        {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."},
        {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
        {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
        {'Y', "-.--"}, {'Z', "--.."},
        {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, 
        {'3', "...--"}, {'4', "....-"}, {'5', "....."},
        {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, 
        {'9', "----."},
        {' ', "|"} // Space represented as a distinct separator
    };

    // Loop through the morseTable to find the correspondance
    for (int i = 0; i < sizeof(morseTable) / sizeof(morseTable[0]); i++) {
        if (toupper(c) == morseTable[i].letter) {
            return morseTable[i].code;
        }
    }
    return ""; // Return empty string if character is not found
}

// Function to convert a string to Morse code
void textToMorse(char *text) {
    printf("Morse Code: ");
    for (int i = 0; i < strlen(text); i++) {
        const char *morseChar = charToMorse(text[i]);
        if (morseChar[0] != '\0') {
            printf("%s ", morseChar); // Print Morse code for character
        }
    }
    printf("\n");
}

// Main function to drive the program
int main() {
    char inputText[100];
    
    // Welcome message and user prompt
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter a string (up to 99 characters): ");
    
    // Read user input
    if (fgets(inputText, sizeof(inputText), stdin)) {
        // Remove trailing newline character if present
        size_t len = strlen(inputText);
        if (len > 0 && inputText[len - 1] == '\n') {
            inputText[len - 1] = '\0';
        }
    }

    // Convert and display the Morse code
    textToMorse(inputText);

    return 0; // End of program
}