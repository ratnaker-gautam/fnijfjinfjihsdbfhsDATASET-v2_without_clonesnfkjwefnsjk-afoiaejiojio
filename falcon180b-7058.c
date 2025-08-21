//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORD_COUNT 1000
#define SPAM_THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile = NULL;
    char line[1000];
    WordCount *wordCounts = NULL;
    int numWords = 0;
    int i, j;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Failed to open input file.\n");
        exit(1);
    }

    // Read input file and count word occurrences
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len <= MAX_WORD_LEN) {
                for (i = 0; i < numWords; i++) {
                    if (strcmp(wordCounts[i].word, token) == 0) {
                        // Word already exists, increment count
                        wordCounts[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    // New word, add to array
                    strcpy(wordCounts[numWords].word, token);
                    wordCounts[numWords].count = 1;
                    numWords++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Calculate spam score for each word
    for (i = 0; i < numWords; i++) {
        wordCounts[i].count = (float)wordCounts[i].count / (float)numWords;
        if (wordCounts[i].count >= SPAM_THRESHOLD) {
            printf("%s is a spam word (%.2f%%).\n", wordCounts[i].word, 100.0 * wordCounts[i].count);
        }
    }

    // Free memory and close input file
    for (i = 0; i < numWords; i++) {
        free(wordCounts[i].word);
    }
    free(wordCounts);
    fclose(inputFile);

    return 0;
}