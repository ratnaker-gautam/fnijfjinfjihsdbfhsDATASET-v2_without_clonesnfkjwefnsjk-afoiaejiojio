//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MORSE_LENGTH 6

// Morse code representation for letters and digits
const char *morseCode[][2] = {
    {"A", ".-"},    {"B", "-..."},  {"C", "-.-."},  {"D", "-.."},
    {"E", "."},     {"F", "..-."},  {"G", "--."},   {"H", "...."},
    {"I", ".."},    {"J", ".---"},  {"K", "-.-"},   {"L", ".-.."},
    {"M", "--"},    {"N", "-."},    {"O", "---"},   {"P", ".--."},
    {"Q", "--.-"},  {"R", ".-."},   {"S", "..."},   {"T", "-"},
    {"U", "..-"},   {"V", "...-"},  {"W", ".--"},   {"X", "-..-"},
    {"Y", "-.--"},  {"Z", "--.."},
    
    {"0", "-----"}, {"1", ".----"}, {"2", "..---"}, {"3", "...--"},
    {"4", "....-"}, {"5", "....."}, {"6", "-...."}, {"7", "--..."},
    {"8", "---.."}, {"9", "----."},
    
    {" ", " "}
};

void toUpperCase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

const char* getMorseCode(char ch) {
    for(int i = 0; i < sizeof(morseCode) / sizeof(morseCode[0]); i++) {
        if (toupper(ch) == morseCode[i][0][0]) {
            return morseCode[i][1];
        }
    }
    return ""; // Return empty if not found
}

void textToMorse(const char *text) {
    for(int i = 0; text[i]; i++) {
        const char *morseChar = getMorseCode(text[i]);
        if (morseChar[0] != '\0') {
            printf("%s ", morseChar);
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

int main() {
    char *inputStr = (char*)malloc(256 * sizeof(char));
    if(inputStr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    printf("Enter text to convert to Morse Code (max 255 characters):\n");
    fgets(inputStr, 256, stdin);
    inputStr[strcspn(inputStr, "\n")] = '\0'; // Remove newline character

    toUpperCase(inputStr);
    
    printf("Morse Code:\n");
    textToMorse(inputStr);

    free(inputStr);
    return 0;
}