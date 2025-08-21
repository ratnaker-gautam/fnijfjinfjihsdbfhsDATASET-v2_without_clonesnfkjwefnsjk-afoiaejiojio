//MISTRAL-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define LENGTH_MORSE_CODE_ARRAY 26

const char morseCode[LENGTH_MORSE_CODE_ARRAY][5] = {
    {".-"},{"-..."},{"-.-."},{"-.."},{"."},{"..-."},{"--."},{"...."},
    {".."},{"..."},{"-."},{"---"},{"----"},{"----."},{"-----"},{"----.."},
    {"-----."},{"--"},{"--.."},{".----"},{"..---"},{"...--"},{"....-"},{"..--.."},
    {"-----"},{"-...."},{"--..."},{"---.."},{"----."},{"-----."},{"--..--"},{"--.--"},
    {"---..--"},{"-----.--"}
};

void printMorseCode(const char morseCodeCharacter[]) {
    for (int i = 0; morseCodeCharacter[i] != '\0'; i++) {
        putchar(morseCodeCharacter[i]);
        switch (morseCodeCharacter[i]) {
            case '.':
                printf(" . ");
                break;
            case '-':
                printf(" - ");
                break;
            case ' ':
                printf("   ");
                break;
        }
    }
    printf("\n");
}

bool isValidCharacter(char character) {
    return (isalpha(character) || isspace(character));
}

int main() {
    char text[101];
    int textLength;
    bool isValidInput;

    printf("Enter Morse code to text conversion text: ");
    scanf("%100s", text);

    textLength = strlen(text);
    isValidInput = true;

    for (int i = 0; i < textLength && isValidInput; i++) {
        if (!isValidCharacter(text[i])) {
            printf("Invalid character '%c' encountered.\n", text[i]);
            isValidInput = false;
            break;
        }
    }

    if (isValidInput) {
        for (int i = 0; i < textLength; i++) {
            if (isalpha(text[i])) {
                for (int j = 0; j < LENGTH_MORSE_CODE_ARRAY; j++) {
                    if (tolower(text[i]) == (char) ('a' + j)) {
                        printMorseCode(morseCode[j]);
                        break;
                    }
                }
            } else if (text[i] == ' ') {
                printf("/");
            }
        }
    }

    return 0;
}