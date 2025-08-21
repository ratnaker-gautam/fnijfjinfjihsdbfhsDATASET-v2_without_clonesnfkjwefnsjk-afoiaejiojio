//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int addWord(WordEntry *words, int *wordCount, const char *newWord) {
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i].word, newWord) == 0) {
            words[i].count++;
            return 0; // Word already exists, count incremented.
        }
    }
    // New word case
    if (*wordCount < MAX_WORDS) {
        strcpy(words[*wordCount].word, newWord);
        words[*wordCount].count = 1;
        (*wordCount)++;
        return 1; // New word added successfully.
    }
    return -1; // Unable to add the new word (array full).
}

void printFrequencies(const WordEntry *words, int wordCount) {
    printf("\nWord Frequency Count:\n");
    printf("-----------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    WordEntry words[MAX_WORDS];
    int wordCount = 0;

    char buffer[MAX_WORD_LENGTH];
    
    while (fscanf(file, "%99s", buffer) == 1) {
        toLowerCase(buffer); // Make it case-insensitive.
        
        // Remove punctuation - nifty trick!
        char cleanWord[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; buffer[i]; i++) {
            if (isalnum((unsigned char)buffer[i])) {
                cleanWord[j++] = buffer[i];
            }
        }
        cleanWord[j] = '\0'; // Null-terminate.
        
        if (addWord(words, &wordCount, cleanWord) == -1) {
            printf("Warning: Could not add '%s', too many unique words!\n", cleanWord);
            break; // Stop if we hit the limit.
        }
    }

    fclose(file);
    printFrequencies(words, wordCount);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processFile(argv[1]);
    return EXIT_SUCCESS;
}