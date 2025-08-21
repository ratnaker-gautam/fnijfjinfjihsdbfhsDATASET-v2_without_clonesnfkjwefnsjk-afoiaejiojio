//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 1024
#define MAX_WORDS 500
#define FUTURISTIC_CHAR 0xFF

// A struct to hold details about words and their frequencies
typedef struct {
    char word[MAX_CHARS];
    int count;
} WordCount;

// Function to compare two words for sorting
int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

// Function to count words in a given text
int countWords(const char *text, WordCount *wordCounts, int *totalWords) {
    char *token;
    char *textCopy = strdup(text);
    int wordIndex = 0;

    // Tokenizing the input text
    token = strtok(textCopy, " ,.!?;:\n");
    while (token != NULL) {
        // Check if the word already exists in the wordCounts array
        int found = 0;
        for (int i = 0; i < wordIndex; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }
        
        // If it's a new word, add to the array
        if (!found) {
            strcpy(wordCounts[wordIndex].word, token);
            wordCounts[wordIndex].count = 1;
            wordIndex++;
        }

        token = strtok(NULL, " ,.!?;:\n");
    }

    *totalWords = wordIndex;
    free(textCopy);
    return 0;
}

// Function to display the word counts
void displayWordCounts(WordCount *wordCounts, int totalWords) {
    printf("Word Count Report:\n");
    printf("==================\n");

    // Sort words in alphabetical order
    qsort(wordCounts, totalWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < totalWords; i++) {
        printf("Word: %-15s Count: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

// The futuristic main function that integrates all features
int main() {
    char input[MAX_CHARS];
    WordCount wordCounts[MAX_WORDS];
    int totalWords = 0;

    printf("Welcome to the Futuristic Word Count Tool 2099!\n");
    printf("Please enter your text (Type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, MAX_CHARS, stdin);
        
        // Check for exit command
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the tool. Have a great day!\n");
            break;
        }

        // Count words in the input text
        countWords(input, wordCounts, &totalWords);
        
        // Display the results
        displayWordCounts(wordCounts, totalWords);
        
        // Reset wordCounts for the next input
        memset(wordCounts, 0, sizeof(wordCounts));
        totalWords = 0;
    }

    return 0;
}