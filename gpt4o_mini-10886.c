//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

// Structure to hold word data
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void initializeWordList(Word words[], int *wordCount) {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].count = 0;
    }
    *wordCount = 0;
}

int findWord(Word words[], int wordCount, const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i; // Word found
        }
    }
    return -1; // Word not found
}

void addWord(Word words[], int *wordCount, const char *word) {
    int index = findWord(words, *wordCount, word);
    if (index != -1) {
        words[index].count++; // Increment count if found
    } else if (*wordCount < MAX_WORDS) {
        strcpy(words[*wordCount].word, word);
        words[*wordCount].count = 1;
        (*wordCount)++;
    }
}

void parseFile(const char *filename, Word words[], int *wordCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", buffer) != EOF) {
        // Remove punctuation
        for (int i = 0; buffer[i]; i++) {
            if (ispunct(buffer[i])) {
                buffer[i] = '\0'; // Terminate string at punctuation
                break;
            }
        }
        addWord(words, wordCount, buffer);
    }

    fclose(file);
}

void sortWords(Word words[], int wordCount) {
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (words[i].count < words[j].count) {
                Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void displayResults(Word words[], int wordCount) {
    printf("Word Frequency List:\n");
    printf("--------------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Word words[MAX_WORDS];
    int wordCount;

    initializeWordList(words, &wordCount);
    parseFile(argv[1], words, &wordCount);
    sortWords(words, wordCount);
    displayResults(words, wordCount);

    return 0;
}