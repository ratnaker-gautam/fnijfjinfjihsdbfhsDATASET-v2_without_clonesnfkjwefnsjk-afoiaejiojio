//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Structure to hold word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function declarations
void initializeWordCount(WordCount *wordCount);
int processFile(FILE *file, WordCount *wordCount);
void displayWordCounts(WordCount *wordCount, int totalWords);
void sortWordCounts(WordCount *wordCount, int totalWords);
void toLowerCase(char *str);

int main(int argc, char *argv[]) {
    // Visionary output to guide user
    printf("Welcome to the Magical Word Count Tool!\n");
    printf("This enchanting program analyzes a text file and reveals word frequencies.\n");
    
    // Argument check
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // File handling
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    WordCount wordCount[MAX_WORDS];
    int totalWords = 0;

    // Initialize word counts
    for (int i = 0; i < MAX_WORDS; i++) {
        initializeWordCount(&wordCount[i]);
    }

    // Process the file to count words
    totalWords = processFile(file, wordCount);
    fclose(file);

    // Sort and display word counts
    sortWordCounts(wordCount, totalWords);
    displayWordCounts(wordCount, totalWords);

    return 0;
}

// Function to initialize a word count structure
void initializeWordCount(WordCount *wordCount) {
    wordCount->count = 0;
    wordCount->word[0] = '\0';
}

// Function to process the file and count words
int processFile(FILE *file, WordCount *wordCount) {
    char word[MAX_WORD_LENGTH];
    int totalCount = 0;

    while (fscanf(file, "%49s", word) == 1) {
        toLowerCase(word); // Normalize to lower case

        // Check if the word already exists
        int found = 0;
        for (int i = 0; i < totalCount; i++) {
            if (strcmp(wordCount[i].word, word) == 0) {
                wordCount[i].count++;
                found = 1;
                break;
            }
        }
        
        // If not found, add new word
        if (!found && totalCount < MAX_WORDS) {
            strcpy(wordCount[totalCount].word, word);
            wordCount[totalCount].count = 1;
            totalCount++;
        }
    }

    return totalCount;
}

// Function to display word counts
void displayWordCounts(WordCount *wordCount, int totalWords) {
    printf("\nTotal unique words: %d\n", totalWords);
    printf("Words and their counts:\n");
    
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCount[i].word, wordCount[i].count);
    }

    printf("Thank you for using the Magical Word Count Tool. Farewell!\n");
}

// Simple sorting function for word counts
void sortWordCounts(WordCount *wordCount, int totalWords) {
    for (int i = 0; i < totalWords - 1; i++) {
        for (int j = i + 1; j < totalWords; j++) {
            if (wordCount[i].count < wordCount[j].count) {
                WordCount temp = wordCount[i];
                wordCount[i] = wordCount[j];
                wordCount[j] = temp;
            }
        }
    }
}

// Function to convert strings to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}