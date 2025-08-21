//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 20000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int count;
} WordFrequency;

void addWord(WordFrequency *freq, char *word) {
    int i;
    for (i = 0; i < freq->count; i++) {
        if (strcmp(freq->words[i].word, word) == 0) {
            freq->words[i].count++;
            return;
        }
    }
    if (freq->count >= MAX_WORDS) {
        printf("Warning: Maximum number of words reached\n");
        return;
    }
    strcpy(freq->words[freq->count].word, word);
    freq->words[freq->count].count = 1;
    freq->count++;
}

void printFrequency(WordFrequency freq) {
    int i;
    for (i = 0; i < freq.count; i++) {
        printf("%s: %d\n", freq.words[i].word, freq.words[i].count);
    }
}

int isWord(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    WordFrequency freq = {0};
    int inWord = false;

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error: Unable to open file\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            inWord = true;
            strcpy(word, "");
            strcat(word, ch);
        } else if (inWord) {
            strcat(word, ch);
        } else if (isWord(word)) {
            addWord(&freq, word);
            inWord = false;
            strcpy(word, "");
        }
    }

    if (isWord(word)) {
        addWord(&freq, word);
    }

    fclose(file);

    printFrequency(freq);

    return 0;
}