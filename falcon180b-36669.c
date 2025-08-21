//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int numWords = 0;
    WordCount wordCounts[MAX_NUM_WORDS];
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, 100, file)!= NULL) {
        numWords = 0;
        for (i = 0; i < MAX_NUM_WORDS; i++) {
            wordCounts[i].count = 0;
        }

        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Warning: maximum number of words reached.\n");
                break;
            }

            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count++;
            numWords++;

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}