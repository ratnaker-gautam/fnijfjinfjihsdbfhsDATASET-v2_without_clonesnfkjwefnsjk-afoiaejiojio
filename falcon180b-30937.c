//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char inputBuffer[10000];
    char *word;
    int wordLen;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        word = strtok(inputBuffer, ",.?!;:");
        while (word!= NULL) {
            wordLen = strlen(word);
            if (wordLen > 0 && wordLen <= MAX_WORD_LEN) {
                for (i = 0; i < numWords; i++) {
                    if (strcmp(wordCounts[i].word, word) == 0) {
                        wordCounts[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    strncpy(wordCounts[numWords].word, word, MAX_WORD_LEN);
                    wordCounts[numWords].count = 1;
                    numWords++;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%-20s %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}