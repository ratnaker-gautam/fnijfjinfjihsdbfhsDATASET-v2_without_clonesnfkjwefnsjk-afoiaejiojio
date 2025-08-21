//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 1000

// Structure to hold word and its occurrence count
typedef struct {
    char word[MAX_LENGTH];
    int count;
} WordCount;

// Function declarations
void summarizeText(const char *text, WordCount *wordCounts, int *totalWords, int index);
void printSummary(WordCount *wordCounts, int totalWords);
void toLowerCase(char *str);

int main() {
    FILE *file;
    char *filename = "input.txt";
    char text[MAX_LENGTH];
    WordCount wordCounts[MAX_WORDS] = {0};
    int totalWords = 0;

    // Open the file
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }

    // Read the text from the file
    fread(text, sizeof(char), MAX_LENGTH, file);
    fclose(file);

    // Start the summarization
    summarizeText(text, wordCounts, &totalWords, 0);

    // Print the summary
    printSummary(wordCounts, totalWords);

    return 0;
}

// Function to summarize the text
void summarizeText(const char *text, WordCount *wordCounts, int *totalWords, int index) {
    char *token;
    char *tempText = strdup(text);  // Duplicate string for manipulation

    // Tokenize the text into words
    token = strtok(tempText, " \n,.!?;:");

    while (token != NULL) {
        toLowerCase(token);  // Convert to lowercase for uniformity

        // Check if the word is already counted
        int found = 0;
        for (int i = 0; i < *totalWords; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }
        
        // If new word, add it to the list
        if (!found && *totalWords < MAX_WORDS) {
            strcpy(wordCounts[*totalWords].word, token);
            wordCounts[*totalWords].count = 1;
            (*totalWords)++;
        }
        
        token = strtok(NULL, " \n,.!?;:");
    }

    free(tempText); // Free the duplicated string
}

// Function to print the summary
void printSummary(WordCount *wordCounts, int totalWords) {
    printf("Summary of word occurrences:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}