//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Preprocessor macro to define the maximum length of a word
#define MAX_WORD_LENGTH 50

// Structure to store the word and its count
typedef struct WordCount {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} WordCount;

// Function to compare two WordCount structures by word
int compareWordCount(const void *a, const void *b) {
    const WordCount *wordCount1 = (const WordCount *)a;
    const WordCount *wordCount2 = (const WordCount *)b;
    return strcmp(wordCount1->word, wordCount2->word);
}

// Function to count the occurrences of each word in a given string
void countWords(char *str, WordCount *wordCounts, int *numWordCounts) {
    // Tokenize the string into words
    char *token = strtok(str, " ,.-!?;:\n\t");
    while (token != NULL) {
        // Convert the token to lowercase
        char *lowercaseToken = malloc(strlen(token) + 1);
        strcpy(lowercaseToken, token);
        for (int i = 0; i < strlen(lowercaseToken); i++) {
            lowercaseToken[i] = tolower(lowercaseToken[i]);
        }

        // Check if the word is already in the wordCounts array
        int found = 0;
        for (int i = 0; i < *numWordCounts; i++) {
            if (strcmp(lowercaseToken, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not found, add it to the wordCounts array
        if (!found) {
            strcpy(wordCounts[*numWordCounts].word, lowercaseToken);
            wordCounts[*numWordCounts].count = 1;
            (*numWordCounts)++;
        }

        // Free the memory allocated for the lowercase token
        free(lowercaseToken);

        // Get the next token
        token = strtok(NULL, " ,.-!?;:\n\t");
    }
}

// Function to print the word counts
void printWordCounts(WordCount *wordCounts, int numWordCounts) {
    // Sort the wordCounts array by word
    qsort(wordCounts, numWordCounts, sizeof(WordCount), compareWordCount);

    // Print the word counts
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    // Get the input string from the user
    char str[1000];
    printf("Enter a string: ");
    fgets(str, 1000, stdin);

    // Initialize the wordCounts array and the numWordCounts variable
    WordCount wordCounts[1000];
    int numWordCounts = 0;

    // Count the occurrences of each word in the string
    countWords(str, wordCounts, &numWordCounts);

    // Print the word counts
    printWordCounts(wordCounts, numWordCounts);

    return 0;
}