//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

typedef struct {
    char character;
    const char *morse;
} MorseCode;

// Morse code mapping
MorseCode morseCode[] = {
    {'A', ".-"},  {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."},   {'F', "..-."}, {'G', "--."},  {'H', "...."},
    {'I', ".."},  {'J', ".---"}, {'K', "-.-"},  {'L', ".-.."},
    {'M', "--"},  {'N', "-."},   {'O', "---"},  {'P', ".--."},
    {'Q', "--.-"},{'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"},  {'X', "-..-"},
    {'Y', "-.--"},{'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."},
    {' ', " "}
};

void convertToMorse(char *input, int index) {
    // Base case: return if we reach the end of the string
    if (input[index] == '\0') {
        return;
    }

    // Convert current character to uppercase
    char ch = toupper(input[index]);
    // Find the Morse code for the current character
    for (int i = 0; i < sizeof(morseCode) / sizeof(MorseCode); i++) {
        if (morseCode[i].character == ch) {
            // Print the Morse equivalent and a space
            printf("%s ", morseCode[i].morse);
            break;
        }
    }

    // Recursive call for the next character
    convertToMorse(input, index + 1);
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter text to convert to Morse code (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    printf("Morse Code: ");
    convertToMorse(input, 0);
    printf("\n");

    return 0;
}