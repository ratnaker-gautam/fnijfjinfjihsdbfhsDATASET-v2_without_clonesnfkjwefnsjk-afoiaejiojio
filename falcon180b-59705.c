//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCountPair;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char inputLine[MAX_WORD_LENGTH];
    char *token;
    WordCountPair wordCountPairs[MAX_NUM_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(inputLine, MAX_WORD_LENGTH, inputFile)!= NULL) {
        token = strtok(inputLine, ",.!?;:\"'");
        while (token!= NULL && numWords < MAX_NUM_WORDS) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordCountPairs[i].word, token) == 0) {
                    wordCountPairs[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(wordCountPairs[numWords].word, token);
                wordCountPairs[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCountPairs[i].word, wordCountPairs[i].count);
    }

    return 0;
}