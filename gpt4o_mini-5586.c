//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_MORSE_LENGTH 5

// Morse code representation of letters and digits
const char* morseCode[] = {
    "A", ".-", "B", "-...", "C", "-.-.", "D", "-..", "E", ".", 
    "F", "..-.", "G", "--.", "H", "....", "I", "..", "J", ".---", 
    "K", "-.-", "L", ".-..", "M", "--", "N", "-.", "O", "---", 
    "P", ".--.", "Q", "--.-", "R", ".-.", "S", "...", "T", "-", 
    "U", "..-", "V", "...-", "W", ".--", "X", "-..-", "Y", "-.--", 
    "Z", "--..", "0", "-----", "1", ".----", "2", "..---", 
    "3", "...--", "4", "....-", "5", ".....", "6", "-....", 
    "7", "--...", "8", "---..", "9", "----."
};

// Function to initialize Morse code mapping
void initMorseMapping(char mapping[36][MAX_MORSE_LENGTH], int* size) {
    *size = 36;
    // Letters A-Z
    for (int i = 0; i < 26; i++) {
        mapping[i][0] = 'A' + i; // Fill with letters A-Z
        strcpy(mapping[i] + 1, morseCode[i * 2 + 1]);
    }
    // Digits 0-9
    for (int i = 0; i < 10; i++) {
        mapping[26 + i][0] = '0' + i; // Fill with digits 0-9
        strcpy(mapping[26 + i] + 1, morseCode[26 * 2 + (i * 2) + 1]);
    }
}

// Function to convert text to Morse code
void textToMorse(const char* text) {
    char morseMapping[36][MAX_MORSE_LENGTH]; 
    int size;
    initMorseMapping(morseMapping, &size);
    
    printf("Morse Code: ");
    
    for (int i = 0; text[i] != '\0'; i++) {
        char upperChar = toupper(text[i]);
        if (isalpha(upperChar) || isdigit(upperChar)) {
            int index = isdigit(upperChar) ? (upperChar - '0' + 26) : (upperChar - 'A');
            printf("%s ", morseMapping[index] + 1); // Print Morse code
        } else if (isspace(upperChar)) {
            printf("  "); // Space between words
        } else {
            printf("? "); // Unsupported character
        }
    }
    
    printf("\n");
}

// Function to retrieve user input
void getUserInput(char* inputBuffer, size_t size) {
    printf("Enter text to convert to Morse code (max %lu chars): ", size - 1);
    if (fgets(inputBuffer, size, stdin) != NULL) {
        size_t len = strlen(inputBuffer);
        // Remove newline character if it exists
        if (len > 0 && inputBuffer[len - 1] == '\n') {
            inputBuffer[len - 1] = '\0';
        }
    }
}

// Main function
int main() {
    char textInput[MAX_TEXT_LENGTH];
    
    getUserInput(textInput, sizeof(textInput));
    textToMorse(textInput);
    
    return 0;
}