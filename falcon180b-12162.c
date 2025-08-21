//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORD_LENGTH 1000
#define MAX_WORD_COUNT 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int numWords = 0;
    int i;

    // Initialize all word counts to 0
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        wordCounts[i].count = 0;
    }

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    // Read input file and count words
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *p = strtok(line, ",.?!;:");
        while (p!= NULL) {
            if (strlen(p) > 0) {
                // Convert word to lowercase
                strcpy(word, p);
                for (i = 0; i < strlen(word); i++) {
                    word[i] = tolower(word[i]);
                }
                // Increment word count
                numWords++;
                if (numWords <= MAX_WORD_COUNT) {
                    wordCounts[numWords - 1].count++;
                }
            }
            p = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words by count
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print word counts
    printf("Word Counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Close input file
    fclose(fp);
    return 0;
}