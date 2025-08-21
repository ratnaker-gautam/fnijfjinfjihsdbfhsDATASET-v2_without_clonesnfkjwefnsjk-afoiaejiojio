//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char character;
    char *morseCode;
} MorseCodeEntry;

static const MorseCodeEntry morseCodeTable[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
    {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
    {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."}, {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."},
    {'9', "----."}, {' ', "   "}
};

static const size_t morseCodeTableSize = sizeof(morseCodeTable) / sizeof(MorseCodeEntry);

char *convertTextToMorseCode(const char *text) {
    size_t textLength = strlen(text);
    char *morseCode = malloc(textLength * 5 + 1); // 5 characters per morse code + 1 for the null terminator
    if (morseCode == NULL) {
        return NULL;
    }

    char *morseCodePtr = morseCode;
    for (size_t i = 0; i < textLength; i++) {
        char character = text[i];
        for (size_t j = 0; j < morseCodeTableSize; j++) {
            if (morseCodeTable[j].character == character) {
                strcpy(morseCodePtr, morseCodeTable[j].morseCode);
                morseCodePtr += strlen(morseCodeTable[j].morseCode);
                *morseCodePtr++ = ' ';
                break;
            }
        }
    }

    *morseCodePtr = '\0';
    return morseCode;
}

int main(void) {
    const char *text = "HELLO WORLD";
    char *morseCode = convertTextToMorseCode(text);
    if (morseCode == NULL) {
        fprintf(stderr, "Error: could not convert text to morse code\n");
        return EXIT_FAILURE;
    }

    printf("Morse code: %s\n", morseCode);
    free(morseCode);
    return EXIT_SUCCESS;
}