//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold words and their frequencies
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function prototypes
void processText(FILE *file, WordFrequency *words, int *wordCount);
void sortWordsByFrequency(WordFrequency *words, int wordCount);
void printMostFrequentWords(WordFrequency *words, int wordCount, int topN);
void freeMemory(WordFrequency *words, int wordCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    WordFrequency words[MAX_WORDS];
    int wordCount = 0;

    processText(file, words, &wordCount);
    fclose(file);

    sortWordsByFrequency(words, wordCount);

    printf("Top 10 most frequent words:\n");
    printMostFrequentWords(words, wordCount, 10);

    freeMemory(words, wordCount);
    return EXIT_SUCCESS;
}

// Function to process the text and count word frequencies
void processText(FILE *file, WordFrequency *words, int *wordCount) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " ,.!?;:\n");
        while (token != NULL) {
            // Convert to lowercase for uniformity
            for (int i = 0; token[i]; i++) {
                token[i] = tolower(token[i]);
            }

            // Check if the word is already in the list
            int found = 0;
            for (int i = 0; i < *wordCount; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].frequency++;
                    found = 1;
                    break;
                }
            }

            // If the word was not found, add it
            if (!found && *wordCount < MAX_WORDS) {
                strcpy(words[*wordCount].word, token);
                words[*wordCount].frequency = 1;
                (*wordCount)++;
            }

            token = strtok(NULL, " ,.!?;:\n");
        }
    }
}

// Function to sort words by frequency using a simple bubble sort
void sortWordsByFrequency(WordFrequency *words, int wordCount) {
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = 0; j < wordCount - i - 1; j++) {
            if (words[j].frequency < words[j + 1].frequency) {
                // Swap the words based on frequency
                WordFrequency temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

// Function to print the most frequent words
void printMostFrequentWords(WordFrequency *words, int wordCount, int topN) {
    for (int i = 0; i < topN && i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

// Free dynamically allocated memory (if any)
void freeMemory(WordFrequency *words, int wordCount) {
    // In this code we don't actually allocate any heap memory,
    // but in case of future modifications, we keep this function.
}