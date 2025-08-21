//MISTRAL-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LENGTH_OF_MORSE_CODE_TABLE 128

char morseCodeTable[LENGTH_OF_MORSE_CODE_TABLE] = {
    'A', '.-', 'B', '-...', 'C', '-.-.', 'D', '-..', 'E', '.', 'F', '..-.', 'G', '--.', 'H', '....',
    'I', '..', 'J', '.---', 'K', '-.-', 'L', '.-..', 'M', '--', 'N', '-.', 'O', '---', 'P', '.--.',
    'Q', '--.-', 'R', '.-.', 'S', '...', 'T', '-', 'U', '..-', 'V', '...-', 'W', '.--', 'X', '-..-',
    'Y', '-.--', 'Z', '--..', '1', '.----', '2', '..---', '3', '...--', '4', '....-', '5', '.....',
    '6', '-....', '7', '--...', '8', '---..', '9', '----.', '0', '-----', '.', '-', '?', '--..--'
};

void printMorseCode(char morseCode) {
    int index = morseCode - 'A' + 1;
    if (index > 26 && index < 33) { // digits
        index -= 10;
    }

    printf("%s", &morseCodeTable[index * 2]);
}

void printSpace() {
    printf(" ");
}

void printDot() {
    printf(".");
}

void printDash() {
    printf("-");
}

void printLetterOrDigit(char c) {
    if (isalnum(c)) {
        printMorseCode(c);
        printSpace();
    } else {
        switch (c) {
            case ' ': printSpace(); break;
            case '.': printDot(); break;
            case '-': printDash(); break;
            case ',': printDash(); printDot(); printDot(); printDot(); printSpace(); break;
            case '!': printDash(); printDash(); printDot(); printDash(); printDot(); printDash(); printDot(); printSpace(); break;
            default: printf("Unknown character: %c", c);
        }
    }
}

void convertTextToMorseCode(char* text) {
    int length = strlen(text);

    for (int i = 0; i < length; ++i) {
        printLetterOrDigit(text[i]);
    }
}

int main() {
    char text[100];

    printf("Enter text to convert to Morse code: ");
    fgets(text, sizeof(text), stdin);

    text[strcspn(text, "\n")] = '\0'; // remove newline character

    printf("\nMorse code: ");
    convertTextToMorseCode(text);

    printf("\n");

    return EXIT_SUCCESS;
}