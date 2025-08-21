//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void addWord(WordFrequency* wordFrequency, char* word) {
    int i;
    for (i = 0; i < wordFrequency->count; i++) {
        if (strcmp(wordFrequency[i].word, word) == 0) {
            wordFrequency[i].count++;
            return;
        }
    }
    if (wordFrequency->count == MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(wordFrequency[wordFrequency->count].word, word);
    wordFrequency[wordFrequency->count].count = 1;
    wordFrequency->count++;
}

void printWordFrequency(WordFrequency* wordFrequency) {
    int i;
    for (i = 0; i < wordFrequency->count; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].count);
    }
}

int main() {
    char word[MAX_WORD_LENGTH];
    int i;
    WordFrequency wordFrequency = {0};

    printf("Enter text:\n");
    fgets(word, MAX_WORD_LENGTH, stdin);

    char* token = strtok(word, " \t\n\r\f\v");
    while (token!= NULL) {
        if (strlen(token) > 0) {
            addWord(&wordFrequency, token);
        }
        token = strtok(NULL, " \t\n\r\f\v");
    }

    printWordFrequency(&wordFrequency);

    return 0;
}