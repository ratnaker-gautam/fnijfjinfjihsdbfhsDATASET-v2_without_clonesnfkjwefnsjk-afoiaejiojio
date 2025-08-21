//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int count;
} WordList;

void initializeWordList(WordList *list) {
    list->count = 0;
}

void addWord(WordList *list, const char *word) {
    if (list->count < MAX_WORDS) {
        strncpy(list->words[list->count++], word, MAX_WORD_LENGTH - 1);
        list->words[list->count - 1][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
    }
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

void processLine(const char *line, WordList *list) {
    char word[MAX_WORD_LENGTH];
    const char *ptr = line;
    while (*ptr) {
        while (*ptr && !isalpha(*ptr)) ptr++;  // Skip non-alpha characters
        if (*ptr) {
            char *wptr = word;
            while (*ptr && isalpha(*ptr) && (wptr - word) < MAX_WORD_LENGTH - 1) {
                *wptr++ = *ptr++;
            }
            *wptr = '\0';  // Null-terminate the word
            addWord(list, word);
        }
    }
}

void printWordList(const WordList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->words[i]);
    }
}

void sortWords(WordList *list) {
    qsort(list->words, list->count, sizeof(list->words[0]), compareWords);
}

int main() {
    printf("Welcome to the Visionary Text Processor!\n");
    printf("Type text input (Ctrl+D to stop):\n");

    char line[MAX_LINE_LENGTH];
    WordList wordList;
    initializeWordList(&wordList);

    // Reading input until EOF
    while (fgets(line, sizeof(line), stdin)) {
        processLine(line, &wordList);
    }

    printf("\nUnique Words Extracted:\n");
    
    // Sort and print words
    sortWords(&wordList);
    
    printWordList(&wordList);

    printf("Total unique words: %d\n", wordList.count);
    
    return 0;
}