//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 1000
#define MAX_CODE_LEN 1000

struct MorseCode {
    char letter;
    char code[MAX_CODE_LEN];
};

int main() {
    struct MorseCode morseTable[26] = {
        {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},
        {'E', "."}, {'F', "..-."}, {'G', "--."}, {'H', "...."},
        {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."},
        {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."},
        {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
        {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
        {'Y', "-.--"}, {'Z', "--.."}, {' ', "/"}
    };

    char input[MAX_WORD_LEN];
    char output[MAX_CODE_LEN];
    int i, j, len;

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LEN, stdin);

    len = strlen(input);
    for (i = 0; i < len; i++) {
        if (isalpha(input[i])) {
            input[i] = toupper(input[i]);

            for (j = 0; j < 26; j++) {
                if (morseTable[j].letter == input[i]) {
                    strcpy(output, morseTable[j].code);
                    break;
                }
            }

            printf("%c -> %s\n", input[i], output);
        } else {
            printf("%c -> / (space)\n", input[i]);
        }
    }

    return 0;
}