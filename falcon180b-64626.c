//Falcon-180B DATASET v1.0 Category: Educational ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 100
#define MAX_WORD 50

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE];
    char word[MAX_WORD];
    WordCount words[10];
    int numWords = 0;
    int i;

    // Check if file exists
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: File not found\n");
        return 1;
    }

    // Read file and count words
    while (fgets(line, MAX_LINE, fp)!= NULL) {
        numWords = 0;
        strcpy(word, "");
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (numWords >= 10) {
                printf("Error: Too many words\n");
                fclose(fp);
                return 1;
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Print word counts
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("Word: %s, Count: %d\n", words[i].word, words[i].count);
    }

    fclose(fp);
    return 0;
}