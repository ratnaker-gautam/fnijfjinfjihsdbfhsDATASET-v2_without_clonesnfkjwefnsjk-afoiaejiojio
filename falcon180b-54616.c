//Falcon-180B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char inputLine[1000];
    char *token;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i, j;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read in the input file and count the occurrences of each word
    while (fgets(inputLine, sizeof(inputLine), inputFile)!= NULL) {
        token = strtok(inputLine, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) { // New word
                if (numWords >= MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }
                strcpy(wordCounts[numWords].word, token);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    // Print out the word counts
    printf("Word Counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    fclose(inputFile);
    return 0;
}