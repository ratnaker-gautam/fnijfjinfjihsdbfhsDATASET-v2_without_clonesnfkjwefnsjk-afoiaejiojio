//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 32

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

void addWord(WordCount *wordCounts, int numWords, char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    if (numWords < MAX_WORDS) {
        strcpy(wordCounts[numWords].word, word);
        wordCounts[numWords].count = 1;
        numWords++;
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[256];
    char word[WORD_LENGTH];
    int numWords = 0;
    WordCount wordCounts[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, 256, file)!= NULL) {
        int i, j;
        char *token;
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            i = 0;
            while (isalpha(token[i]) || isdigit(token[i])) {
                word[i] = tolower(token[i]);
                i++;
            }
            word[i] = '\0';
            addWord(wordCounts, numWords, word);
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printWordCounts(wordCounts, numWords);

    return 0;
}