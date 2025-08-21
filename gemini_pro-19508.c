//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Morse code dictionary
char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "-....", "--...", ".-.-.-", "--..--", ".-....", "..--..", "-.-.-.-"
};

// Mapping from characters to Morse code indices
int charToMorse[256];

// Mapping from Morse code indices to characters
char morseToChar[33];

// Function to initialize the character to Morse code mapping
void initCharToMorse() {
    for (int i = 0; i < 26; i++) {
        charToMorse[toupper('a') + i] = i;
    }
    for (int i = 0; i < 10; i++) {
        charToMorse['0' + i] = 26 + i;
    }
}

// Function to initialize the Morse code to character mapping
void initMorseToChar() {
    for (int i = 0; i < 33; i++) {
        morseToChar[i] = ' ';
    }
    for (int i = 0; i < 26; i++) {
        morseToChar[i] = 'a' + i;
    }
    for (int i = 0; i < 10; i++) {
        morseToChar[26 + i] = '0' + i;
    }
}

// Function to convert a character to Morse code
char *charToMorseCode(char c) {
    int index = charToMorse[toupper(c)];
    return morseCode[index];
}

// Function to convert a string to Morse code
char *stringToMorseCode(char *str) {
    char *morseCode = malloc(strlen(str) * 5 + 1);
    int index = 0;
    for (int i = 0; i < strlen(str); i++) {
        char *morse = charToMorseCode(str[i]);
        strcat(morseCode, morse);
        strcat(morseCode, " ");
        index += strlen(morse) + 1;
    }
    morseCode[index - 1] = '\0';
    return morseCode;
}

// Function to convert Morse code to a character
char morseCodeToChar(char *morseCode) {
    for (int i = 0; i < 33; i++) {
        if (strcmp(morseCode, morseCode[i]) == 0) {
            return morseToChar[i];
        }
    }
    return ' ';
}

// Function to convert Morse code to a string
char *morseCodeToString(char *morseCode) {
    char *str = malloc(strlen(morseCode) / 5 + 1);
    int index = 0;
    char *token = strtok(morseCode, " ");
    while (token != NULL) {
        str[index++] = morseCodeToChar(token);
        token = strtok(NULL, " ");
    }
    str[index] = '\0';
    return str;
}

// Main function
int main() {
    // Initialize the character to Morse code and Morse code to character mappings
    initCharToMorse();
    initMorseToChar();

    // Get the input string
    char *str = malloc(1024);
    printf("Enter a string to convert to Morse code: ");
    scanf("%s", str);

    // Convert the string to Morse code
    char *morseCode = stringToMorseCode(str);

    // Print the Morse code
    printf("Morse code: %s\n", morseCode);

    // Convert the Morse code back to a string
    char *decodedStr = morseCodeToString(morseCode);

    // Print the decoded string
    printf("Decoded string: %s\n", decodedStr);

    // Free the allocated memory
    free(str);
    free(morseCode);
    free(decodedStr);

    return 0;
}