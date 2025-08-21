//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE *file, char *buffer) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            buffer[i++] = tolower(ch);
        } else if (isspace(ch)) {
            buffer[i] = '\0';
            i = 0;
        }
    }

    if (i > 0) {
        buffer[i] = '\0';
    }
}

void countWords(char *buffer, WordCount *wordCounts, int numWords) {
    char *word = strtok(buffer, " ");

    while (word!= NULL && numWords > 0) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }

        if (i == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words (%d) exceeded.\n", MAX_WORDS);
                exit(1);
            }

            strcpy(wordCounts[numWords].word, word);
            wordCounts[numWords].count = 1;
            numWords++;
        }

        word = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    printf("Word Counts:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    char buffer[MAX_WORD_LENGTH * 100];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    readFile(file, buffer);
    countWords(buffer, wordCounts, numWords);
    printWordCounts(wordCounts, numWords);

    fclose(file);

    return 0;
}