//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold word and its count
typedef struct WordCount {
    char word[50];
    int count;
} WordCount;

// Function declarations
void processText(const char *filename);
void displayResults(WordCount *wordCounts, int totalWords);
int compare(const void *a, const void *b);
void toLowercase(char *str);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processText(argv[1]);

    return 0;
}

// Function to process text file
void processText(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    WordCount wordCounts[1000];
    int totalWords = 0;
    
    // Initialize wordCounts
    for (int i = 0; i < 1000; i++) {
        wordCounts[i].count = 0;
    }

    char buffer[1024];
    
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n");
        while (token != NULL) {
            toLowercase(token);
            int found = 0;
            
            for (int i = 0; i < totalWords; i++) {
                if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    found = 1;
                    break;
                }
            }

            if (!found && totalWords < 1000) {
                strcpy(wordCounts[totalWords].word, token);
                wordCounts[totalWords].count = 1;
                totalWords++;
            }

            token = strtok(NULL, " \n");
        }
    }
    
    fclose(file);

    // Sort the wordCounts array based on the counts
    qsort(wordCounts, totalWords, sizeof(WordCount), compare);
    
    // Display results 
    displayResults(wordCounts, totalWords);
}

// Function to display results
void displayResults(WordCount *wordCounts, int totalWords) {
    printf("Word Count Summary:\n");
    printf("--------------------\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

// Function to compare two WordCounts (for qsort)
int compare(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;

    if (wordCountB->count != wordCountA->count) {
        return wordCountB->count - wordCountA->count; // Descending order
    } else {
        return strcmp(wordCountA->word, wordCountB->word); // Alphabetical order
    }
}

// Function to convert string to lowercase
void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}