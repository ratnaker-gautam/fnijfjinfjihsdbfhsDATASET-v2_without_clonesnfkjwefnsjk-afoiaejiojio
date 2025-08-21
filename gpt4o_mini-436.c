//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

void initializeWordEntries(WordEntry *entries, int size) {
    for (int i = 0; i < size; i++) {
        entries[i].count = 0;
        entries[i].word[0] = '\0';
    }
}

int findWordIndex(WordEntry *entries, int size, const char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(entries[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordEntry *entries, int *size, const char *word) {
    int index = findWordIndex(entries, *size, word);
    if (index != -1) {
        entries[index].count++;
    } else {
        if (*size < MAX_WORDS) {
            strcpy(entries[*size].word, word);
            entries[*size].count = 1;
            (*size)++;
        } else {
            printf("Maximum word limit reached. Ignoring: %s\n", word);
        }
    }
}

void printWordFrequencies(const WordEntry *entries, int size) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < size; i++) {
        if (entries[i].count > 0) {
            printf("%s: %d\n", entries[i].word, entries[i].count);
        }
    }
}

void cleanInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

bool isValidWord(const char *word) {
    for (size_t i = 0; i < strlen(word); i++) {
        if (!isalnum(word[i]) && word[i] != '_') {
            return false;
        }
    }
    return true;
}

int main() {
    WordEntry entries[MAX_WORDS];
    int totalWords = 0;
    char input[MAX_WORD_LENGTH];

    initializeWordEntries(entries, MAX_WORDS);

    printf("Welcome to the Word Frequency Counter!\n");
    printf("Enter words (type 'exit' to stop):\n");

    while (true) {
        printf("> ");
        scanf("%s", input);
        cleanInputBuffer();

        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (isValidWord(input)) {
            addWord(entries, &totalWords, input);
        } else {
            printf("Invalid word: %s. Please enter alphanumeric words.\n", input);
        }
    }

    printWordFrequencies(entries, totalWords);

    return 0;
}