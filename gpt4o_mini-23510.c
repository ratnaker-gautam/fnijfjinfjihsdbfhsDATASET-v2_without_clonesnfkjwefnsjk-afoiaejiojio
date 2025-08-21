//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold the word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void addWord(WordCount words[], int *uniqueCount, const char *word);
void sortWords(WordCount words[], int uniqueCount);
void printWordCounts(WordCount words[], int uniqueCount);
void cleanup(WordCount words[], int uniqueCount);

int main() {
    // Buffer to hold each line read from stdin
    char line[1024];
    // Array to hold unique words and their counts
    WordCount words[MAX_WORDS];
    int uniqueCount = 0;

    // Print a welcome message
    printf("Welcome to the C Word Count Tool!\n");
    printf("Enter text and finish with EOF (CTRL+D) for Unix/Linux\n");

    // Read lines from standard input until EOF
    while (fgets(line, sizeof(line), stdin)) {
        char *token = strtok(line, " \n\t");
        
        // Process each token (word)
        while (token != NULL) {
            addWord(words, &uniqueCount, token);
            token = strtok(NULL, " \n\t");
        }
    }

    // Sorting the words based on count
    sortWords(words, uniqueCount);

    // Print the results
    printf("\nWord counts:\n");
    printWordCounts(words, uniqueCount);

    // Cleanup allocated resources (if needed)
    cleanup(words, uniqueCount);

    return 0;
}

// Function to add a word to the array or increment its count
void addWord(WordCount words[], int *uniqueCount, const char *word) {
    for (int i = 0; i < *uniqueCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    // If the word is new, add it to the array
    if (*uniqueCount < MAX_WORDS) {
        strcpy(words[*uniqueCount].word, word);
        words[*uniqueCount].count = 1;
        (*uniqueCount)++;
    } else {
        printf("Warning: Maximum word limit reached (%d words)\n", MAX_WORDS);
    }
}

// Function to sort words by count in descending order
void sortWords(WordCount words[], int uniqueCount) {
    for (int i = 0; i < uniqueCount - 1; i++) {
        for (int j = 0; j < uniqueCount - 1 - i; j++) {
            if (words[j].count < words[j + 1].count) {
                // Swap the word counts if they are in the wrong order
                WordCount temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

// Function to print all unique words and their counts
void printWordCounts(WordCount words[], int uniqueCount) {
    for (int i = 0; i < uniqueCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Function to cleanup resources (if needed)
void cleanup(WordCount words[], int uniqueCount) {
    // Currently no dynamic memory to free. Placeholder for future enhancements.
    printf("Cleanup completed. Thank you for using the C Word Count Tool!\n");
}