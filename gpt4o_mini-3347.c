//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 50

// Structure to store word and its frequency
typedef struct {
    char word[MAX_LENGTH];
    int count;
} WordFreq;

// Function prototypes
void insertWord(WordFreq words[], int *numWords, const char *word);
void sortWords(WordFreq words[], int numWords);
void printFrequency(const WordFreq words[], int numWords);

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[256];
    WordFreq words[MAX_WORDS];
    int numWords = 0;

    // Basic argument validation
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read words from the file
    while (fscanf(file, "%255s", buffer) == 1) {
        // Convert to lowercase for uniformity
        for (int i = 0; buffer[i]; i++) {
            buffer[i] = tolower(buffer[i]);
        }
        // Insert word into the array
        insertWord(words, &numWords, buffer);
    }

    // Close the file
    fclose(file);

    // Sort the words by frequency
    sortWords(words, numWords);
    
    // Print the frequencies
    printFrequency(words, numWords);

    return EXIT_SUCCESS;
}

// Function to insert a word into the frequency array
void insertWord(WordFreq words[], int *numWords, const char *word) {
    for (int i = 0; i < *numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    // If the word was not found, add it to the list
    if (*numWords < MAX_WORDS) {
        strcpy(words[*numWords].word, word);
        words[*numWords].count = 1;
        (*numWords)++;
    } else {
        fprintf(stderr, "Word limit exceeded, could not insert: %s\n", word);
    }
}

// Function to sort the array of words by frequency
void sortWords(WordFreq words[], int numWords) {
    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[i].count < words[j].count) {
                WordFreq temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

// Function to print the word frequencies
void printFrequency(const WordFreq words[], int numWords) {
    printf("Word Frequency:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}