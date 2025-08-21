//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: complete
/* This is a C Browser Plugin example program */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords < MAX_WORDS) {
        strcpy(words[numWords].word, word);
        words[numWords].count = 1;
        numWords++;
    }
}

void sortWords() {
    int i, j;
    Word temp;
    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void printWords() {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* file;
    char line[MAX_WORD_LENGTH];
    char* word;
    int count = 0;
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        count++;
        if (count % 1000 == 0) {
            printf("%d lines processed\n", count);
        }
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            addWord(word);
            word = strtok(NULL, ",.!?;:");
        }
    }
    fclose(file);
    sortWords();
    printWords();
    return 0;
}