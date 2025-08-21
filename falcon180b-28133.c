//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char wordBuffer[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        int wordIndex = 0;
        char *token = strtok(inputBuffer, " \t\n\r\f\v.,!?;:\"'");

        while (token!= NULL && numWords < MAX_WORDS) {
            int wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }

            strncpy(wordBuffer, token, wordLength);
            wordBuffer[wordLength] = '\0';

            for (int i = 0; i < wordLength; i++) {
                wordBuffer[i] = tolower(wordBuffer[i]);
            }

            WordFrequency *word = &wordFrequencies[numWords];
            strcpy(word->word, wordBuffer);
            word->count = 1;

            numWords++;

            token = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    return 0;
}