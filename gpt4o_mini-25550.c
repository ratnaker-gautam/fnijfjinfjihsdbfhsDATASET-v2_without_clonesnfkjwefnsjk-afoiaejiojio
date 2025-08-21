//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

void initializeWordEntry(WordEntry *entry, const char *word) {
    strncpy(entry->word, word, MAX_WORD_LENGTH - 1);
    entry->word[MAX_WORD_LENGTH - 1] = '\0';
    entry->count = 1;
}

int findWordIndex(WordEntry words[], int numWords, const char *word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordEntry words[], int *numWords, const char *word) {
    int index = findWordIndex(words, *numWords, word);
    if (index == -1) {
        if (*numWords < MAX_WORDS) {
            initializeWordEntry(&words[*numWords], word);
            (*numWords)++;
        }
    } else {
        words[index].count++;
    }
}

void printWordFrequency(const WordEntry words[], int numWords) {
    printf("\nWord Frequency Count:\n");
    printf("----------------------\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char) word[i]);
    }
}

void cleanWord(char *word) {
    char *ptr = word;
    while (*ptr) {
        if (isalpha((unsigned char) *ptr) || *ptr == '\'') {
            ptr++;
        } else {
            *ptr = '\0';
            break;
        }
    }
}

int main() {
    WordEntry words[MAX_WORDS];
    int numWords = 0;

    printf("Welcome to the Word Frequency Counter!\n");
    printf("Enter text (Ctrl+D to end input):\n");

    char input[MAX_WORD_LENGTH];
    while (fgets(input, sizeof(input), stdin)) {
        char *token = strtok(input, " \n");
        while (token != NULL) {
            cleanWord(token);
            if (strlen(token) > 0) {
                toLowerCase(token);
                addWord(words, &numWords, token);
            }
            token = strtok(NULL, " \n");
        }
    }

    printWordFrequency(words, numWords);
    
    return 0;
}