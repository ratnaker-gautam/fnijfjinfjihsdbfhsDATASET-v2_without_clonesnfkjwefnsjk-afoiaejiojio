//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME 100
#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

// Structure to hold words and their frequencies
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFreq;

// Function prototypes
void countWordsFromFile(const char *filename);
void addToWordList(WordFreq *wordList, int *wordCount, const char *word);
void printWordFrequencies(WordFreq *wordList, int wordCount);
int isSeparator(char c);

// Main function
int main() {
    char filename[MAX_FILENAME];

    printf("Welcome to the Word Count Tool!\n");
    printf("Please enter the filename to analyze (including .txt): ");
    fgets(filename, sizeof(filename), stdin);
    
    // Remove newline character from filename if present
    filename[strcspn(filename, "\n")] = 0;

    countWordsFromFile(filename);

    return 0;
}

// Function to count words from given file
void countWordsFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    WordFreq wordList[MAX_WORDS];
    int wordCount = 0;

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *word = strtok(buffer, " \t\n\r");
        while (word != NULL) {
            // Convert word to lowercase
            for (int i = 0; word[i]; i++) {
                word[i] = tolower(word[i]);
            }
            addToWordList(wordList, &wordCount, word);
            word = strtok(NULL, " \t\n\r");
        }
    }

    fclose(file);

    printWordFrequencies(wordList, wordCount);
}

// Function to add a word to the list or update its frequency
void addToWordList(WordFreq *wordList, int *wordCount, const char *word) {
    for (int i = 0; i < *wordCount; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].frequency++;
            return;
        }
    }

    if (*wordCount < MAX_WORDS) {
        strcpy(wordList[*wordCount].word, word);
        wordList[*wordCount].frequency = 1;
        (*wordCount)++;
    }
}

// Function to print the word frequencies
void printWordFrequencies(WordFreq *wordList, int wordCount) {
    printf("\nWord Frequencies:\n");
    printf("-----------------\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].frequency);
    }
    
    printf("-----------------\n");
    printf("Total unique words: %d\n", wordCount);
}

// Function to check if a character is a separator
int isSeparator(char c) {
    return (c == ' ' || c == '\n' || c == '\t' || c == '.' || c == ',' || c == ';' || c == '!' || c == '?');
}