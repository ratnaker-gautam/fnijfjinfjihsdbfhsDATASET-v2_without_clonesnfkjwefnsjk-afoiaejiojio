//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINE_LENGTH 100

// Structure to hold the word count data
typedef struct {
    int word_count[MAX_WORD_LENGTH];
    int line_count;
} word_count_t;

// Function to initialize the word count data
void init_word_count(word_count_t *word_count) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word_count->word_count[i] = 0;
    }
    word_count->line_count = 0;
}

// Function to count words in a given string
void count_words(char *string, word_count_t *word_count) {
    int i, j;
    for (i = 0; string[i] != '\0'; i++) {
        if (isalpha(string[i])) {
            // Check if the current character is the start of a word
            j = i;
            while (isalpha(string[j]) && j < i) {
                // If the current character is the start of a word, increment the word count
                word_count->word_count[string[j] - 'a']++;
                j++;
            }
        }
    }
    word_count->line_count++;
}

// Function to print the word count data
void print_word_count(word_count_t *word_count) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        printf("%c: %d\n", i + 'a', word_count->word_count[i]);
    }
    printf("Total lines: %d\n", word_count->line_count);
}

int main() {
    word_count_t word_count;
    char input[MAX_LINE_LENGTH];

    // Get input from the user
    printf("Enter a string: ");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Initialize the word count data
    init_word_count(&word_count);

    // Count words in the input string
    count_words(input, &word_count);

    // Print the word count data
    print_word_count(&word_count);

    return 0;
}