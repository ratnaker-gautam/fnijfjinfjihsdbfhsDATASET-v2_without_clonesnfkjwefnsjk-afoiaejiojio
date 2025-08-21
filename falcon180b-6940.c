//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE *file, char *buffer) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (index >= strlen(buffer)) {
            strcat(buffer, " ");
        }
        buffer[index++] = tolower(ch);
    }
    buffer[index] = '\0';
}

void tokenize(char *buffer, WordCount *wordCounts, int numWords) {
    char *token = strtok(buffer, " ");
    int i = 0;

    while (token!= NULL && i < numWords) {
        strcpy(wordCounts[i].word, token);
        wordCounts[i].count = 1;
        i++;
        token = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[MAX_WORD_LENGTH * 100];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readFile(file, buffer);
    tokenize(buffer, wordCounts, MAX_WORDS);
    printWordCounts(wordCounts, numWords);

    fclose(file);
    return 0;
}