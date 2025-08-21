//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char **argv) {
    FILE *inputFile = NULL;
    char inputBuffer[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS] = { { "", 0 } };
    int numWords = 0;
    int i;

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(inputBuffer, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *token = strtok(inputBuffer, ",.?!;:");
        while (token!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Too many words.\n");
                    fclose(inputFile);
                    return 1;
                }
                strcpy(wordCounts[numWords].word, token);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}