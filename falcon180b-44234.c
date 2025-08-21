//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    char *suggestion;
} SpellCheckEntry;

SpellCheckEntry spellCheckTable[MAX_WORDS];

int main() {
    FILE *dictionaryFile;
    char line[MAX_WORD_LENGTH];
    int wordCount = 0;

    dictionaryFile = fopen("dictionary.txt", "r");

    if (dictionaryFile == NULL) {
        printf("Error: Unable to open dictionary file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, dictionaryFile)!= NULL) {
        if (wordCount >= MAX_WORDS) {
            printf("Error: Dictionary is too large.\n");
            fclose(dictionaryFile);
            return 1;
        }

        int length = strlen(line);

        if (length > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            fclose(dictionaryFile);
            return 1;
        }

        strcpy(spellCheckTable[wordCount].word, line);
        spellCheckTable[wordCount].suggestion = NULL;

        wordCount++;
    }

    fclose(dictionaryFile);

    char input[MAX_WORD_LENGTH];
    printf("Enter text to spell check:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    int inputLength = strlen(input);

    for (int i = 0; i < inputLength; i++) {
        char c = toupper(input[i]);

        if (!isalpha(c)) {
            continue;
        }

        int wordIndex = 0;

        while (spellCheckTable[wordIndex].word[0]!= '\0') {
            if (strcmp(spellCheckTable[wordIndex].word, input) == 0) {
                break;
            }

            wordIndex++;
        }

        if (spellCheckTable[wordIndex].word[0] == '\0') {
            printf("Error: Unknown word '%c'.\n", c);
        } else if (spellCheckTable[wordIndex].suggestion!= NULL) {
            printf("Did you mean '%s'?\n", spellCheckTable[wordIndex].suggestion);
        }
    }

    return 0;
}