//Falcon-180B DATASET v1.0 Category: Text processing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int wordCount = 0;
    struct WordFrequency wordFrequencyTable[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        wordCount = 0;
        memset(wordFrequencyTable, 0, sizeof(wordFrequencyTable));

        char *token = strtok(inputBuffer, ",.?!;:");
        while (token!= NULL) {
            wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }

            strncpy(word, token, wordLength);
            word[wordLength] = '\0';

            int i;
            for (i = 0; i < wordCount; i++) {
                if (strcmp(wordFrequencyTable[i].word, word) == 0) {
                    wordFrequencyTable[i].frequency++;
                    break;
                }
            }

            if (i == wordCount) {
                strcpy(wordFrequencyTable[wordCount].word, word);
                wordFrequencyTable[wordCount].frequency = 1;
                wordCount++;
            }

            if (wordCount >= MAX_WORDS) {
                break;
            }

            token = strtok(NULL, ",.?!;:");
        }

        printf("Total words: %d\n", wordCount);

        for (int i = 0; i < wordCount; i++) {
            printf("%s: %d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].frequency);
        }

        printf("\n");
    }

    fclose(inputFile);

    return 0;
}