//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordCount wordCounts[100];
    int numWords = 0;
    int i;

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, inputFile)!= NULL) {
        int wordCount = 0;
        char *token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            // Convert word to lowercase
            for (i = 0; i < strlen(token); i++) {
                if (isalpha(token[i])) {
                    token[i] = tolower(token[i]);
                }
            }
            // Check if word is already in wordCounts array
            int j;
            for (j = 0; j < numWords; j++) {
                if (strcmp(token, wordCounts[j].word) == 0) {
                    wordCounts[j].count++;
                    break;
                }
            }
            // Add new word to wordCounts array
            if (j == numWords) {
                strcpy(wordCounts[numWords].word, token);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            wordCount++;
            token = strtok(NULL, ",.!?;:\"'");
        }
        // Display word count for line
        printf("Word count for line %d: %d\n", numWords, wordCount);
    }

    fclose(inputFile);
    return 0;
}