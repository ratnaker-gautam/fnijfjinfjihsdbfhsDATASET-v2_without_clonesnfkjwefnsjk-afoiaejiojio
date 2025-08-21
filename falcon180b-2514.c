//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MORSE_CODE_DICT_SIZE 26

struct MorseCodeDict {
    char morse[4];
    char letter;
};

static struct MorseCodeDict morseCodeDict[] = {
    {'A', '.-'},
    {'B', '-...'},
    {'C', '-.-.'},
    {'D', '-..'},
    {'E', '.'},
    {'F', '..-.'},
    {'G', '--.'},
    {'H', '....'},
    {'I', '..'},
    {'J', '.---'},
    {'K', '-.-'},
    {'L', '.-..'},
    {'M', '--'},
    {'N', '-.'},
    {'O', '---'},
    {'P', '.--.'},
    {'Q', '--.-'},
    {'R', '.-.'},
    {'S', '...'},
    {'T', '-'},
    {'U', '..-'},
    {'V', '...-'},
    {'W', '.--'},
    {'X', '-..-'},
    {'Y', '-.--'},
    {'Z', '--..'},
    {'1', '.----'},
    {'2', '..---'},
    {'3', '...--'},
    {'4', '....-'},
    {'5', '.....'},
    {'6', '-....'},
    {'7', '--...'},
    {'8', '---..'},
    {'9', '----.'},
    {'0', '-----'}
};

int main() {
    char input[100];
    char morseOutput[100];
    int inputLength, morseOutputLength = 0;

    printf("Enter your text: ");
    fgets(input, sizeof(input), stdin);
    inputLength = strlen(input);

    for (int i = 0; i < inputLength; i++) {
        if (isalpha(input[i])) {
            char letter = toupper(input[i]);
            struct MorseCodeDict *morseCode = NULL;

            for (int j = 0; j < MORSE_CODE_DICT_SIZE; j++) {
                if (morseCodeDict[j].letter == letter) {
                    morseCode = &morseCodeDict[j];
                    break;
                }
            }

            if (morseCode!= NULL) {
                strncat(morseOutput, morseCode->morse, sizeof(morseOutput) - morseOutputLength);
                morseOutputLength += strlen(morseCode->morse);
            } else {
                strncat(morseOutput, " ", sizeof(morseOutput) - morseOutputLength);
            }
        } else {
            strncat(morseOutput, " ", sizeof(morseOutput) - morseOutputLength);
        }
    }

    printf("Morse code output: %s\n", morseOutput);

    return 0;
}