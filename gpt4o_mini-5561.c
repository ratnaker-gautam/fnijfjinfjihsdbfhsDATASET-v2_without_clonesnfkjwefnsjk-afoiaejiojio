//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the Morse code for each letter and digit
const char* morseCode[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--..", // Z
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----."  // 9
};

// Function prototypes
void textToMorse(const char *text, char *morseOutput);
void convertToUpperCase(char *text);
void printMorseCode(const char *morseOutput);

int main() {
    char inputText[256];
    char morseOutput[1024]; // Buffer to store Morse code
    
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter the text (up to 255 characters):\n");
    
    if(fgets(inputText, sizeof(inputText), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }
    
    // Remove newline character from the input if exists
    inputText[strcspn(inputText, "\n")] = 0;
    
    // Convert text to Morse code
    textToMorse(inputText, morseOutput);
    
    // Print the resulting Morse code
    printMorseCode(morseOutput);
    
    return EXIT_SUCCESS;
}

void textToMorse(const char *text, char *morseOutput) {
    morseOutput[0] = '\0'; // Initialize output to an empty string
    
    convertToUpperCase(text); // Normalize text to upper case
    
    for (size_t i = 0; i < strlen(text); ++i) {
        char ch = text[i];
        
        // Check for space
        if (ch == ' ') {
            strcat(morseOutput, "   "); // 3 spaces for word separation in Morse
        } else if (isalpha(ch)) {
            size_t index = ch - 'A'; // Convert character to index
            strcat(morseOutput, morseCode[index]);
            strcat(morseOutput, " "); // Space between letters
        } else if (isdigit(ch)) {
            size_t index = ch - '0' + 26; // Convert digit to index (A-Z followed by 0-9)
            strcat(morseOutput, morseCode[index]);
            strcat(morseOutput, " "); // Space between digits
        } else {
            fprintf(stderr, "Warning: Character '%c' is not supported.\n", ch);
        }
    }
}

void convertToUpperCase(char *text) {
    for (size_t i = 0; text[i] != '\0'; ++i) {
        text[i] = toupper(text[i]); // In-place conversion to upper case
    }
}

void printMorseCode(const char *morseOutput) {
    printf("Morse Code Output:\n");
    printf("%s\n", morseOutput); // Display the Morse code
}