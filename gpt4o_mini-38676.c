//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 150
#define MAX_WORDS_IN_SUMMARY 30

// Function to split text into words
void splitIntoWords(const char *text, char words[][100], int *wordCount) {
    char *textCopy = strdup(text);
    char *word = strtok(textCopy, " ");
    *wordCount = 0;

    while (word != NULL && *wordCount < MAX_WORDS_IN_SUMMARY) {
        strcpy(words[*wordCount], word);
        (*wordCount)++;
        word = strtok(NULL, " ");
    }
    
    free(textCopy);
}

// Function to create a summary based on word frequency
void createSummary(char words[][100], int wordCount, char *summary) {
    int frequency[100] = {0};
    for (int i = 0; i < wordCount; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequency[i]++;
                frequency[j] = -1; // Mark duplicates
            }
        }
    }

    // Searching for the most frequent words
    int summaryIndex = 0;
    for (int i = 0; i < wordCount && summaryIndex < MAX_SUMMARY_LENGTH; i++) {
        if (frequency[i] > 0) {
            strncat(summary, words[i], 100);
            strncat(summary, " ", 1); // Adding space between words
            summaryIndex += strlen(words[i]) + 1;
        }
    }
}

// Main function
int main() {
    char text[MAX_TEXT_LENGTH];
    char words[MAX_WORDS_IN_SUMMARY][100];
    char summary[MAX_SUMMARY_LENGTH] = {0};
    int wordCount = 0;

    printf("Enter text to summarize (up to %d characters, end with '!'):\n", MAX_TEXT_LENGTH);
    fgets(text, MAX_TEXT_LENGTH, stdin);
    
    // Removing newline character from end of input
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
    
    // terminating the input with !
    if (text[0] == '!') {
        printf("Exiting...\n");
        return 0;
    }
    
    // Split text into words
    splitIntoWords(text, words, &wordCount);

    // Create the summary
    createSummary(words, wordCount, summary);

    // Display the original text and the summary
    printf("\nOriginal Text:\n%s\n", text);
    printf("\nSummary:\n%s\n", summary);

    return 0;
}