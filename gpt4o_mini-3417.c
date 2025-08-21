//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Struct to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to convert a string to lowercase
void to_lowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a word is already in the list
int find_word(const WordFrequency* words, const char* target, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(words[i].word, target) == 0) {
            return i; // Found
        }
    }
    return -1; // Not found
}

// Main function that counts word frequencies
int main() {
    WordFrequency wordFreq[MAX_WORDS];
    int wordCount = 0; // Total unique words
    char input[MAX_WORD_LENGTH];

    printf("Enter text (type 'EXIT' to end):\n");

    while (1) {
        // Read input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error reading input.\n");
            return 1; // Exit on error
        }

        // Check for exit condition
        if (strncmp(input, "EXIT", 4) == 0) {
            break; // Exit the loop
        }

        // Tokenize input into words
        char* token = strtok(input, " \t\n");
        while (token != NULL) {
            // Convert token to lowercase for uniformity
            to_lowercase(token);

            // Strip punctuation characters
            char cleaned[MAX_WORD_LENGTH];
            int j = 0;
            for (int i = 0; token[i] != '\0'; i++) {
                if (isalpha(token[i])) {
                    cleaned[j++] = token[i];
                }
            }
            cleaned[j] = '\0'; // Null-terminate cleaned string

            if (strlen(cleaned) > 0) {
                int index = find_word(wordFreq, cleaned, wordCount);
                if (index != -1) {
                    wordFreq[index].frequency++;
                } else {
                    // Add new word to the array
                    strcpy(wordFreq[wordCount].word, cleaned);
                    wordFreq[wordCount].frequency = 1;
                    wordCount++;
                }
            }

            // Get the next token
            token = strtok(NULL, " \t\n");
        }
    }

    // Print word frequencies
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].frequency);
    }

    return 0; // Successful termination
}