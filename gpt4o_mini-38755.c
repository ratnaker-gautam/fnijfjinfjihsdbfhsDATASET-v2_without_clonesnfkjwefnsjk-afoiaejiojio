//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 100

// Structure to hold statistics about a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void processFile(const char *filename);
void printWordCounts(WordCount *wordCounts, int totalWords);
void freeMemory(WordCount *wordCounts);
int compareWordCount(const void *a, const void *b);
void printUsage();

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printUsage();
        return 1;
    }

    processFile(argv[1]);
    return 0;
}

// Process the input file for word statistics
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    WordCount *wordCounts = malloc(MAX_WORDS * sizeof(WordCount));
    if (!wordCounts) {
        fprintf(stderr, "Memory allocation failed.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            // Check if the word already exists
            int found = 0;
            for (int i = 0; i < totalWords; i++) {
                if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    found = 1;
                    break;
                }
            }
            // If new word, add it to the list
            if (!found && totalWords < MAX_WORDS) {
                strcpy(wordCounts[totalWords].word, token);
                wordCounts[totalWords].count = 1;
                totalWords++;
            }
            // Get next token
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    // Sort words by their counts in descending order
    qsort(wordCounts, totalWords, sizeof(WordCount), compareWordCount);

    // Print word counts
    printWordCounts(wordCounts, totalWords);
    freeMemory(wordCounts);
}

// Print the word counts
void printWordCounts(WordCount *wordCounts, int totalWords) {
    printf("Word Counts:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

// Free allocated memory
void freeMemory(WordCount *wordCounts) {
    free(wordCounts);
}

// Comparison function for sorting
int compareWordCount(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;
    return wordCountB->count - wordCountA->count; // Descending order
}

// Print usage instructions
void printUsage() {
    printf("Usage: wordcount <filename>\n");
    printf("Counts occurrences of each word in the given file.\n");
}