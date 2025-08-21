//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 1000

typedef struct {
    char *code;
    int length;
} MorseCode;

MorseCode morse_codes[] = {
    {".-", 2},
    {"-...", 4},
    {"-.-.", 4},
    {"-..", 4},
    {".", 1},
    {"..-.", 5},
    {"--.", 4},
    {"....", 5},
    {"..", 2},
    {".", 1},
    {"-..-.", 6},
    {"-.-", 3},
    {"-.--", 5},
    {"--..", 5},
    {".", 1},
    {"..-.-.", 7},
    {"--.-", 4},
    {"", 0}
};

int main() {
    char input[MAX_CODE_LENGTH];
    int length = 0;

    printf("Enter text to convert to Morse code: ");
    fgets(input, MAX_CODE_LENGTH, stdin);

    length = strlen(input);

    for (int i = 0; i < length; i++) {
        char c = tolower(input[i]);
        MorseCode *morse_code = NULL;

        for (int j = 0; morse_codes[j].code!= NULL; j++) {
            if (morse_codes[j].code[0] == c) {
                morse_code = &morse_codes[j];
                break;
            }
        }

        if (morse_code!= NULL) {
            printf("%s ", morse_code->code);
        } else {
            printf(". ");
        }
    }

    printf("\n");

    return 0;
}