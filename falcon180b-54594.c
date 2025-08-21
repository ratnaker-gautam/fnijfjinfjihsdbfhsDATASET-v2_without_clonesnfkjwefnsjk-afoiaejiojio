//Falcon-180B DATASET v1.0 Category: Text processing ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wordA = a;
    const WordCount *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char inputBuffer[1024];
    char wordBuffer[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        char *token = strtok(inputBuffer, ",.?!;:");
        while (token!= NULL) {
            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Warning: Word too long - %s\n", token);
            } else {
                strcpy(wordBuffer, token);
                for (i = 0; i < wordLength; i++) {
                    wordBuffer[i] = tolower(wordBuffer[i]);
                }
                int wordFound = false;
                for (i = 0; i < numWords; i++) {
                    if (strcmp(wordBuffer, wordCounts[i].word) == 0) {
                        wordCounts[i].count++;
                        wordFound = true;
                        break;
                    }
                }
                if (!wordFound) {
                    if (numWords >= MAX_WORDS) {
                        printf("Error: Too many words\n");
                        fclose(inputFile);
                        return 1;
                    }
                    strcpy(wordCounts[numWords].word, wordBuffer);
                    wordCounts[numWords].count = 1;
                    numWords++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}