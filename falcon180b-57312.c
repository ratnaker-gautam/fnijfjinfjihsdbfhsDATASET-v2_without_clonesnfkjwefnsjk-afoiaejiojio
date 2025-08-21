//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;
    int wordCounts[MAX_WORD_LENGTH];
    int maxCount = 0;
    char maxWord[MAX_WORD_LENGTH];

    inputFile = fopen("example.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            } else {
                line[i] = '\0';
            }
        }

        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Max number of words reached.\n");
                break;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;

            int wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Word too long.\n");
                break;
            }

            wordCounts[wordLength]++;
            if (wordCounts[wordLength] > maxCount) {
                maxCount = wordCounts[wordLength];
                strcpy(maxWord, word);
            }

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    printf("Number of unique words: %d\n", numWords);
    printf("Longest word: %s (%d characters)\n", maxWord, maxCount);

    int totalWords = 0;
    for (i = 0; i < numWords; i++) {
        totalWords += words[i].count;
    }

    printf("Total words: %d\n", totalWords);

    return 0;
}