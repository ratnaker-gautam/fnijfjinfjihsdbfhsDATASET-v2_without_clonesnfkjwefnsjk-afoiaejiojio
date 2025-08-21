//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a structure to hold Morse code for each letter
struct MorseCode {
    char letter;
    char *code;
};

// Create an array of MorseCode structures
struct MorseCode morseCodes[] = {
    {'A', ".-"},
    {'B', "-..."},
    {'C', "-.-."},
    {'D', "-.."},
    {'E', "."},
    {'F', "..-."},
    {'G', "--."},
    {'H', "...."},
    {'I', ".."},
    {'J', ".---"},
    {'K', "-.-"},
    {'L', ".-.."},
    {'M', "--"},
    {'N', "-."},
    {'O', "---"},
    {'P', ".--."},
    {'Q', "--.-"},
    {'R', ".-."},
    {'S', "..."},
    {'T', "-"},
    {'U', "..-"},
    {'V', "...-"},
    {'W', ".--"},
    {'X', "-..-"},
    {'Y', "-.--"},
    {'Z', "--.."},
    {'0', "-----"},
    {'1', ".----"},
    {'2', "..---"},
    {'3', "...--"},
    {'4', "....-"},
    {'5', "....."},
    {'6', "-...."},
    {'7', "--..."},
    {'8', "---.."},
    {'9', "----."},
    {' ', "/"} // Space as a separator
};

// Function to get Morse code for a character
const char* getMorseCode(char ch) {
    for (int i = 0; i < sizeof(morseCodes) / sizeof(morseCodes[0]); i++) {
        if (morseCodes[i].letter == ch) {
            return morseCodes[i].code;
        }
    }
    return ""; // Return empty string if not found
}

// Function to convert string to Morse code
void convertToMorseCode(char *input, char *output) {
    int outputIndex = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]); // Convert to uppercase
        const char *morse = getMorseCode(ch);
        if (strlen(morse) > 0) {
            // Append Morse code to output
            for (int j = 0; morse[j] != '\0'; j++) {
                output[outputIndex++] = morse[j];
            }
            output[outputIndex++] = ' '; // Add space after each code
        }
    }
    output[outputIndex] = '\0'; // Null-terminate the output string
}

// Function to prompt the user and perform conversion
void runMorseCodeConverter() {
    char input[256];
    char output[1024];

    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter text to convert (or type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin); // Read user input
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop if user types 'exit'
        }

        convertToMorseCode(input, output);
        printf("Morse Code: %s\n\n", output);
    }
    printf("Thank you for using the Morse Code Converter. Goodbye!\n");
}

int main() {
    runMorseCodeConverter(); // Start the converter
    return 0;
}