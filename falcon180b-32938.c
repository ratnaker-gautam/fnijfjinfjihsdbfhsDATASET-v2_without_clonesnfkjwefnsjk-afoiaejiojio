//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 2

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *inputFile;
    char line[1000];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        int wordStart = 0;
        int wordLength = 0;

        for (i = 0; i < strlen(line); i++) {
            if (isspace(line[i])) {
                if (wordLength >= MIN_WORD_LENGTH) {
                    words[numWords].word[wordLength] = '\0';
                    strcpy(words[numWords].word, &line[wordStart]);
                    words[numWords].count = 1;
                    numWords++;
                }
                wordStart = i + 1;
                wordLength = 0;
            } else {
                if (wordLength >= MAX_WORD_LENGTH) {
                    printf("Error: Word is too long.\n");
                    exit(1);
                }
                line[i] = tolower(line[i]);
                words[numWords].word[wordLength] = line[i];
                wordLength++;
            }
        }

        if (wordLength >= MIN_WORD_LENGTH) {
            words[numWords].word[wordLength] = '\0';
            strcpy(words[numWords].word, &line[wordStart]);
            words[numWords].count = 1;
            numWords++;
        }
    }

    fclose(inputFile);

    printf("Enter the word to translate: ");
    scanf("%s", words[0].word);

    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, words[0].word) == 0) {
            printf("Alien: %s\n", words[i].word);
        }
    }

    return 0;
}