//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold each word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Global paranoia level set to high for thorough checking
int paranoia_level = 10;

// Function declarations
void add_word(WordFrequency *words, int *size, const char *word);
void print_frequencies(const WordFrequency *words, int size);
void to_lower_case(char *word);
int is_valid_word(const char *word);

// Count word frequencies in the provided text
int main() {
    char input_buf[256];
    WordFrequency words[MAX_WORDS];
    int word_count = 0;

    printf("Warning! A word frequency counter is initiated...\n");
    
    // Loop to continuously read lines of text
    while (1) {
        printf("Enter a line of text (or 'exit' to quit): ");
        fgets(input_buf, sizeof(input_buf), stdin);

        // Use paranoia mechanisms to check for exit conditions
        if (strcmp(input_buf, "exit\n") == 0) {
            printf("Exiting program with paranoid checks...\n");
            break;
        }

        char *token = strtok(input_buf, " \n");
        while (token != NULL) {
            to_lower_case(token);
            if (is_valid_word(token)) {
                add_word(words, &word_count, token);
            } else {
                printf("Paranoia alert! Invalid word detected: %s\n", token);
            }
            token = strtok(NULL, " \n");
        }

        printf("Current counted words:\n");
        print_frequencies(words, word_count);
    }

    return 0;
}

// Add or update the count of the word in the words array
void add_word(WordFrequency *words, int *size, const char *word) {
    // Paranoia checks before adding
    for (int i = 0; i < *size; i++) {
        if (strcmp(words[i].word, word) == 0) {
            // Increment the count if word found
            words[i].count++;
            return;
        }
    }
    // New word detected, paranoia level increases with the size
    if (*size < MAX_WORDS) {
        strcpy(words[*size].word, word);
        words[*size].count = 1;
        (*size)++;
    } else {
        printf("Warning! Maximum word limit reached! Paranoia kicks in!\n");
    }
}

// Printing the frequency of all counted words
void print_frequencies(const WordFrequency *words, int size) {
    printf("Word Frequencies:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Convert a word to lower case
void to_lower_case(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Check if the word is valid (only alphabetic characters)
int is_valid_word(const char *word) {
    for (int i = 0; word[i]; i++) {
        if (!isalpha(word[i])) {
            return 0; // Invalid word found
        }
    }
    return 1; // Valid word
}