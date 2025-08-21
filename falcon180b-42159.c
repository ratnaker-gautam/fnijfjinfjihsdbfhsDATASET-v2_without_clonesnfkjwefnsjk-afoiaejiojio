//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Too many words!\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void checkSpelling(char* input) {
    char word[MAX_WORD_LENGTH];
    int len = 0;
    int i = 0;
    bool startOfWord = true;
    while (*input) {
        if (isalpha(*input)) {
            if (startOfWord) {
                strncpy(word, input, MAX_WORD_LENGTH);
                word[len++] = '\0';
                startOfWord = false;
            } else {
                strncat(word, input, MAX_WORD_LENGTH - len);
            }
        } else {
            startOfWord = true;
        }
        input++;
    }
    if (!startOfWord) {
        strncat(word, "\0", MAX_WORD_LENGTH - len);
        addWord(word);
    }
}

void printWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file!\n");
        exit(1);
    }
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char* input = line;
        while (*input) {
            if (isalpha(*input)) {
                checkSpelling(input);
            }
            input++;
        }
    }
    fclose(fp);
    printWords();
    return 0;
}