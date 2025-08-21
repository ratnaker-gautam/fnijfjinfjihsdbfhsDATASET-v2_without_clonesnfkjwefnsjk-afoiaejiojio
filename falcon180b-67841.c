//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define NUM_CODES 26

typedef struct {
    char *code;
    char *morse;
} MorseCode;

MorseCode morse_codes[NUM_CODES] = {
    {"A", ".-"},
    {"B", "-..."},
    {"C", "-.-."},
    {"D", "-.."},
    {"E", "."},
    {"F", "..-."},
    {"G", "--."},
    {"H", "...."},
    {"I", ".."},
    {"J", ".---"},
    {"K", "-.-"},
    {"L", ".-.."},
    {"M", "--"},
    {"N", "-."},
    {"O", "---"},
    {"P", ".--."},
    {"Q", "--.-"},
    {"R", ".-."},
    {"S", "..."},
    {"T", "-"},
    {"U", "..-"},
    {"V", "...-"},
    {"W", ".--"},
    {"X", "-..-"},
    {"Y", "-.--"},
    {"Z", "--.."}
};

int main() {
    char input[100];
    int i = 0;
    char *code;
    char *morse_code;

    printf("Enter the text to be converted to Morse code: ");
    fgets(input, 100, stdin);

    while (input[i]) {
        if (isalpha(input[i])) {
            code = toupper(input[i]);

            for (int j = 0; j < NUM_CODES; j++) {
                if (strcmp(morse_codes[j].code, code) == 0) {
                    morse_code = morse_codes[j].morse;
                    printf("%s ", morse_code);
                    break;
                }
            }
        } else {
            printf(" ");
        }
        i++;
    }

    return 0;
}