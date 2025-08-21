//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MORSE_CODE_SIZE 36

// Structure for Morse Code
typedef struct {
    char letter;
    const char *morse;
} MorseCode;

// Create an array of Morse Code
MorseCode morse_code[MORSE_CODE_SIZE] = {
    {'A', ".-"},    {'B', "-..."},  {'C', "-.-."},  {'D', "-.."},
    {'E', "."},     {'F', "..-."},  {'G', "--."},   {'H', "...."},
    {'I', ".."},    {'J', ".---"},  {'K', "-.-"},   {'L', ".-.."},
    {'M', "--"},    {'N', "-."},    {'O', "---"},   {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},   {'S', "..."},   {'T', "-"},
    {'U', "..-"},   {'V', "...-"},  {'W', ".--"},   {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."}, {' ', "/"}
};

// Function to convert text to Morse code
void textToMorse(const char *text) {
    printf("\n--- Morse Code Output ---\n");
    
    for (int i = 0; text[i] != '\0'; i++) {
        char current_char = toupper(text[i]);  // Convert to uppercase
        
        int found = 0;  // To check if the letter was found in Morse array
        for (int j = 0; j < MORSE_CODE_SIZE; j++) {
            if (morse_code[j].letter == current_char) {
                printf("%s ", morse_code[j].morse);  // Print Morse code
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("? ");  // Unknown character
        }
    }
    printf("\n-------------------------\n");
}

// Function to prompt for user input
void promptUserForInput(char *buffer, int buffer_size) {
    printf("Enter the text to convert to Morse code (max %d characters): ", buffer_size - 1);
    fgets(buffer, buffer_size, stdin);
    
    // Remove trailing newline character if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// The main function
int main() {
    const int BUFFER_SIZE = 256;
    char input_text[BUFFER_SIZE];

    printf("🎉 Welcome to the Text to Morse Code Converter! 🎉\n");
    printf("------------------------------------------------\n");
    
    // Main loop to perform conversions until user quits
    while (1) {
        promptUserForInput(input_text, BUFFER_SIZE);
        
        // Exit condition
        if (strcmp(input_text, "exit") == 0 || strcmp(input_text, "Exit") == 0) {
            printf("🚀 Thank you for using the Morse Code Converter! Goodbye! 🚀\n");
            break;
        }
        
        // Call the function to convert and display Morse code
        textToMorse(input_text);
    }

    return 0;
}