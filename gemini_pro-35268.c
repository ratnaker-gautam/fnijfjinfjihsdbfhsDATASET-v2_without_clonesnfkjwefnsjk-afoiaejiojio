//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct MorseCodeNode {
    char character;
    char *code;
} MorseCodeNode;

const MorseCodeNode morseCodeTable[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."}, {'F', "..-."},
    {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."},
    {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."},
    {'S', "..."}, {'T', "-"}, {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."},
    {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"}, {'5', "....."},
    {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."}, {'0', "-----"},
    {',', "--..--"}, {'?', "..-..-"}, {'!', "-.-.--"}, {'/', "-..-.--"}, {'(', "-.--."},
    {')', "-.--.-"}, {'&', ".-.-"}, {'"', ".-..-"}, {' ', " "}
};

const int morseCodeTableSize = sizeof(morseCodeTable) / sizeof(MorseCodeNode);

char *convertTextToMorseCode(const char *text) {
    if (text == NULL) {
        return NULL;
    }

    int textLength = strlen(text);
    char *morseCode = malloc(textLength * 5 + 1);  // Assuming each character in Morse code is less than 5 characters long
    if (morseCode == NULL) {
        return NULL;
    }

    int morseCodeIndex = 0;
    for (int i = 0; i < textLength; i++) {
        char character = toupper(text[i]);
        for (int j = 0; j < morseCodeTableSize; j++) {
            if (character == morseCodeTable[j].character) {
                strcpy(&morseCode[morseCodeIndex], morseCodeTable[j].code);
                morseCodeIndex += strlen(morseCodeTable[j].code);
                morseCode[morseCodeIndex++] = ' ';  // Add a space between characters in Morse code
                break;
            }
        }
    }

    morseCode[morseCodeIndex] = '\0';  // Null-terminate the Morse code string
    return morseCode;
}

int main() {
    char *text = "HELLO WORLD";
    char *morseCode = convertTextToMorseCode(text);
    printf("Text: %s\n", text);
    printf("Morse Code: %s\n", morseCode);
    free(morseCode);
    return 0;
}