//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

WordFrequency wordList[MAX_WORDS];
int totalWords = 0;

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int findWordIndex(const char *word) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addOrUpdateWord(const char *word) {
    int index = findWordIndex(word);
    if (index != -1) {
        wordList[index].count++;
    } else {
        if (totalWords < MAX_WORDS) {
            strcpy(wordList[totalWords].word, word);
            wordList[totalWords].count = 1;
            totalWords++;
        } else {
            printf("Maximum word limit reached. Cannot add more words!\n");
        }
    }
}

void processWord(char *word) {
    if (strlen(word) == 0) {
        return;
    }
    toLowercase(word);
    addOrUpdateWord(word);
}

void processLine(char *line, char delim) {
    char *token = strtok(line, &delim);
    if (token != NULL) {
        processWord(token);
        processLine(NULL, delim); // Recursive call with NULL to continue tokenizing
    }
}

void displayWordFrequencies(int index) {
    if (index < totalWords) {
        printf("%s: %d\n", wordList[index].word, wordList[index].count);
        displayWordFrequencies(index + 1); // Recursive call to process next word
    }
}

int main() {
    char line[256];
    printf("Enter text (type 'exit' to finish input):\n");

    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "exit\n") == 0) {
            break;
        }
        processLine(line, ' '); // Split by space
    }

    printf("\nWord Frequencies:\n");
    displayWordFrequencies(0); // Start displaying from the first word

    return 0;
}