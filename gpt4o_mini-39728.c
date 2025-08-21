//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 256

// Morse code representation for each letter and number
const char *morseCode[] = {
    "A", ".-", "B", "-...", "C", "-.-.", "D", "-..", "E", ".",
    "F", "..-.", "G", "--.", "H", "....", "I", "..", "J", ".---",
    "K", "-.-", "L", ".-..", "M", "--", "N", "-.", "O", "---",
    "P", ".--.", "Q", "--.-", "R", ".-.", "S", "...", "T", "-",
    "U", "..-", "V", "...-", "W", ".--", "X", "-..-", "Y", "-.--",
    "Z", "--..",
    "0", "-----", "1", ".----", "2", "..---", "3", "...--",
    "4", "....-", "5", ".....", "6", "-....", "7", "--...",
    "8", "---..", "9", "----.",
    " ", "/"
};

// Function to convert a single character to Morse code
const char* charToMorse(char ch) {
    ch = toupper(ch);
    for (int i = 0; i < 36; i++) {
        if (morseCode[i * 2][0] == ch) {
            return morseCode[i * 2 + 1];
        }
    }
    return ""; // return an empty string for unsupported characters
}

// Function to convert a string to Morse code
void textToMorse(const char *inputText) {
    printf("Morse Code Representation:\n");
    for (int i = 0; i < strlen(inputText); i++) {
        const char *morse = charToMorse(inputText[i]);
        if (strlen(morse) > 0) {
            printf("%s ", morse);
        } else {
            printf("? "); // Unrecognized character
        }
    }
    printf("\n");
}

// Main function
int main() {
    char inputText[MAX_TEXT_LENGTH];

    // Introduction
    printf("******************************************\n");
    printf("** Morse Code Converter - Retro Edition **\n");
    printf("******************************************\n");
    printf("Enter your text (max %d characters): ", MAX_TEXT_LENGTH - 1);
    
    // Read the input from the user
    fgets(inputText, sizeof(inputText), stdin);
    
    // If the input is longer than allowed, truncate it
    inputText[strcspn(inputText, "\n")] = 0; // Remove the newline character

    // Convert to Morse Code
    textToMorse(inputText);

    // Farewell message
    printf("Thanks for using this retro Morse code converter!\n");
    printf("******************************************\n");

    return 0;
}