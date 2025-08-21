//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define WORD_LENGTH 10000

typedef struct {
    char* word;
    int frequency;
} WordFrequency;

WordFrequency words[MAX_WORDS];
int numWords = 0;

void initialize() {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = (char*)malloc(WORD_LENGTH * sizeof(char));
        words[i].frequency = 0;
    }
}

void addWord(char* word) {
    int length = strlen(word);
    if (length > WORD_LENGTH) {
        printf("Error: Word is too long.\n");
        return;
    }
    for (int i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    strcpy(words[numWords].word, word);
    words[numWords].frequency = 1;
    numWords++;
}

void printFrequencies() {
    printf("Word\t\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    initialize();
    char input[100];
    printf("Enter words (type \"done\" when finished):\n");
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char* word = strtok(input, " ");
        while (word!= NULL) {
            addWord(word);
            word = strtok(NULL, " ");
        }
    }
    printFrequencies();
    return 0;
}