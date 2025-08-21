//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 5000

typedef struct {
    char *word;
    int count;
} WordFrequency;

void readInput(FILE *fp, WordFrequency *words, int numWords) {
    char line[MAX_WORD_LENGTH];
    char *word;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, ",.?!;:\n");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                int i;
                for (i = 0; i < numWords; i++) {
                    if (strcmp(word, words[i].word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    if (numWords >= MAX_NUM_WORDS) {
                        printf("Error: Maximum number of words reached.\n");
                        exit(1);
                    }
                    words[numWords].word = strdup(word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            word = strtok(NULL, ",.?!;:\n");
        }
    }
}

void printResults(WordFrequency *words, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    WordFrequency words[MAX_NUM_WORDS];
    int numWords = 0;
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        exit(1);
    }
    readInput(fp, words, numWords);
    fclose(fp);
    printResults(words, numWords);
    return 0;
}