//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100

// Structure to hold words and their frequencies
typedef struct {
    char word[MAX_LINE_LENGTH];
    int frequency;
} WordCount;

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a word exists in the array of WordCounts
int wordExists(WordCount *wordCounts, int size, char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i; // Return the index of the word
        }
    }
    return -1; // Word not found
}

// Function to process the text for word frequency analysis
void processText(FILE *file) {
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int wordCountSize = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n\r.,!?\"()[]{};:");
        while (token) {
            toLowerCase(token);
            int index = wordExists(wordCounts, wordCountSize, token);
            if (index != -1) {
                wordCounts[index].frequency++;
            } else {
                if (wordCountSize < MAX_WORDS) {
                    strncpy(wordCounts[wordCountSize].word, token, MAX_LINE_LENGTH);
                    wordCounts[wordCountSize].frequency = 1;
                    wordCountSize++;
                } else {
                    printf("Max word limit reached! Some words may be ignored.\n");
                    break;
                }
            }
            token = strtok(NULL, " \t\n\r.,!?\"()[]{};:");
        }
    }

    // Printing the word frequencies
    printf("Word Frequencies:\n");
    for (int i = 0; i < wordCountSize; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].frequency);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    processText(file);
    fclose(file);

    return EXIT_SUCCESS;
}