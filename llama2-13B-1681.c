//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_COUNT 64

// Define a struct to store the word frequencies
typedef struct {
    char *word;
    int count;
} word_frequency_t;

// Define an array to store the word frequencies
word_frequency_t word_frequencies[MAX_WORD_COUNT];

// Function to calculate the word frequencies
void calculate_word_frequencies(const char *text) {
    char *token;
    int i = 0;

    // Tokenize the text into words
    while ((token = strtok(text, " ")) != NULL) {
        // Check if the word is already in the array
        int j = 0;
        while (word_frequencies[j].word != NULL) {
            if (strcmp(word_frequencies[j].word, token) == 0) {
                word_frequencies[j].count++;
                break;
            }
            j++;
        }
        if (word_frequencies[j].word == NULL) {
            // Add the word to the array
            word_frequencies[j].word = token;
            word_frequencies[j].count = 1;
        }
        i++;
    }
}

// Function to print the word frequencies
void print_word_frequencies() {
    int i = 0;
    for (; i < MAX_WORD_COUNT; i++) {
        if (word_frequencies[i].word != NULL) {
            printf("%d: %s\n", i, word_frequencies[i].word);
        }
    }
}

int main() {
    // Read the text from the user
    char text[MAX_LINE_LENGTH];
    printf("Enter a sentence or paragraph: ");
    fgets(text, MAX_LINE_LENGTH, stdin);

    // Calculate the word frequencies
    calculate_word_frequencies(text);

    // Print the word frequencies
    print_word_frequencies();

    return 0;
}