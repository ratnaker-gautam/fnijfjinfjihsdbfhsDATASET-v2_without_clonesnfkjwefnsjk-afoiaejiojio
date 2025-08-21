//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to compare two WordFrequency structures
int compare(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;
    return word2->frequency - word1->frequency; // Descending order
}

// Function to initialize the WordFrequency array
void initializeWordFrequencies(WordFrequency *wordFrequencies, int *uniqueCount) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordFrequencies[i].frequency = 0;
        strcpy(wordFrequencies[i].word, "");
    }
    *uniqueCount = 0;
}

// Function to check if the word already exists in the list
int wordExists(WordFrequency *wordFrequencies, int currentCount, char *newWord) {
    for (int i = 0; i < currentCount; i++) {
        if (strcmp(wordFrequencies[i].word, newWord) == 0) {
            return i; // Returning the index if the word exists
        }
    }
    return -1; // Word not found
}

// Function to process the input text and count word frequencies
void countWordFrequencies(const char *text, WordFrequency *wordFrequencies, int *uniqueCount) {
    char *token;
    char *tempText = strdup(text); // Create a modifiable copy of the input text
    token = strtok(tempText, " \n\t.,!?;:\"()[]{}"); // Tokenize based on common delimiters

    while (token != NULL) {
        int index = wordExists(wordFrequencies, *uniqueCount, token);
        if (index != -1) {
            wordFrequencies[index].frequency++; // Increase frequency if exists
        } else {
            // Add new word to the list
            strcpy(wordFrequencies[*uniqueCount].word, token);
            wordFrequencies[*uniqueCount].frequency = 1;
            (*uniqueCount)++;
        }
        token = strtok(NULL, " \n\t.,!?;:\"()[]{}"); // Continue to the next token
    }

    free(tempText); // Freeing the allocated memory for tempText
}

// Function to print the word frequencies
void printWordFrequencies(WordFrequency *wordFrequencies, int uniqueCount) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < uniqueCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

// Function to sort and display the frequencies
void displaySortedFrequencies(WordFrequency *wordFrequencies, int uniqueCount) {
    qsort(wordFrequencies, uniqueCount, sizeof(WordFrequency), compare);
    printWordFrequencies(wordFrequencies, uniqueCount);
}

// Main function
int main() {
    char inputText[10000]; // Large enough buffer for input text
    WordFrequency wordFrequencies[MAX_WORDS];
    int uniqueCount;

    // Initialize the word frequencies
    initializeWordFrequencies(wordFrequencies, &uniqueCount);

    // Display prompt for user input
    printf("Enter text (end with EOF Ctrl+D):\n");
    // Read until EOF
    while (fgets(inputText, sizeof(inputText), stdin)) {
        countWordFrequencies(inputText, wordFrequencies, &uniqueCount);
    }

    // Display the result
    displaySortedFrequencies(wordFrequencies, uniqueCount);

    return 0;
}