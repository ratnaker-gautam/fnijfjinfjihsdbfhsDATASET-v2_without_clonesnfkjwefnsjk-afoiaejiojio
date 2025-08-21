//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000000 // Maximum number of words to store in the frequency table
#define MAX_WORD_LENGTH 100 // Maximum length of a word

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE *inputFile;
    char inputBuffer[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int i, j;
    WordFrequency frequencyTable[MAX_WORDS];
    bool tableFull = false;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    memset(frequencyTable, 0, sizeof(frequencyTable));

    while (fscanf(inputFile, "%s", inputBuffer)!= EOF) {
        wordLength = strlen(inputBuffer);

        if (wordLength > MAX_WORD_LENGTH) {
            printf("Warning: Word '%s' is too long and will be truncated.\n", inputBuffer);
            wordLength = MAX_WORD_LENGTH;
        }

        strncpy(word, inputBuffer, wordLength);
        word[wordLength] = '\0';

        for (i = 0; i < wordLength; i++) {
            word[i] = tolower(word[i]);
        }

        for (i = 0; i < MAX_WORDS; i++) {
            if (frequencyTable[i].frequency == 0) {
                strncpy(frequencyTable[i].word, word, MAX_WORD_LENGTH);
                frequencyTable[i].frequency = 1;
                break;
            } else if (strcmp(frequencyTable[i].word, word) == 0) {
                frequencyTable[i].frequency++;
                break;
            }
        }

        if (i == MAX_WORDS) {
            tableFull = true;
        }
    }

    if (tableFull) {
        printf("Warning: Frequency table is full. Some words may not be counted.\n");
    }

    fclose(inputFile);

    printf("Word\tFrequency\n");

    for (i = 0; i < MAX_WORDS; i++) {
        if (frequencyTable[i].frequency > 0) {
            printf("%s\t%d\n", frequencyTable[i].word, frequencyTable[i].frequency);
        }
    }

    return 0;
}