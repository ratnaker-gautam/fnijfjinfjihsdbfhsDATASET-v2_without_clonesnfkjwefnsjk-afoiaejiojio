//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initialize(WordFrequency* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].frequency = 0;
        strcpy(words[i].word, "");
    }
}

void addWord(char* word, WordFrequency* words) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        printf("Error: Word is too long.\n");
        return;
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            return;
        }
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "") == 0) {
            strcpy(words[i].word, word);
            words[i].frequency = 1;
            return;
        }
    }
    printf("Error: Maximum number of words reached.\n");
}

void printWordFrequencies(WordFrequency* words) {
    printf("Word\t\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s\t\t%d\n", words[i].word, words[i].frequency);
        }
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    initialize(words);
    while (true) {
        printf("Enter a word (or type 'exit' to quit): ");
        scanf("%s", input);
        if (strcmp(input, "exit") == 0) {
            break;
        }
        addWord(input, words);
    }
    printWordFrequencies(words);
    return 0;
}