//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME 256
#define MAX_WORD_LENGTH 50

// Structure to hold word information
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

// Function prototypes
void processFile(const char *filename);
int isWordCharacter(char c);
void addWord(WordEntry *words, int *wordCount, const char *word);
void printSummary(WordEntry *words, int wordCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processFile(argv[1]);
    return 0;
}

// Process the input file to count words
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    WordEntry words[1000];
    int wordCount = 0;
    char buffer[255];
    char currentWord[MAX_WORD_LENGTH];
    int currentIndex = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        for (int i = 0; i < strlen(buffer); i++) {
            if (isWordCharacter(buffer[i])) {
                currentWord[currentIndex++] = buffer[i];
            } else {
                if (currentIndex > 0) {
                    currentWord[currentIndex] = '\0';
                    addWord(words, &wordCount, currentWord);
                    currentIndex = 0; // Reset for the next word
                }
            }
        }

        // To capture any word at the end of the line
        if (currentIndex > 0) {
            currentWord[currentIndex] = '\0';
            addWord(words, &wordCount, currentWord);
            currentIndex = 0;
        }
    }

    fclose(file);
    printSummary(words, wordCount);
}

// Check if character is part of a word
int isWordCharacter(char c) {
    return isalpha(c);
}

// Add word to the word list or increment the existing word count
void addWord(WordEntry *words, int *wordCount, const char *word) {
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    // If word not found, add a new entry
    strcpy(words[*wordCount].word, word);
    words[*wordCount].count = 1;
    (*wordCount)++;
}

// Print the summary of word counts
void printSummary(WordEntry *words, int wordCount) {
    printf("Word Count Summary:\n");
    printf("--------------------\n");

    // Print each word and its count
    for (int i = 0; i < wordCount; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }

    printf("--------------------\n");
    printf("Total unique words: %d\n", wordCount);
}