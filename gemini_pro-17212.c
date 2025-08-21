//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom struct to represent a word and its frequency
typedef struct WordFrequency {
    char *word;
    int frequency;
} WordFrequency;

// Define the maximum number of words to track
#define MAX_WORDS 1000

// Define a function to compare two WordFrequency structs by frequency
int compareWordFrequency(const void *a, const void *b) {
    const WordFrequency *fa = (const WordFrequency *)a;
    const WordFrequency *fb = (const WordFrequency *)b;
    return fb->frequency - fa->frequency;
}

int main() {
    // Allocate memory for an array of WordFrequency structs
    WordFrequency words[MAX_WORDS];

    // Initialize the array to all zeros
    memset(words, 0, sizeof(words));

    // Open the input file
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Read each line of the input file
    char line[1024];
    while (fgets(line, sizeof(line), inputFile) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ,.-!?\n");
        while (token != NULL) {
            // Convert the token to lowercase
            char *lowercaseToken = strdup(token);
            for (int i = 0; lowercaseToken[i]; i++) {
                lowercaseToken[i] = tolower(lowercaseToken[i]);
            }

            // Find the WordFrequency struct for the token or create a new one if it doesn't exist
            WordFrequency *wordFrequency = NULL;
            for (int i = 0; i < MAX_WORDS; i++) {
                if (words[i].word != NULL && strcmp(words[i].word, lowercaseToken) == 0) {
                    wordFrequency = &words[i];
                    break;
                }
            }
            if (wordFrequency == NULL) {
                wordFrequency = &words[MAX_WORDS - 1];
                wordFrequency->word = lowercaseToken;
                wordFrequency->frequency = 0;
            }

            // Increment the frequency of the WordFrequency struct
            wordFrequency->frequency++;

            // Get the next token
            token = strtok(NULL, " ,.-!?\n");
        }
    }

    // Close the input file
    fclose(inputFile);

    // Sort the array of WordFrequency structs by frequency in descending order
    qsort(words, MAX_WORDS, sizeof(WordFrequency), compareWordFrequency);

    // Print the top 10 most frequent words
    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10; i++) {
        if (words[i].word != NULL) {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }

    // Free the memory allocated for the array of WordFrequency structs
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL) {
            free(words[i].word);
        }
    }

    return EXIT_SUCCESS;
}