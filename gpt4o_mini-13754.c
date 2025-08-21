//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100
#define MAX_SUMMARY_LENGTH 500

// Structure to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function prototypes
void to_lowercase(char *str);
void tokenize(const char *text, WordFrequency *word_freq, int *total_words);
void remove_stop_words(WordFrequency *word_freq, int total_words);
void print_summary(WordFrequency *word_freq, int total_words);

const char *stop_words[] = {
    "the", "and", "is", "in", "to", "a", "of", "for", "it", "with",
    "on", "that", "this", "an", "be", "at", "as", "by", "from", "or", 
    NULL
};

int main() {
    char input_text[MAX_SUMMARY_LENGTH];
    WordFrequency word_freq[MAX_WORDS] = {0};
    int total_words = 0;

    printf("Welcome to the Relaxed C Text Summarizer!\n");
    printf("Please enter your text below:\n");

    // Get user input
    fgets(input_text, sizeof(input_text), stdin);
    
    // Convert to lowercase
    to_lowercase(input_text);

    // Tokenize and count word frequencies
    tokenize(input_text, word_freq, &total_words);

    // Remove stop words from the frequency list
    remove_stop_words(word_freq, total_words);

    // Print the summary of word frequencies
    print_summary(word_freq, total_words);
    
    return 0;
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to tokenize the input text and count word frequencies
void tokenize(const char *text, WordFrequency *word_freq, int *total_words) {
    char *token;
    char *input_copy = strdup(text); // Duplicate input for tokenization
    token = strtok(input_copy, " \n\t,.!?;:\"()[]{}"); // Splitting on whitespace and punctuation

    while (token != NULL) {
        // Check if the word already exists
        int found = 0;
        for (int i = 0; i < *total_words; i++) {
            if (strcmp(word_freq[i].word, token) == 0) {
                word_freq[i].count++;
                found = 1;
                break;
            }
        }
        // If new word, add to the list
        if (!found && *total_words < MAX_WORDS) {
            strcpy(word_freq[*total_words].word, token);
            word_freq[*total_words].count = 1;
            (*total_words)++;
        }

        token = strtok(NULL, " \n\t,.!?;:\"()[]{}"); // Get next token
    }

    free(input_copy); // Clean up the allocated memory
}

// Function to remove stop words from the frequency list
void remove_stop_words(WordFrequency *word_freq, int total_words) {
    for (int i = 0; i < total_words; ) {
        int is_stop_word = 0;
        for (int j = 0; stop_words[j] != NULL; j++) {
            if (strcmp(word_freq[i].word, stop_words[j]) == 0) {
                is_stop_word = 1;
                break;
            }
        }
        if (is_stop_word) {
            // Shift words down if stop word is found
            for (int k = i; k < total_words - 1; k++) {
                word_freq[k] = word_freq[k + 1];
            }
            total_words--; // Decrease total count
        } else {
            i++; // Only increment if current word is not a stop word
        }
    }
}

// Function to print the summary of word frequencies
void print_summary(WordFrequency *word_freq, int total_words) {
    printf("\nSummary of word frequencies:\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", word_freq[i].word, word_freq[i].count);
    }
}