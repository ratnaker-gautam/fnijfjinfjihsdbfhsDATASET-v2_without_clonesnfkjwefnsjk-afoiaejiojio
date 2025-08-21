//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 100

// Morse Code Dictionary
const char *morseCode[] = {
    ".-",    "-...",  "-.-.",  "-..",   ".",     "..-.",  "--.",   "....",
    "..",    ".---",  "-.-",   ".-..",  "--",    "-.",    "---",   ".--.",
    "--.-",  ".-.",   "...",   "-",     "..-",   "...-",  ".--",   "-..-",
    "-.--",  "--..",  // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...",
    "---..", "----."   // 0-9
};

// Get Morse code for a character
const char* getMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26];
    } else {
        return ""; // return empty string for unsupported characters
    }
}

// Convert text to Morse code
void textToMorse(const char *inputText, char *outputMorse) {
    int length = strlen(inputText);
    outputMorse[0] = '\0'; // Initialize output string

    for (int i = 0; i < length; i++) {
        char c = toupper(inputText[i]); // convert to uppercase
        if (c == ' ') {
            strcat(outputMorse, " / "); // Space between words
        } else {
            const char *morseChar = getMorse(c);
            if (strcmp(morseChar, "") != 0) {
                strcat(outputMorse, morseChar);
                strcat(outputMorse, " "); // Space between letters
            }
        }
    }
}

int main() {
    char inputText[MAX_TEXT_LENGTH];
    char outputMorse[MAX_TEXT_LENGTH * 6]; // Allocate enough space for morse output

    printf("Welcome to Text to Morse Code Converter!\n");
    printf("Please enter a message (max %d characters): \n", MAX_TEXT_LENGTH);
    
    // Get the text from user
    fgets(inputText, sizeof(inputText), stdin);
    
    // Remove newline character if present
    size_t len = strlen(inputText);
    if (len > 0 && inputText[len - 1] == '\n') {
        inputText[len - 1] = '\0';
    }

    // Convert text to Morse code
    textToMorse(inputText, outputMorse);

    // Display Morse code
    printf("\nYour Morse Code:\n%s\n", outputMorse);

    return 0;
}