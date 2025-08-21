//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS_PER_LINE 100

// Struct to hold word and its count
typedef struct {
    char word[50];
    int count;
} WordCount;

// Function to compare two WordCount structs (for qsort)
int compareWordCount(const void *a, const void *b) {
    return ((WordCount*)b)->count - ((WordCount*)a)->count; // sort in descending order
}

// Function to process a single line of text
void processLine(char *line, WordCount *words, int *wordCount) {
    char *token = strtok(line, " \n\t\r");
    while (token != NULL) {
        // Convert to lower case for case-insensitivity
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }
        
        // Check if the word already exists
        int found = 0;
        for (int i = 0; i < *wordCount; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }
        
        if (!found && *wordCount < MAX_WORDS_PER_LINE) {
            strcpy(words[*wordCount].word, token);
            words[*wordCount].count = 1;
            (*wordCount)++;
        }
        
        token = strtok(NULL, " \n\t\r");
    }
}

// Function to display word counts
void displayWordCounts(WordCount *words, int wordCount) {
    // Sort the words by their counts
    qsort(words, wordCount, sizeof(WordCount), compareWordCount);
    
    printf("\nWord Count Summary:\n");
    printf("-------------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Main function to read input and count words
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Unable to open file");
        return 1;
    }

    WordCount words[MAX_WORDS_PER_LINE];
    int wordCount = 0;
    char line[MAX_LINE_LENGTH];

    // Read file line by line
    while (fgets(line, sizeof(line), file)) {
        processLine(line, words, &wordCount);
    }
    
    fclose(file);
    
    // Display the results
    displayWordCounts(words, wordCount);
    
    return 0;
}