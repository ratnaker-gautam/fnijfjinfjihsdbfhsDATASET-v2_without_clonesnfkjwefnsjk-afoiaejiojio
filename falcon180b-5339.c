//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords;

void addWord(char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords(FILE *file) {
    int i;
    for (i = 0; i < numWords; i++) {
        fprintf(file, "%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int inWord;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        return 1;
    }

    numWords = 0;
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        inWord = 0;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strncat(word, &line[i], 1);
                inWord = 1;
            } else if (inWord) {
                addWord(word);
                inWord = 0;
            }
        }
        if (inWord) {
            addWord(word);
        }
    }

    printWords(stdout);

    fclose(inputFile);
    return 0;
}