//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define MAX_SUMMARY_WORD_COUNT 10

// Struct to hold word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function to tokenize the input text and count words
void countWords(const char *text, WordCount *wordCounts, int *wordCountSize) {
    char *textCopy = strdup(text); // Duplicate the input text
    if (textCopy == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Tokenization process
    char *token = strtok(textCopy, " \n\t.,;:!?\"()[]{}-");
    while (token != NULL) {
        // Convert to lowercase for uniformity
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }

        // Check if the word is already counted
        int found = 0;
        for (int i = 0; i < *wordCountSize; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }

        // If the word was not found, add it to the array
        if (!found && *wordCountSize < MAX_WORDS) {
            strcpy(wordCounts[*wordCountSize].word, token);
            wordCounts[*wordCountSize].count = 1;
            (*wordCountSize)++;
        }

        token = strtok(NULL, " \n\t.,;:!?\"()[]{}-"); // Get next token
    }

    free(textCopy); // Free the duplicated text
}

// Comparator function for sorting
int compare(const void *a, const void *b) {
    return ((WordCount *)b)->count - ((WordCount *)a)->count; // Sort by descending count
}

// Function to print the summary
void printSummary(const WordCount *wordCounts, int wordCountSize) {
    printf("\n--- Summary ---\n");
    int countToSummarize = wordCountSize < MAX_SUMMARY_WORD_COUNT ? wordCountSize : MAX_SUMMARY_WORD_COUNT;

    for (int i = 0; i < countToSummarize; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    WordCount wordCounts[MAX_WORDS] = {0};
    int wordCountSize = 0;

    // Input from user
    char inputText[4096];
    printf("Enter your text (end with a single 'exit' line):\n");

    // Read lines until user types "exit"
    while (1) {
        fgets(inputText, sizeof(inputText), stdin);
        if (strcmp(inputText, "exit\n") == 0) {
            break;
        }
        countWords(inputText, wordCounts, &wordCountSize);
    }

    // Sort the words based on their frequency
    qsort(wordCounts, wordCountSize, sizeof(WordCount), compare);

    // Print the summary
    printSummary(wordCounts, wordCountSize);

    return 0;
}