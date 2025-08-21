//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store word and its frequency
typedef struct WordFreq {
    char *word;
    int freq;
} WordFreq;

// Function to compare two WordFreq structures based on frequency
int compareWordFreq(const void *a, const void *b) {
    const WordFreq *wa = (const WordFreq *)a;
    const WordFreq *wb = (const WordFreq *)b;
    return wb->freq - wa->freq;
}

// Function to count the frequency of each word in a text file
void countWordFreq(const char *filename, WordFreq **wordFreqs, int *numWords) {
    // Open the text file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Allocate memory for the array of WordFreq structures
    *numWords = 0;
    *wordFreqs = malloc(sizeof(WordFreq) * 100); // Initial size of 100

    // Read the text file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ,.-:;?!");
        while (token != NULL) {
            // Convert the token to lowercase
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Check if the word is already in the array
            int found = 0;
            for (int i = 0; i < *numWords; i++) {
                if (strcmp((*wordFreqs)[i].word, token) == 0) {
                    (*wordFreqs)[i].freq++;
                    found = 1;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (!found) {
                (*wordFreqs)[(*numWords)++].word = strdup(token);
            }

            // Get the next token
            token = strtok(NULL, " ,.-:;?!");
        }
    }

    // Close the text file
    fclose(fp);
}

// Function to print the word frequencies
void printWordFreqs(WordFreq *wordFreqs, int numWords) {
    // Sort the array of WordFreq structures in descending order of frequency
    qsort(wordFreqs, numWords, sizeof(WordFreq), compareWordFreq);

    // Print the word frequencies
    printf("Word Frequency Analysis\n");
    printf("------------------------\n");
    for (int i = 0; i < numWords; i++) {
        printf("%-20s %d\n", wordFreqs[i].word, wordFreqs[i].freq);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Declare the array of WordFreq structures and the number of words
    WordFreq *wordFreqs;
    int numWords;

    // Count the frequency of each word in the text file
    countWordFreq(argv[1], &wordFreqs, &numWords);

    // Print the word frequencies
    printWordFreqs(wordFreqs, numWords);

    // Free the memory allocated for the array of WordFreq structures
    for (int i = 0; i < numWords; i++) {
        free(wordFreqs[i].word);
    }
    free(wordFreqs);

    return EXIT_SUCCESS;
}