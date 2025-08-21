//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS_COUNT 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char *token;
    struct WordFrequency wordFrequencyTable[MAX_WORDS_COUNT];
    int wordCount = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        token = strtok(inputBuffer, ",.!?;:");

        while (token!= NULL) {
            if (wordCount >= MAX_WORDS_COUNT) {
                printf("Maximum word count exceeded.\n");
                exit(1);
            }

            int wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                printf("Word length exceeds maximum limit.\n");
                exit(1);
            }

            strcpy(wordFrequencyTable[wordCount].word, token);
            wordFrequencyTable[wordCount].frequency = 1;

            wordCount++;

            token = strtok(NULL, ",.!?;:");
        }
    }

    qsort(wordFrequencyTable, wordCount, sizeof(struct WordFrequency), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].frequency);
    }

    fclose(inputFile);

    return 0;
}