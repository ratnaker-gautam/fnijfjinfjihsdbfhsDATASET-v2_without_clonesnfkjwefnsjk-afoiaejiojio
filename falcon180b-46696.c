//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void readResume(char *filename, WordCount *wordCounts, int numWords) {
    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: too many unique words in resume\n");
                    exit(1);
                }
                wordCounts[numWords].word = strdup(token);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(fp);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s resume.txt\n", argv[0]);
        exit(1);
    }

    readResume(argv[1], wordCounts, numWords);
    printWordCounts(wordCounts, numWords);

    return 0;
}