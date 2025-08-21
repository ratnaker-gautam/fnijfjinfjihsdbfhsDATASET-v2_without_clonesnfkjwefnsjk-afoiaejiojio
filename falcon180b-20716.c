//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_CODE_LENGTH 100
#define MAX_CODE_WORD_LENGTH 10
#define MAX_CODE_WORD_COUNT 1000

struct MorseCode {
    char *code;
    char *word;
};

void initializeMorseCodeTable() {
    struct MorseCode morseCodeTable[26] = {
        {"A", ".-"}, {"B", "-..."}, {"C", "-.-."}, {"D", "-.."}, {"E", "."},
        {"F", "..-."}, {"G", "--."}, {"H", "...."}, {"I", ".."}, {"J", ".---"},
        {"K", "-.-"}, {"L", ".-.."}, {"M", "--"}, {"N", "-."}, {"O", "---"},
        {"P", ".--."}, {"Q", "--.-"}, {"R", ".-."}, {"S", "..."}, {"T", "-"},
        {"U", "..-"}, {"V", "...-"}, {"W", ".--"}, {"X", "-..-"}, {"Y", "-.--"},
        {"Z", "--.."}
    };

    int i;
    for (i = 0; i < 26; i++) {
        printf("%c = %s\n", i + 65, morseCodeTable[i].code);
    }
}

int main() {
    char input[MAX_CODE_LENGTH];
    char word[MAX_CODE_WORD_LENGTH];
    int wordCount = 0;
    struct MorseCode morseCodeTable[26];

    initializeMorseCodeTable();

    while (1) {
        printf("Enter a word (or press Enter to quit): ");
        scanf("%s", input);

        if (input[0] == '\0') {
            break;
        }

        int inputLength = strlen(input);
        int wordLength = 0;
        char *p = input;

        while (*p!= '\0') {
            if (isalpha(*p)) {
                if (isupper(*p)) {
                    *p = tolower(*p);
                }

                if (wordLength >= MAX_CODE_WORD_LENGTH) {
                    printf("Error: Word too long.\n");
                    exit(1);
                }

                strncat(word, p, 1);
                wordLength++;
            }

            p++;
        }

        if (wordLength == 0) {
            printf("Error: Invalid input.\n");
            continue;
        }

        char *morseCode = morseCodeTable[(int)word[0] - 65].code;
        printf("%s = %s\n", word, morseCode);
    }

    return 0;
}