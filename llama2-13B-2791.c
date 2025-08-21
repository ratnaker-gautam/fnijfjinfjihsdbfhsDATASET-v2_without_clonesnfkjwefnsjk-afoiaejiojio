//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 10

// Define a struct to hold a word and its frequency
typedef struct word_frequency {
    char *word;
    int frequency;
} word_frequency;

// Function to count the frequency of each word in the input text
void count_words(char *text, word_frequency *frequencies) {
    char *token;
    int i = 0;

    // Tokenize the input text
    while ((token = strtok(text, " ")) != NULL) {
        // Check if the token is a word
        if (isalpha(token[0])) {
            // Add the word to the frequency list
            frequencies[i].word = token;
            frequencies[i].frequency = 1;
            i++;
        }
    }
}

// Function to print the top N most frequent words
void print_top_n(word_frequency *frequencies, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%s (%d)\n", frequencies[i].word, frequencies[i].frequency);
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    word_frequency frequencies[MAX_WORDS];

    // Count the frequency of each word in the input text
    count_words(text, frequencies);

    // Print the top 3 most frequent words
    print_top_n(frequencies, 3);

    return 0;
}