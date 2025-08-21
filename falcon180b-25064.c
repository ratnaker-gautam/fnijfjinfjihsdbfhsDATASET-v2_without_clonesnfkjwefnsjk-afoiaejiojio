//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MORSE_CODE_TABLE_SIZE 26

struct MorseCodeTable {
    char letter;
    char morseCode[5];
};

static struct MorseCodeTable morseCodeTable[MORSE_CODE_TABLE_SIZE] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
    {'E', "."}, {'F', "..-."}, {'G', "--."}, {'H', "...."},
    {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."},
    {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."},
    {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."}, {'0', "-----"}, {'1', ".----"},
    {'2', "..---"}, {'3', "...--"}, {'4', "....-"}, {'5', "....."},
    {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."}
};

static char morseCodeTableLookup(char letter) {
    for (int i = 0; i < MORSE_CODE_TABLE_SIZE; i++) {
        if (morseCodeTable[i].letter == letter) {
            return morseCodeTable[i].morseCode[0];
        }
    }
    return '\0';
}

int main() {
    char input[1000];
    printf("Enter text to convert to Morse code:\n");
    fgets(input, sizeof(input), stdin);

    printf("Morse code:\n");
    for (int i = 0; input[i]!= '\0'; i++) {
        char letter = toupper(input[i]);
        if (isalpha(letter)) {
            char morseCode = morseCodeTableLookup(letter);
            if (morseCode!= '\0') {
                printf("%c ", morseCode);
            } else {
                printf(" ");
            }
        } else {
            printf(" ");
        }
    }

    return 0;
}